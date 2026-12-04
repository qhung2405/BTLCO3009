/*
 * fsm_automatic.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

#include <stdint.h>

/* States for automatic mode */
typedef enum {
    AUTO_INIT = 0,
    AUTO_GREEN1_RED2,
    AUTO_YELLOW1_RED2,
    AUTO_RED1_GREEN2,
    AUTO_RED1_YELLOW2
} AutoState_t;

void fsm_automatic_enter_init(void);
void fsm_automatic_enter(void);
void fsm_automatic_run(void);

#endif /* INC_FSM_AUTOMATIC_H_ */
