/*
 * global.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* Default timing values in seconds (8s Red = 3s Yellow + 5s Green) */
#define DEFAULT_TIME_RED        8
#define DEFAULT_TIME_YELLOW     3
#define DEFAULT_TIME_GREEN      5

#define MIN_LIGHT_TIME          1
#define MAX_LIGHT_TIME          99

/* Main system modes */
typedef enum {
    MODE_INIT = 0,
    MODE_AUTO,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode_t;

/* Shared state and timing variables */
extern SystemMode_t system_mode;
extern uint8_t time_red;
extern uint8_t time_yellow;
extern uint8_t time_green;

/* Init and main FSM runner */
void global_init(void);
void system_fsm_run(void);

#endif /* INC_GLOBAL_H_ */
