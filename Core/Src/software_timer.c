/*
 * software_timer.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "software_timer.h"

uint8_t timer_flag[MAX_SOFTWARE_TIMERS] = {0};
static uint32_t timer_counter[MAX_SOFTWARE_TIMERS] = {0};

void setTimer(uint8_t index, uint32_t duration_ms) {
    if (index >= MAX_SOFTWARE_TIMERS) {
        return;
    }
    timer_counter[index] = duration_ms / TIMER_TICK_MS;
    timer_flag[index] = (timer_counter[index] == 0) ? 1 : 0;
}

void clearTimer(uint8_t index) {
    if (index >= MAX_SOFTWARE_TIMERS) {
        return;
    }
    timer_counter[index] = 0;
    timer_flag[index] = 0;
}

// Call every 10ms from scheduler
void timerRun(void) {
    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
