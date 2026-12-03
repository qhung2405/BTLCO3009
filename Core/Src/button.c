/*
 * button.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "button.h"

static GPIO_TypeDef* btn_ports[NUM_BUTTONS] = {
    BTN1_GPIO_Port, BTN2_GPIO_Port, BTN3_GPIO_Port, BTN4_GPIO_Port
};

static uint16_t btn_pins[NUM_BUTTONS] = {
    BTN1_Pin, BTN2_Pin, BTN3_Pin, BTN4_Pin
};

// 3-sample debounce shift registers
static GPIO_PinState key_reg0[NUM_BUTTONS] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};
static GPIO_PinState key_reg1[NUM_BUTTONS] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};
static GPIO_PinState key_reg2[NUM_BUTTONS] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};
static GPIO_PinState key_stable[NUM_BUTTONS] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};

static uint8_t  button_flag[NUM_BUTTONS] = {0};
static uint8_t  long_press_flag[NUM_BUTTONS] = {0};
static uint16_t hold_counter[NUM_BUTTONS] = {0};

// Call every 10ms
void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        key_reg2[i] = key_reg1[i];
        key_reg1[i] = key_reg0[i];
        key_reg0[i] = HAL_GPIO_ReadPin(btn_ports[i], btn_pins[i]);

        if ((key_reg0[i] == key_reg1[i]) && (key_reg1[i] == key_reg2[i])) {
            if (key_stable[i] != key_reg2[i]) {
                key_stable[i] = key_reg2[i];

                if (key_stable[i] == BUTTON_PRESSED) {
                    button_flag[i] = 1;
                    hold_counter[i] = LONG_PRESS_TICKS;
                } else {
                    hold_counter[i] = 0;
                    long_press_flag[i] = 0;
                }
            } else {
                // Handle long-press auto-repeat
                if (key_stable[i] == BUTTON_PRESSED) {
                    if (hold_counter[i] > 0) {
                        hold_counter[i]--;
                        if (hold_counter[i] == 0) {
                            long_press_flag[i] = 1;
                            hold_counter[i] = LONG_PRESS_REPEAT_TICKS;
                        }
                    }
                }
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (button_flag[index] == 1) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (long_press_flag[index] == 1) {
        long_press_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonDown(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    return (key_stable[index] == BUTTON_PRESSED) ? 1 : 0;
}

void clearButtonFlags(uint8_t index) {
    if (index >= NUM_BUTTONS) {
        return;
    }
    button_flag[index] = 0;
    long_press_flag[index] = 0;
}
