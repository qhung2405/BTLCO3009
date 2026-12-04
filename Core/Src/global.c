/*
 * global.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#include "global.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

SystemMode_t system_mode = MODE_INIT;
uint8_t time_red    = DEFAULT_TIME_RED;
uint8_t time_yellow = DEFAULT_TIME_YELLOW;
uint8_t time_green  = DEFAULT_TIME_GREEN;

/* Reset timing defaults and start in INIT mode */
void global_init(void) {
    time_red    = DEFAULT_TIME_RED;
    time_yellow = DEFAULT_TIME_YELLOW;
    time_green  = DEFAULT_TIME_GREEN;

    system_mode = MODE_INIT;
    fsm_automatic_enter_init();
}

/* Main FSM dispatcher, called every 10ms */
void system_fsm_run(void) {
    switch (system_mode) {
        case MODE_INIT:
        case MODE_AUTO:
            fsm_automatic_run();
            break;
        case MODE_MANUAL:
            fsm_manual_run();
            break;
        case MODE_TUNING:
            fsm_tuning_run();
            break;
        default:
            global_init();
            break;
    }
}
