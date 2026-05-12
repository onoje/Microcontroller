#ifndef __LCD_I2C_H
#define __LCD_I2C_H

#include "main.h"

void lcd_init(void);
void lcd_send_string(char *str);
void lcd_set_cursor(uint8_t row, uint8_t col);

#endif
