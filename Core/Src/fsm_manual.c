/*
 * fsm_manual.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "lcd.h"
#include "fsm_tuning.h"

static ManualState_t manual_state = MAN_GREEN1_RED2;

/* Update LEDs and LCD for the given manual state */
static void fsm_manual_apply_state(ManualState_t next_state) {
    manual_state = next_state;

    switch (manual_state) {
        case MAN_GREEN1_RED2:
            traffic_set(LANE_1, TL_GREEN);
            traffic_set(LANE_2, TL_RED);
            lcd_print_row(0, "MODE: MANUAL");
            lcd_print_row(1, "L1:GRN   L2:RED");
            break;

        case MAN_YELLOW1_RED2:
            traffic_set(LANE_1, TL_YELLOW);
            traffic_set(LANE_2, TL_RED);
            lcd_print_row(0, "MODE: MANUAL");
            lcd_print_row(1, "L1:YEL   L2:RED");
            break;

        case MAN_RED1_GREEN2:
            traffic_set(LANE_1, TL_RED);
            traffic_set(LANE_2, TL_GREEN);
            lcd_print_row(0, "MODE: MANUAL");
            lcd_print_row(1, "L1:RED   L2:GRN");
            break;

        case MAN_RED1_YELLOW2:
            traffic_set(LANE_1, TL_RED);
            traffic_set(LANE_2, TL_YELLOW);
            lcd_print_row(0, "MODE: MANUAL");
            lcd_print_row(1, "L1:RED   L2:YEL");
            break;

        case MAN_SAFE_TRANSITION:
            /* Brief yellow phase on Lane 2 before giving Lane 1 green */
            traffic_set(LANE_1, TL_RED);
            traffic_set(LANE_2, TL_YELLOW);
            lcd_print_row(0, "MANUAL SAFE...");
            lcd_print_row(1, "L1:RED   L2:YEL");
            setTimer(TIMER_MANUAL, 1500);
            break;

        default:
            fsm_manual_apply_state(MAN_GREEN1_RED2);
            break;
    }
}

/* Enter MANUAL mode (starts at L1 green, L2 red) */
void fsm_manual_enter(void) {
    system_mode = MODE_MANUAL;
    clearTimer(TIMER_MANUAL);
    fsm_manual_apply_state(MAN_GREEN1_RED2);
}

/* Run MANUAL mode FSM */
void fsm_manual_run(void) {
    /* BTN_1 switches to CONFIG mode */
    if (isButtonPressed(BTN_1)) {
        clearTimer(TIMER_MANUAL);
        fsm_tuning_enter();
        return;
    }

    /* Wait for safe yellow transition to finish */
    if (manual_state == MAN_SAFE_TRANSITION) {
        /* Flush button presses while transitioning */
        (void)isButtonPressed(BTN_2);
        (void)isButtonPressed(BTN_3);
        (void)isButtonPressed(BTN_4);

        if (timer_flag[TIMER_MANUAL] == 1) {
            fsm_manual_apply_state(MAN_GREEN1_RED2);
        }
        return;
    }

    /* BTN_2: next state */
    if (isButtonPressed(BTN_2)) {
        ManualState_t next = (ManualState_t)((manual_state + 1) % 4);
        fsm_manual_apply_state(next);
        return;
    }

    /* BTN_3: previous state */
    if (isButtonPressed(BTN_3)) {
        ManualState_t prev = (ManualState_t)((manual_state + 3) % 4);
        fsm_manual_apply_state(prev);
        return;
    }

    /* BTN_4: reset to default state (use yellow clearance if L2 is green) */
    if (isButtonPressed(BTN_4)) {
        if (manual_state == MAN_RED1_GREEN2) {
            fsm_manual_apply_state(MAN_SAFE_TRANSITION);
        } else {
            fsm_manual_apply_state(MAN_GREEN1_RED2);
        }
    }
}
