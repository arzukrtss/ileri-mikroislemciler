#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"

#include "lcd_port.h"

#define LCD_RS GPIO_PIN_0
#define LCD_E  GPIO_PIN_1
#define LCD_D4 GPIO_PIN_4
#define LCD_D5 GPIO_PIN_5
#define LCD_D6 GPIO_PIN_6
#define LCD_D7 GPIO_PIN_7
#define LCD_DATA_MASK (LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7)
#define LCD_ALL_MASK (LCD_RS | LCD_E | LCD_DATA_MASK)

static void
DelayMilliseconds(uint32_t milliseconds)
{
    while(milliseconds-- != 0U) {
        SysCtlDelay(SysCtlClockGet() / 3000U);
    }
}

static void
WriteNibble(uint8_t nibble, bool dataMode)
{
    uint8_t pins = (uint8_t)((nibble & 0x0FU) << 4);

    GPIOPinWrite(GPIO_PORTB_BASE, LCD_RS,
                 dataMode ? LCD_RS : 0U);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_DATA_MASK, (uint8_t)(pins & LCD_DATA_MASK));
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_E, LCD_E);
    SysCtlDelay(SysCtlClockGet() / 3000000U + 1U);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_E, 0U);
    SysCtlDelay(SysCtlClockGet() / 3000000U + 1U);
}

static void
WriteByte(uint8_t value, bool dataMode)
{
    WriteNibble((uint8_t)(value >> 4), dataMode);
    WriteNibble(value, dataMode);
    if(!dataMode && (value == 0x01U || value == 0x02U)) {
        DelayMilliseconds(2U);
    }
}

static void
SetCursor(uint8_t row, uint8_t column)
{
    uint8_t address = (row == 0U) ? 0x00U : 0x40U;
    WriteByte((uint8_t)(0x80U | (address + column)), false);
}

static void WriteText(const char *text);

void
LCD_Clear(void)
{
    WriteByte(0x01U, false);
}

void
LCD_SetCursor(uint8_t row, uint8_t column)
{
    if(row > 1U) row = 1U;
    if(column > 15U) column = 15U;
    SetCursor(row, column);
}

void
LCD_WriteString(const char *text)
{
    WriteText(text);
}

void
LCD_WriteLine(uint8_t row, const char *text)
{
    uint8_t count = 0U;
    SetCursor((row > 1U) ? 1U : row, 0U);
    while(*text != '\0' && count < 16U) {
        WriteByte((uint8_t)*text++, true);
        ++count;
    }
    while(count < 16U) {
        WriteByte((uint8_t)' ', true);
        ++count;
    }
}

static void
WriteText(const char *text)
{
    while(*text != '\0') {
        WriteByte((uint8_t)*text++, true);
    }
}

void
LCD_Init(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) { }
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, LCD_ALL_MASK);
    GPIOPinWrite(GPIO_PORTB_BASE, LCD_ALL_MASK, 0U);

    DelayMilliseconds(40U);
    WriteNibble(0x03U, false);
    DelayMilliseconds(5U);
    WriteNibble(0x03U, false);
    DelayMilliseconds(1U);
    WriteNibble(0x03U, false);
    WriteNibble(0x02U, false);
    WriteByte(0x28U, false); /* 4-bit interface, 2 lines, 5x8 font. */
    WriteByte(0x0CU, false); /* Display on, cursor off. */
    WriteByte(0x06U, false); /* Increment cursor. */
    WriteByte(0x01U, false); /* Clear display. */
}

void
LCD_ShowStartup(const char *message)
{
    uint8_t count = 0U;
    WriteByte(0x01U, false);
    SetCursor(0U, 0U);
    while(*message != '\0' && count < 16U) {
        WriteByte((uint8_t)*message++, true);
        ++count;
    }
}

void
LCD_ShowMeasurement(uint32_t adcRaw, int32_t temperatureTenthsC)
{
    char line[17];
    int32_t magnitude = (temperatureTenthsC < 0) ? -temperatureTenthsC : temperatureTenthsC;
    int32_t wholeC = magnitude / 10;
    int32_t fraction = magnitude % 10;

    if(temperatureTenthsC < 0) {
        (void)snprintf(line, sizeof(line), "Temp:-%2ld.%ld C",
                       (long)wholeC, (long)fraction);
    } else {
        (void)snprintf(line, sizeof(line), "Temp:%3ld.%ld C",
                       (long)wholeC, (long)fraction);
    }
    WriteByte(0x80U, false);
    WriteText(line);
    WriteText(" ");

    (void)snprintf(line, sizeof(line), "ADC: %04lu",
                   (unsigned long)adcRaw);
    SetCursor(1U, 0U);
    WriteText(line);
    WriteText("   ");
}
