#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define KIRMIZI_LED GPIO_PIN_1
#define SW1 GPIO_PIN_4
#define SW2 GPIO_PIN_0

#define LCD_PORT GPIO_PORTB_BASE
#define LCD_RS   GPIO_PIN_0
#define LCD_E    GPIO_PIN_1
#define LCD_DATA (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define ADIM_MS 100
#define MIN_MS 100
#define MAX_MS 2000

volatile uint32_t sure_ms = 500;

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
        bekle_ms(2);
}

void LCD_Karakter(char karakter)
{
    GPIOPinWrite(LCD_PORT, LCD_RS, LCD_RS);

    LCD_Yarim((karakter >> 4) & 0x0F);
    LCD_Yarim(karakter & 0x0F);

    bekle_ms(1);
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
    bekle_ms(1);

    LCD_Komut(0x28);
    LCD_Komut(0x0C);
    LCD_Komut(0x06);
    LCD_Komut(0x01);

    bekle_ms(2);
}

void LCD_Git(uint8_t satir, uint8_t sutun)
{
    uint8_t adres;

    if (satir == 0)
        adres = 0x00 + sutun;
    else
        adres = 0x40 + sutun;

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

void LCD_SureYaz(uint32_t sayi)
{
    uint8_t binler;
    uint8_t yuzler;
    uint8_t onlar;
    uint8_t birler;

    LCD_Git(1, 0);
    LCD_Yazi("                ");

    LCD_Git(1, 0);

    binler = sayi / 1000;
    yuzler = (sayi / 100) % 10;
    onlar = (sayi / 10) % 10;
    birler = sayi % 10;

    if (sayi >= 1000)
    {
        LCD_Karakter('0' + binler);
    }

    LCD_Karakter('0' + yuzler);
    LCD_Karakter('0' + onlar);
    LCD_Karakter('0' + birler);

    LCD_Yazi(" ms");
}

void Butonlari_Kontrol_Et(void)
{
    if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0)
    {
        bekle_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0)
        {
            if (sure_ms < MAX_MS)
            {
                sure_ms += ADIM_MS;
                LCD_SureYaz(sure_ms);
            }

            while (GPIOPinRead(GPIO_PORTF_BASE, SW1) == 0)
            {
            }
        }
    }
    if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
    {
        bekle_ms(20);

        if (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
        {
            if (sure_ms > MIN_MS)
            {
                sure_ms -= ADIM_MS;
                LCD_SureYaz(sure_ms);
            }

            while (GPIOPinRead(GPIO_PORTF_BASE, SW2) == 0)
            {
            }
        }
    }
}

void Bekle_ve_Dinle(uint32_t ms)
{
    uint32_t gecen_ms = 0;

    while (gecen_ms < ms)
    {
        Butonlari_Kontrol_Et();
        bekle_ms(10);
        gecen_ms += 10;
    }
}

int main(void)
{
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }

    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF))
    {
    }

    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= SW2;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, KIRMIZI_LED);

    GPIOPinTypeGPIOOutput(LCD_PORT, LCD_RS | LCD_E | LCD_DATA);

    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SW1 | SW2);

    GPIOPadConfigSet(GPIO_PORTF_BASE, SW1 | SW2,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    LCD_Baslat();

    LCD_Git(0, 0);
    LCD_Yazi("SURE:");

    LCD_SureYaz(sure_ms);

    while (1)
    {
        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, KIRMIZI_LED);

        Bekle_ve_Dinle(sure_ms);

        GPIOPinWrite(GPIO_PORTF_BASE, KIRMIZI_LED, 0);

        Bekle_ve_Dinle(sure_ms);
    }
}
