/*
 * traffic_light.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "traffic_light.h"

void traffic_init(void) {
    traffic_set(LANE_1, TL_OFF);
    traffic_set(LANE_2, TL_OFF);
}

void traffic_set(uint8_t lane, TrafficColor_t color) {
    GPIO_PinState bit_a = TL_OFF_A;
    GPIO_PinState bit_b = TL_OFF_B;

    switch (color) {
        case TL_RED:
            bit_a = TL_RED_A;
            bit_b = TL_RED_B;
            break;
        case TL_YELLOW:
            bit_a = TL_YELLOW_A;
            bit_b = TL_YELLOW_B;
            break;
        case TL_GREEN:
            bit_a = TL_GREEN_A;
            bit_b = TL_GREEN_B;
            break;
        case TL_OFF:
        default:
            bit_a = TL_OFF_A;
            bit_b = TL_OFF_B;
            break;
    }

    if (lane == LANE_1) {
        HAL_GPIO_WritePin(LED1A_GPIO_Port, LED1A_Pin, bit_a);
        HAL_GPIO_WritePin(LED1B_GPIO_Port, LED1B_Pin, bit_b);
    } else if (lane == LANE_2) {
        HAL_GPIO_WritePin(LED2A_GPIO_Port, LED2A_Pin, bit_a);
        HAL_GPIO_WritePin(LED2B_GPIO_Port, LED2B_Pin, bit_b);
    }
}
