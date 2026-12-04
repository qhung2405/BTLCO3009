/*
 * fsm_tuning.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Admin
 */

#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

/* States for config/tuning mode */
typedef enum {
    TUNE_RED = 0,
    TUNE_YELLOW,
    TUNE_GREEN,
    TUNE_ERROR
} TuningState_t;

void fsm_tuning_enter(void);
void fsm_tuning_run(void);

#endif /* INC_FSM_TUNING_H_ */
