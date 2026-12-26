#include "stdint.h"
#include "stdbool.h"
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS   GPIO_PIN_0
#define LCD_E    GPIO_PIN_1
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, LCD_DATA, (veri & 0x0F) << 4);
    GPIOPinWrite(LCD_PORT, LCD_E, LCD_E);

    SysCtlDelay(SysCtlClockGet() / 3000000);

    GPIOPinWrite(LCD_PORT, LCD_E, 0);

    SysCtlDelay(SysCtlClockGet() / 3000000);
}

void LCD_Komut(uint8_t komut)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, 0);

    LCD_Yarim((komut >> 4) & 0x0F);

    LCD_Yarim(komut & 0x0F);

    bekle_ms(1);

    if (komut == 0x01 || komut == 0x02)
    {
        bekle_ms(2);
    }
}

void LCD_Karakter(char karakter)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);

    LCD_Yarim((karakter >> 4) & 0x0F);
    LCD_Yarim(karakter & 0x0F);
    bekle_ms(1); // bu da aynı şekilde
}

void LCD_Baslat(void)
{
    bekle_ms(20);

    LCD_Yarim(0x03);
    bekle_ms(5);

    LCD_Yarim(0x03);
    bekle_ms(1);

    LCD_Yarim(0x03);
    bekle_ms(1);

    LCD_Yarim(0x02);

    bekle_ms(1); // bunu eklemeden önce hatalıydı ekranda rastgele semboller gözüküyordu

    LCD_Komut(0x28);
    LCD_Komut(0x0C);
    LCD_Komut(0x06);
    LCD_Komut(0x01);

    bekle_ms(2);
}

void LCD_Temizle(void)
{
    LCD_Komut(0x01);
    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    uint8_t adres;

    if (satir == 0)
    {
        adres = 0x00 + sutun;
    }
    else
    {
        adres = 0x40 + sutun;
    }

    LCD_Komut(0x80 | adres);
}

void LCD_Yazi(const char *yazi)
{
    while (*yazi)
    {
        LCD_Karakter(*yazi);
        yazi++;
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 |SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |SYSCTL_OSC_MAIN);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) { }

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    LCD_Baslat();

    LCD_Git(0, 0);
    LCD_Yazi("AD SOYAD");

    LCD_Git(1, 0);
    LCD_Yazi("XXXXXXXXXX");

    bekle_ms(3000);

    LCD_Komut(0x0E); // sonradan imleç testi için eklendi
    bekle_ms(1000);  //

    LCD_Komut(0x0C); //
    bekle_ms(500);   //

    LCD_Temizle();

    LCD_Git(1, 0);
    LCD_Yazi("MIKROISLEMCI");

    while (1)
      {
          LCD_Komut(0x18);
          bekle_ms(300);

          //LCD_Komut(0x1C);
          //bekle_ms(300);
      }

}

