/*
 * software_timer.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_SOFTWARE_TIMERS     10
#define TIMER_TICK_MS           10  // 10ms tick, must match scheduler

enum {
    TIMER_AUTO = 0,     // 1s countdown & boot splash
    TIMER_LCD,          // LCD refresh in AUTO mode
    TIMER_MANUAL,       // yellow transition in MANUAL mode
    TIMER_TUNING        // config error banner timeout
};

extern uint8_t timer_flag[MAX_SOFTWARE_TIMERS];

void setTimer(uint8_t index, uint32_t duration_ms);
void clearTimer(uint8_t index);
void timerRun(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
