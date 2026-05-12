#include <lcd_i2c.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR (0x27 << 1) /* LCD modülünün 7-bit I2C adresi, STM32 HAL ise 8-bit adres ister, bu yüzden 1 bit kaydırıyoruz. */

/*
P0 → RS: 0 = komut, 1 = karakter (veri)
P1 → RW: 0 = yaz, 1 = oku (genelde 0 kullanılır)
P2 → E: 1→0 geçişinde LCD veriyi okur (enable sinyali)
P3 → BL: 1 = arka ışık açık, 0 = kapalı
P4 → D4: veri hattının 4. biti
P5 → D5: veri hattının 5. biti
P6 → D6: veri hattının 6. biti
P7 → D7: veri hattının 7. biti
*/

void lcd_send_cmd(char cmd)
{
	uint8_t data_u, data_l;
    uint8_t data_t[4];

    data_u = (cmd & 0xf0); /* üst 4 bit */
    data_l = ((cmd << 4) & 0xf0); /* alt 4 bit */

    data_t[0] = data_u | 0x0C; /* E=1, RS=0 */
    data_t[1] = data_u | 0x08; /* E=0, RS=0 */
    data_t[2] = data_l | 0x0C; /* E=1, RS=0 */
    data_t[3] = data_l | 0x08; /* E=0, RS=0 */

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100); /* (hangi I2C, cihaz adresi, gönderilecek veri, kaç byte, timeout (ms)) */
}

void lcd_send_data(char data)
{
    uint8_t data_u, data_l;
    uint8_t data_t[4];

    data_u = (data & 0xf0);
    data_l = ((data << 4) & 0xf0);

    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void lcd_init(void)
{
    HAL_Delay(50);
    lcd_send_cmd(0x30);
    HAL_Delay(5);
    lcd_send_cmd(0x30);
    HAL_Delay(1);
    lcd_send_cmd(0x30); /* LCD’nin başlangıç durumu bilinmediği için zorla resetliyoruz. */
    HAL_Delay(10);
    lcd_send_cmd(0x20); /* LCD 4-bit moda ayarlanır.
    */
    HAL_Delay(10);

    lcd_send_cmd(0x28); /* 4-bit, 2 satır */
    lcd_send_cmd(0x08); /* ekran kapalı */
    lcd_send_cmd(0x01); /* temizle */
    HAL_Delay(2);
    lcd_send_cmd(0x06); /* yazınca sağa kay */
    lcd_send_cmd(0x0C); /* ekran açık */
}

void lcd_send_string(char *str)
{
    while (*str) lcd_send_data(*str++);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t pos = (row == 0) ? (0x80 + col) : (0xC0 + col); /* 0x80 = 0. satır, 0xC0 = 1. satır */
    lcd_send_cmd(pos);
}
