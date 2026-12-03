/*
 * traffic_light.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>
#include "main.h"

// Grove 2-bit control truth table
#define TL_OFF_A        GPIO_PIN_RESET
#define TL_OFF_B        GPIO_PIN_RESET

#define TL_GREEN_A      GPIO_PIN_RESET
#define TL_GREEN_B      GPIO_PIN_SET

#define TL_YELLOW_A     GPIO_PIN_SET
#define TL_YELLOW_B     GPIO_PIN_RESET

#define TL_RED_A        GPIO_PIN_SET
#define TL_RED_B        GPIO_PIN_SET

#define LANE_1          1
#define LANE_2          2

typedef enum {
    TL_OFF = 0,
    TL_RED,
    TL_YELLOW,
    TL_AMBER = TL_YELLOW,
    TL_GREEN
} TrafficColor_t;

void traffic_init(void);
void traffic_set(uint8_t lane, TrafficColor_t color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
