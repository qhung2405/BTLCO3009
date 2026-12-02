/*
 * scheduler.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include "main.h"

/* Maximum number of concurrent tasks supported by the scheduler */
#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0

/* Task Control Block (TCB) structure using relative delay (Delta Queue) */
typedef struct {
    void     (*pTask)(void);    /* Pointer to the task function */
    uint32_t Delay;             /* Relative delay in ticks (10 ms) */
    uint32_t Period;            /* Repeat period in ticks */
    uint8_t  RunMe;             /* Flag indicating the task is ready to execute */
    uint32_t TaskID;            /* Unique task identifier */
} sTask;

/* Core Scheduler APIs */
void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);
void     SCH_Dispatch_Tasks(void);

#endif /* INC_SCHEDULER_H_ */
