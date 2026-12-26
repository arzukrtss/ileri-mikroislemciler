/*
 * LM35DZ external temperature sensor on PE3/AIN0.
 * UART0 uses PA0 (RX) and PA1 (TX), 9600 8N1.
 * ADC0 SS1 averages four PE3/AIN0 samples and is triggered by
 * Timer0A at 4 Hz. LM35 scale is 10 mV/C. The serial protocol is:
 *   ADC=0123;TEMP=25.6\r\n
 * The LCD driver uses HD44780 4-bit mode on PB0/PB1/PB4..PB7.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "inc/hw_types.h"
#include "driverlib/adc.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"

#include "lcd_port.h"

#define ADC_MAX_COUNTS       4095U
#define ADC_REFERENCE_MV     3300U
#define ADC_FULL_SCALE       4096U
#define SAMPLE_RATE_HZ       4U

static volatile uint32_t g_adcRaw;
static volatile bool g_sampleReady;

static void
ADC0SS1Handler(void)
{
    uint32_t samples[4];
    uint32_t sum;

    ADCSequenceDataGet(ADC0_BASE, 1, samples);
    ADCIntClear(ADC0_BASE, 1);

    sum = samples[0] + samples[1] + samples[2] + samples[3];
    g_adcRaw = (sum + 2U) / 4U;
    g_sampleReady = true;
}

static void
UART0Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) { }
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) { }

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                        UART_CONFIG_PAR_NONE);
    UARTEnable(UART0_BASE);
}

static void
ADCAndTimerInit(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE)) { }
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) { }
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) { }

    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3); /* PE3 = AIN0 */

    ADCSequenceDisable(ADC0_BASE, 1);
    ADCSequenceConfigure(ADC0_BASE, 1, ADC_TRIGGER_TIMER, 0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 0, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 1, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 2, ADC_CTL_CH0);
    ADCSequenceStepConfigure(ADC0_BASE, 1, 3,
                             ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END);
    ADCIntClear(ADC0_BASE, 1);
    ADCIntEnable(ADC0_BASE, 1);
    ADCIntRegister(ADC0_BASE, 1, ADC0SS1Handler);
    IntEnable(INT_ADC0SS1);
    ADCSequenceEnable(ADC0_BASE, 1);

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A,
                 (SysCtlClockGet() / SAMPLE_RATE_HZ) - 1U);
    TimerControlTrigger(TIMER0_BASE, TIMER_A, true);
    TimerEnable(TIMER0_BASE, TIMER_A);

    IntMasterEnable();
}

static void
SendMeasurement(uint32_t adcRaw, int32_t temperatureTenthsC)
{
    char line[40];
    const char *cursor;
    int32_t magnitude = (temperatureTenthsC < 0) ? -temperatureTenthsC : temperatureTenthsC;
    int32_t wholeC = magnitude / 10;
    int32_t fraction = magnitude % 10;

    if(temperatureTenthsC < 0) {
        (void)snprintf(line, sizeof(line), "ADC=%04lu;TEMP=-%ld.%ld\r\n",
                       (unsigned long)adcRaw, (long)wholeC, (long)fraction);
    } else {
        (void)snprintf(line, sizeof(line), "ADC=%04lu;TEMP=%ld.%ld\r\n",
                       (unsigned long)adcRaw, (long)wholeC, (long)fraction);
    }

    for(cursor = line; *cursor != '\0'; ++cursor) {
        UARTCharPut(UART0_BASE, *cursor);
    }
}

int
main(void)
{
    uint32_t adcRaw;
    int32_t temperatureTenthsC;

    /* 16 MHz crystal / 5 with PLL gives the 40 MHz lab clock. */
    SysCtlClockSet(SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_SYSDIV_5 |
                   SYSCTL_XTAL_16MHZ);

    UART0Init();
    LCD_Init();
    LCD_ShowStartup("Sensor ADC ready");
    ADCAndTimerInit();

    for(;;) {
        if(g_sampleReady) {
            IntMasterDisable();
            adcRaw = g_adcRaw;
            g_sampleReady = false;
            IntMasterEnable();

            /* LM35: 10 mV/C, so mV value is temperature in 0.1 C units.
             * ADC conversion assumes a 3.3 V ADC reference.
             */
            temperatureTenthsC = (int32_t)
                ((((uint64_t)adcRaw * ADC_REFERENCE_MV) +
                  (ADC_FULL_SCALE / 2U)) / ADC_FULL_SCALE);

            SendMeasurement(adcRaw, temperatureTenthsC);
            LCD_ShowMeasurement(adcRaw, temperatureTenthsC);
        }
    }
}
