/*
 * button.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>
#include "main.h"

#define NUM_BUTTONS             4
#define BUTTON_PRESSED          GPIO_PIN_RESET  // active-low
#define BUTTON_RELEASED         GPIO_PIN_SET

#define LONG_PRESS_TICKS        60              // 600ms hold before repeat
#define LONG_PRESS_REPEAT_TICKS 15              // 150ms repeat rate

typedef enum {
    BTN_1 = 0,  // PA8: switch mode (AUTO -> MANUAL -> CONFIG)
    BTN_2,      // PA9: manual next / config +
    BTN_3,      // PC7: manual prev / config -
    BTN_4       // PB6: auto view / manual reset / config save
} ButtonIndex_t;

void    button_reading(void);
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);
uint8_t isButtonDown(uint8_t index);
void    clearButtonFlags(uint8_t index);

#endif /* INC_BUTTON_H_ */
