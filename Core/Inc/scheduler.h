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

#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0

// Delta-queue task control block
typedef struct {
    void     (*pTask)(void);
    uint32_t Delay;             // relative delay in 10ms ticks
    uint32_t Period;            // repeat period in ticks
    uint8_t  RunMe;
    uint32_t TaskID;
} sTask;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);
void     SCH_Dispatch_Tasks(void);

#endif /* INC_SCHEDULER_H_ */
