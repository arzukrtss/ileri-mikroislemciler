#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/interrupt.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "lcd_port.h"

static volatile uint8_t g_hour = 0U;
static volatile uint8_t g_minute = 0U;
static volatile uint8_t g_second = 0U;
static volatile bool g_refresh = true;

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

int
main(void)
{
    uint8_t hour, minute, second;
    char line[17];

    SysCtlClockSet(SYSCTL_USE_PLL | SYSCTL_OSC_MAIN | SYSCTL_SYSDIV_5 |
                   SYSCTL_XTAL_16MHZ); /* TM4C123 launchpad: 40 MHz */
    LCD_Init();
    LCD_WriteLine(0U, "Saat 00:00:00");
    LCD_WriteLine(1U, "Timer kesmesi");
    Timer0AInit();

    for(;;) {
        if(g_refresh) {
            IntMasterDisable();
            hour = g_hour;
            minute = g_minute;
            second = g_second;
            g_refresh = false;
            IntMasterEnable();

            (void)snprintf(line, sizeof(line), "Saat %02u:%02u:%02u",
                           (unsigned)hour, (unsigned)minute, (unsigned)second);
            LCD_WriteLine(0U, line);
        }
    }
}
