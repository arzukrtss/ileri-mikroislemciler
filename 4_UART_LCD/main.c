#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/interrupt.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/uart.h"
#include "lcd_port.h"

static volatile uint8_t g_hour = 0U, g_minute = 0U, g_second = 0U;
static volatile bool g_refresh = true;
static char g_message[17] = "UART bekleniyor";
static char g_rxLine[40];
static uint8_t g_rxLength = 0U;

void
Timer0AIntHandler(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    if(++g_second >= 60U) {
        g_second = 0U;
        if(++g_minute >= 60U) {
            g_minute = 0U;
            if(++g_hour >= 24U) g_hour = 0U;
        }
    }
    g_refresh = true;
}

static void
Timer0AInit(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) { }
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1U);
    TimerIntRegister(TIMER0_BASE, TIMER_A, Timer0AIntHandler);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);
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
        UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600U,
                            UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                            UART_CONFIG_PAR_NONE);
        UARTEnable(UART0_BASE);
    }

    static void
    ProcessLine(const char *line)
    {if(line[0] == '#' && strlen(line) == 9U) {
        unsigned h, m, s;
        if(sscanf(line + 1, "%2u:%2u:%2u", &h, &m, &s) == 3 &&
           h < 24U && m < 60U && s < 60U) {
            IntMasterDisable();
            g_hour = (uint8_t)h;
            g_minute = (uint8_t)m;
            g_second = (uint8_t)s;
            g_refresh = true;
            IntMasterEnable();
        }
    } else if(line[0] == '*') {
        uint8_t i = 0U; while(line[i + 1U] != '\0' && i < 16U) {
            g_message[i] = line[i + 1U];
            ++i;
        }
        g_message[i] = '\0';
        LCD_WriteLine(1U, g_message);
    }
}

static void
UARTPoll(void)
{
    while(UARTCharsAvail(UART0_BASE)) {
        char ch = (char)UARTCharGetNonBlocking(UART0_BASE);
        if(ch == '\r') continue;
        if(ch == '\n') {
            g_rxLine[g_rxLength] = '\0';
            ProcessLine(g_rxLine);
            g_rxLength = 0U;
        } else if(g_rxLength < sizeof(g_rxLine) - 1U) {
            g_rxLine[g_rxLength++] = ch;
        } else {
            g_rxLength = 0U; /* Hatali/uzun satir, yeniden senkronize ol. */
        }
    }
}
int
main(void)
{
    uint8_t hour, minute, second;
    char clockLine[17];
    SysCtlClockSet(SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_SYSDIV_5 |
                   SYSCTL_XTAL_16MHZ);
    LCD_Init();
    LCD_WriteLine(0U, "Saat 00:00:00");
    LCD_WriteLine(1U, g_message);
    UART0Init();
    Timer0AInit();

    for(;;) {
        UARTPoll();
        if(g_refresh) {
            IntMasterDisable();
            hour = g_hour;
            minute = g_minute;
            second = g_second;
            g_refresh = false;
            IntMasterEnable();
            (void)snprintf(clockLine, sizeof(clockLine), "Saat %02u:%02u:%02u",
                           (unsigned)hour, (unsigned)minute, (unsigned)second);
            LCD_WriteLine(0U, clockLine);
        }
    }
}

