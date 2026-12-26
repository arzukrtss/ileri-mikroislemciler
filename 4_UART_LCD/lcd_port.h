#ifndef LCD_PORT_H
#define LCD_PORT_H

#include <stdint.h>

/* HD44780 16x2, 4-bit mode: RS=PB0, E=PB1, D4..D7=PB4..PB7. */
void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t column);
void LCD_WriteString(const char *text);
void LCD_WriteLine(uint8_t row, const char *text);
void LCD_ShowStartup(const char *message);
void LCD_ShowMeasurement(uint32_t adcRaw, int32_t temperatureTenthsC);

#endif
