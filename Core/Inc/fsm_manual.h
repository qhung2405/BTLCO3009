/*
 * fsm_manual.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#ifndef INC_FSM_MANUAL_H_
#define INC_FSM_MANUAL_H_

#include <stdint.h>

/* States for manual mode */
typedef enum {
    MAN_GREEN1_RED2 = 0,
    MAN_YELLOW1_RED2,
    MAN_RED1_GREEN2,
    MAN_RED1_YELLOW2,
    MAN_SAFE_TRANSITION
} ManualState_t;

void fsm_manual_enter(void);
void fsm_manual_run(void);

#endif /* INC_FSM_MANUAL_H_ */
