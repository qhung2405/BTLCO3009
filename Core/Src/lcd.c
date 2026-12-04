/*
 * lcd.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "lcd.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

static uint16_t lcd_i2c_addr = LCD_ADDR_DEFAULT;

// P0=RS, P1=RW, P2=EN, P3=Backlight, P4..P7=D4..D7
#define LCD_BACKLIGHT   0x08
#define LCD_ENABLE      0x04
#define LCD_RS_DATA     0x01
#define LCD_RS_CMD      0x00

static void lcd_send_cmd(uint8_t cmd) {
    uint8_t upper = (cmd & 0xF0);
    uint8_t lower = ((cmd << 4) & 0xF0);
    uint8_t data_t[4];

    data_t[0] = upper | LCD_BACKLIGHT | LCD_ENABLE | LCD_RS_CMD;
    data_t[1] = upper | LCD_BACKLIGHT | LCD_RS_CMD;
    data_t[2] = lower | LCD_BACKLIGHT | LCD_ENABLE | LCD_RS_CMD;
    data_t[3] = lower | LCD_BACKLIGHT | LCD_RS_CMD;

    HAL_I2C_Master_Transmit(&hi2c1, lcd_i2c_addr, data_t, 4, 20);
}

static void lcd_send_data(uint8_t data) {
    uint8_t upper = (data & 0xF0);
    uint8_t lower = ((data << 4) & 0xF0);
    uint8_t data_t[4];

    data_t[0] = upper | LCD_BACKLIGHT | LCD_ENABLE | LCD_RS_DATA;
    data_t[1] = upper | LCD_BACKLIGHT | LCD_RS_DATA;
    data_t[2] = lower | LCD_BACKLIGHT | LCD_ENABLE | LCD_RS_DATA;
    data_t[3] = lower | LCD_BACKLIGHT | LCD_RS_DATA;

    HAL_I2C_Master_Transmit(&hi2c1, lcd_i2c_addr, data_t, 4, 20);
}

void lcd_init(void) {
    if (HAL_I2C_IsDeviceReady(&hi2c1, LCD_ADDR_DEFAULT, 2, 10) == HAL_OK) {
        lcd_i2c_addr = LCD_ADDR_DEFAULT;
    } else if (HAL_I2C_IsDeviceReady(&hi2c1, LCD_ADDR_ALT, 2, 10) == HAL_OK) {
        lcd_i2c_addr = LCD_ADDR_ALT;
    }

    HAL_Delay(50);
    lcd_send_cmd(0x30);
    HAL_Delay(5);
    lcd_send_cmd(0x30);
    HAL_Delay(1);
    lcd_send_cmd(0x30);
    HAL_Delay(10);
    lcd_send_cmd(0x20);  // 4-bit mode
    HAL_Delay(10);

    lcd_send_cmd(0x28);  // 2 lines, 5x8 font
    lcd_send_cmd(0x08);  // display off
    lcd_send_cmd(0x01);  // clear display
    HAL_Delay(2);
    lcd_send_cmd(0x06);  // auto-increment cursor
    lcd_send_cmd(0x0C);  // display on, cursor off
}

void lcd_clear(void) {
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_goto_xy(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_send_string(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_send_int(int num) {
    char buf[12];
    snprintf(buf, sizeof(buf), "%d", num);
    lcd_send_string(buf);
}

// Pad with trailing spaces to overwrite the row cleanly without flicker
void lcd_print_row(uint8_t row, const char *str) {
    char line[17];
    uint8_t i = 0;

    while (i < 16 && str[i] != '\0') {
        line[i] = str[i];
        i++;
    }
    while (i < 16) {
        line[i++] = ' ';
    }
    line[16] = '\0';

    lcd_goto_xy(row, 0);
    lcd_send_string(line);
}
