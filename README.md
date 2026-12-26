# İleri Mikroişlemciler

TM4C123GH6PM üzerinde LCD, GPIO, zamanlayıcı, UART ve ADC uygulamaları. Ödev numaralarından açıklamalara, kaynak dosyaları sütunundan doğrudan kodlara ulaşabilirsiniz.

| Ödev | Uygulama | Kaynak dosyaları |
| --- | --- | --- |
| [1](1_LCD/) | LCD üzerinde kayan yazı | [C](1_LCD/main.c) · [Devre](1_LCD/devre.jpeg) |
| [2](2_LED/) | Butonlarla LED kontrolü | [C](2_LED/main.c) · [Bonus](2_LED/Bonus/main.c) · [Devre](2_LED/Bonus/devre.jpeg) |
| [3](3_Timer_LCD/) | Zamanlayıcı kesmesiyle dijital saat | [C](3_Timer_LCD/main.c) |
| [4](4_UART_LCD/) | Bilgisayardan saat ayarı ve metin gönderimi | [C](4_UART_LCD/main.c) · [C#](4_UART_LCD/SharpDevelop/) |
| [5](5_ADC_LCD_UART/) | ADC ölçümü, saat ve seri iletişim | [Son sürüm](5_ADC_LCD_UART/OdevSonHali/main.c) · [Dahili sensör](5_ADC_LCD_UART/TivaC/main.c) · [LM35DZ](5_ADC_LCD_UART/TivaC/main_LM35_PE3.c) · [C#](5_ADC_LCD_UART/SharpDevelop/) |

## Geliştirme ortamı

Her ödev ayrı bir Code Composer Studio projesinde çalışır. Her uygulama için tek bir ana C dosyası seçin. Aynı dizinde varsa `lcd_port.c` ile `lcd_port.h` dosyalarını TM4C123GH6PM projesine ekleyin. TivaWare DriverLib kütüphanesini projeye bağlayın.

4. ödevde ve 5. ödevin sıcaklık örneklerinde bilgisayar arayüzü için SharpDevelop klasöründeki çözümü açın. Kartın bağlı olduğu COM portunu seçin. UART0 iletişim ayarları 9600 baud, 8 veri biti, eşlik biti yok ve 1 durdurma bitidir.

## LCD bağlantıları

HD44780 uyumlu 16×2 LCD, 4 bit modunda çalışır.

| LCD | RS | E | D4 | D5 | D6 | D7 | RW |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Bağlantı | PB0 | PB1 | PB4 | PB5 | PB6 | PB7 | GND |


