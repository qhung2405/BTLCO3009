/*
 * fsm_tuning.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#include "fsm_tuning.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "lcd.h"
#include "fsm_automatic.h"
#include <stdio.h>

static TuningState_t tuning_state = TUNE_RED;
static uint8_t temp_red    = DEFAULT_TIME_RED;
static uint8_t temp_yellow = DEFAULT_TIME_YELLOW;
static uint8_t temp_green  = DEFAULT_TIME_GREEN;
static uint8_t dual_reset_locked = 0;

/* Show the current tuning parameter on LEDs and LCD */
static void fsm_tuning_update_display(void) {
    char row1[17];

    switch (tuning_state) {
        case TUNE_RED:
            traffic_set(LANE_1, TL_RED);
            traffic_set(LANE_2, TL_RED);
            lcd_print_row(0, "CONFIG RED");
            snprintf(row1, sizeof(row1), "TIME = %02ds", temp_red);
            lcd_print_row(1, row1);
            break;

        case TUNE_YELLOW:
            traffic_set(LANE_1, TL_YELLOW);
            traffic_set(LANE_2, TL_YELLOW);
            lcd_print_row(0, "CONFIG YELLOW");
            snprintf(row1, sizeof(row1), "TIME = %02ds", temp_yellow);
            lcd_print_row(1, row1);
            break;

        case TUNE_GREEN:
            traffic_set(LANE_1, TL_GREEN);
            traffic_set(LANE_2, TL_GREEN);
            lcd_print_row(0, "CONFIG GREEN");
            snprintf(row1, sizeof(row1), "TIME = %02ds", temp_green);
            lcd_print_row(1, row1);
            break;

        case TUNE_ERROR:
            traffic_set(LANE_1, TL_RED);
            traffic_set(LANE_2, TL_RED);
            lcd_print_row(0, "CONFIG ERR");
            lcd_print_row(1, "R != Y + G");
            break;

        default:
            break;
    }
}

/* Return pointer to the timing variable currently being edited */
static uint8_t* fsm_tuning_active_value(void) {
    if (tuning_state == TUNE_RED) {
        return &temp_red;
    } else if (tuning_state == TUNE_YELLOW) {
        return &temp_yellow;
    } else {
        return &temp_green;
    }
}

/* Enter CONFIG mode and copy current timings to temp variables */
void fsm_tuning_enter(void) {
    system_mode = MODE_TUNING;
    temp_red    = time_red;
    temp_yellow = time_yellow;
    temp_green  = time_green;
    dual_reset_locked = 0;

    clearTimer(TIMER_TUNING);
    tuning_state = TUNE_RED;
    fsm_tuning_update_display();
}

/* Run CONFIG mode FSM */
void fsm_tuning_run(void) {
    /* BTN_1: discard changes and go back to AUTO */
    if (isButtonPressed(BTN_1)) {
        clearTimer(TIMER_TUNING);
        fsm_automatic_enter();
        return;
    }

    /* Show error message briefly before reverting */
    if (tuning_state == TUNE_ERROR) {
        (void)isButtonPressed(BTN_2);
        (void)isButtonPressed(BTN_3);
        (void)isButtonPressed(BTN_4);

        if (timer_flag[TIMER_TUNING] == 1) {
            /* Restore saved timings and restart from RED */
            temp_red    = time_red;
            temp_yellow = time_yellow;
            temp_green  = time_green;
            tuning_state = TUNE_RED;
            fsm_tuning_update_display();
        }
        return;
    }

    uint8_t *active_val = fsm_tuning_active_value();

    /* Press BTN_2 + BTN_3 together to reset current value to 1s */
    if (isButtonDown(BTN_2) && isButtonDown(BTN_3)) {
        if (!dual_reset_locked) {
            *active_val = MIN_LIGHT_TIME;
            dual_reset_locked = 1;
            fsm_tuning_update_display();
        }
        clearButtonFlags(BTN_2);
        clearButtonFlags(BTN_3);
        return;
    } else if (!isButtonDown(BTN_2) && !isButtonDown(BTN_3)) {
        dual_reset_locked = 0;
    }

    /* BTN_2: increment value (wraps around at MAX_LIGHT_TIME) */
    if (isButtonPressed(BTN_2) || isButtonLongPressed(BTN_2)) {
        if (*active_val >= MAX_LIGHT_TIME) {
            *active_val = MIN_LIGHT_TIME;
        } else {
            (*active_val)++;
        }
        fsm_tuning_update_display();
        return;
    }

    /* BTN_3: decrement value (wraps around at MIN_LIGHT_TIME) */
    if (isButtonPressed(BTN_3) || isButtonLongPressed(BTN_3)) {
        if (*active_val <= MIN_LIGHT_TIME) {
            *active_val = MAX_LIGHT_TIME;
        } else {
            (*active_val)--;
        }
        fsm_tuning_update_display();
        return;
    }

    /* BTN_4: move to next color, or validate and save on GREEN */
    if (isButtonPressed(BTN_4)) {
        if (tuning_state == TUNE_RED) {
            tuning_state = TUNE_YELLOW;
            fsm_tuning_update_display();
        } else if (tuning_state == TUNE_YELLOW) {
            tuning_state = TUNE_GREEN;
            fsm_tuning_update_display();
        } else if (tuning_state == TUNE_GREEN) {
            /* Check that RED == YELLOW + GREEN before saving */
            if ((uint16_t)temp_red == ((uint16_t)temp_yellow + (uint16_t)temp_green)) {
                time_red    = temp_red;
                time_yellow = temp_yellow;
                time_green  = temp_green;
                fsm_automatic_enter();
            } else {
                tuning_state = TUNE_ERROR;
                fsm_tuning_update_display();
                setTimer(TIMER_TUNING, 1500);
            }
        }
    }
}
