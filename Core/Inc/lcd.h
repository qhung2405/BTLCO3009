/*
 * lcd.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>
#include "main.h"

// PCF8574 I2C addresses
#define LCD_ADDR_DEFAULT    (0x27 << 1)
#define LCD_ADDR_ALT        (0x3F << 1)

void lcd_init(void);
void lcd_clear(void);
void lcd_goto_xy(uint8_t row, uint8_t col);
void lcd_send_string(const char *str);
void lcd_send_int(int num);
void lcd_print_row(uint8_t row, const char *str);

#endif /* INC_LCD_H_ */
