/*
 * fsm_automatic.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"
#include "lcd.h"
#include "dht20.h"
#include "fsm_manual.h"
#include <stdio.h>

static AutoState_t auto_state = AUTO_INIT;
static uint8_t lane1_countdown = 0;
static uint8_t lane2_countdown = 0;
static uint8_t env_detail_view = 0; /* 0: normal view, 1: full temp/humidity view */

/* Refresh the 16x2 LCD based on the current view */
static void fsm_automatic_update_lcd(void) {
    char row0[17];
    char row1[17];

    float temp = dht20_get_temperature();
    float humi = dht20_get_humidity();

    /* Format as integer tenths to avoid requiring -u _printf_float in newlib-nano */
    int temp_x10 = (int)(temp * 10.0f + ((temp >= 0.0f) ? 0.5f : -0.5f));
    int temp_int = temp_x10 / 10;
    int temp_dec = (temp_x10 < 0) ? -(temp_x10 % 10) : (temp_x10 % 10);

    int humi_x10 = (int)(humi * 10.0f + 0.5f);
    if (humi_x10 < 0) {
        humi_x10 = 0;
    }
    int humi_int = humi_x10 / 10;
    int humi_dec = humi_x10 % 10;

    if (env_detail_view == 1) {
        snprintf(row0, sizeof(row0), "TEMP: %2d.%d C", temp_int, temp_dec);
        snprintf(row1, sizeof(row1), "HUMI: %2d.%d %%RH", humi_int, humi_dec);
    } else {
        char c1 = 'R';
        char c2 = 'R';

        if (auto_state == AUTO_GREEN1_RED2) {
            c1 = 'G';
            c2 = 'R';
        } else if (auto_state == AUTO_YELLOW1_RED2) {
            c1 = 'Y';
            c2 = 'R';
        } else if (auto_state == AUTO_RED1_GREEN2) {
            c1 = 'R';
            c2 = 'G';
        } else if (auto_state == AUTO_RED1_YELLOW2) {
            c1 = 'R';
            c2 = 'Y';
        }

        snprintf(row0, sizeof(row0), "AUTO %2d.%dC %2d%%", temp_int, temp_dec, (humi_x10 + 5) / 10);
        snprintf(row1, sizeof(row1), "L1:%c%02d   L2:%c%02d", c1, lane1_countdown, c2, lane2_countdown);
    }

    lcd_print_row(0, row0);
    lcd_print_row(1, row1);
}

/* Show startup screen for 1.5s before entering AUTO */
void fsm_automatic_enter_init(void) {
    system_mode = MODE_INIT;
    auto_state = AUTO_INIT;

    traffic_set(LANE_1, TL_RED);
    traffic_set(LANE_2, TL_RED);

    lcd_print_row(0, "TRAFFIC LIGHT");
    lcd_print_row(1, "CO3009 - READY");

    setTimer(TIMER_AUTO, 1500);
}

/* Start AUTO mode with Lane 1 green and Lane 2 red */
void fsm_automatic_enter(void) {
    system_mode = MODE_AUTO;
    auto_state = AUTO_GREEN1_RED2;
    env_detail_view = 0;

    lane1_countdown = time_green;
    lane2_countdown = time_red;

    traffic_set(LANE_1, TL_GREEN);
    traffic_set(LANE_2, TL_RED);

    setTimer(TIMER_AUTO, 1000);
    setTimer(TIMER_LCD, 250);
    fsm_automatic_update_lcd();
}

/* Run INIT and AUTO state machine */
void fsm_automatic_run(void) {
    if (system_mode == MODE_INIT) {
        if (timer_flag[TIMER_AUTO] == 1) {
            fsm_automatic_enter();
        }
        return;
    }

    /* BTN_1 switches to MANUAL mode */
    if (isButtonPressed(BTN_1)) {
        clearTimer(TIMER_AUTO);
        clearTimer(TIMER_LCD);
        fsm_manual_enter();
        return;
    }

    /* BTN_4 toggles full sensor view */
    if (isButtonPressed(BTN_4)) {
        env_detail_view = !env_detail_view;
        fsm_automatic_update_lcd();
    }

    /* 1s countdown tick */
    if (timer_flag[TIMER_AUTO] == 1) {
        setTimer(TIMER_AUTO, 1000);

        if (lane1_countdown > 0) {
            lane1_countdown--;
        }
        if (lane2_countdown > 0) {
            lane2_countdown--;
        }

        switch (auto_state) {
            case AUTO_GREEN1_RED2:
                if (lane1_countdown == 0) {
                    auto_state = AUTO_YELLOW1_RED2;
                    lane1_countdown = time_yellow;
                    traffic_set(LANE_1, TL_YELLOW);
                    traffic_set(LANE_2, TL_RED);
                }
                break;

            case AUTO_YELLOW1_RED2:
                if (lane1_countdown == 0) {
                    auto_state = AUTO_RED1_GREEN2;
                    lane1_countdown = time_red;
                    lane2_countdown = time_green;
                    traffic_set(LANE_1, TL_RED);
                    traffic_set(LANE_2, TL_GREEN);
                }
                break;

            case AUTO_RED1_GREEN2:
                if (lane2_countdown == 0) {
                    auto_state = AUTO_RED1_YELLOW2;
                    lane2_countdown = time_yellow;
                    traffic_set(LANE_1, TL_RED);
                    traffic_set(LANE_2, TL_YELLOW);
                }
                break;

            case AUTO_RED1_YELLOW2:
                if (lane2_countdown == 0) {
                    auto_state = AUTO_GREEN1_RED2;
                    lane1_countdown = time_green;
                    lane2_countdown = time_red;
                    traffic_set(LANE_1, TL_GREEN);
                    traffic_set(LANE_2, TL_RED);
                }
                break;

            default:
                fsm_automatic_enter();
                return;
        }

        fsm_automatic_update_lcd();
    }

    /* Periodic LCD refresh for sensor values */
    if (timer_flag[TIMER_LCD] == 1) {
        setTimer(TIMER_LCD, 250);
        fsm_automatic_update_lcd();
    }
}
