/*
 * scheduler.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t next_task_id = 1;

static uint32_t SCH_Generate_TaskID(void) {
    uint32_t id = next_task_id++;
    if (next_task_id == NO_TASK_ID) {
        next_task_id = 1;
    }
    return id;
}

// Insert task into delta queue ordered by relative delay
static uint32_t SCH_Add_Task_Internal(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD, uint32_t taskID) {
    if (pFunc == 0 || SCH_count >= SCH_MAX_TASKS) {
        return NO_TASK_ID;
    }

    // Protect queue against timer ISR
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t insert_idx = 0;
    uint32_t remaining_delay = DELAY;

    while (insert_idx < SCH_count && remaining_delay >= SCH_tasks_G[insert_idx].Delay) {
        remaining_delay -= SCH_tasks_G[insert_idx].Delay;
        insert_idx++;
    }

    if (insert_idx < SCH_count) {
        SCH_tasks_G[insert_idx].Delay -= remaining_delay;
    }

    for (uint32_t j = SCH_count; j > insert_idx; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    SCH_tasks_G[insert_idx].pTask  = pFunc;
    SCH_tasks_G[insert_idx].Delay  = remaining_delay;
    SCH_tasks_G[insert_idx].Period = PERIOD;
    SCH_tasks_G[insert_idx].RunMe  = 0;
    SCH_tasks_G[insert_idx].TaskID = taskID;

    SCH_count++;

    if (!primask) {
        __enable_irq();
    }

    return taskID;
}

void SCH_Init(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    SCH_count = 0;
    next_task_id = 1;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = 0;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }

    if (!primask) {
        __enable_irq();
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    uint32_t id = SCH_Generate_TaskID();
    return SCH_Add_Task_Internal(pFunc, DELAY, PERIOD, id);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID || SCH_count == 0) {
        return 0;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t target_idx = SCH_MAX_TASKS;
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            target_idx = i;
            break;
        }
    }

    if (target_idx == SCH_MAX_TASKS) {
        if (!primask) {
            __enable_irq();
        }
        return 0;
    }

    // Pass remaining delay to the next task so its timing stays intact
    if (target_idx < SCH_count - 1) {
        SCH_tasks_G[target_idx + 1].Delay += SCH_tasks_G[target_idx].Delay;
        if (target_idx == 0 && SCH_tasks_G[0].RunMe == 1 && SCH_tasks_G[1].Delay == 0) {
            SCH_tasks_G[1].RunMe = 1;
        }
    }

    for (uint32_t j = target_idx; j < SCH_count - 1; j++) {
        SCH_tasks_G[j] = SCH_tasks_G[j + 1];
    }

    SCH_count--;
    SCH_tasks_G[SCH_count].pTask  = 0;
    SCH_tasks_G[SCH_count].Delay  = 0;
    SCH_tasks_G[SCH_count].Period = 0;
    SCH_tasks_G[SCH_count].RunMe  = 0;
    SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

    if (!primask) {
        __enable_irq();
    }

    return 1;
}

// Run in 10ms timer ISR (O(1))
void SCH_Update(void) {
    if (SCH_count == 0) {
        return;
    }

    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }

    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void) {
    if (SCH_count == 0) {
        return;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (SCH_tasks_G[0].RunMe > 0) {
        sTask current_task = SCH_tasks_G[0];

        for (uint32_t i = 0; i < SCH_count - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask  = 0;
        SCH_tasks_G[SCH_count].Delay  = 0;
        SCH_tasks_G[SCH_count].Period = 0;
        SCH_tasks_G[SCH_count].RunMe  = 0;
        SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

        // Next task with 0 delay is also due on this tick
        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        // Re-queue periodic task keeping its original TaskID
        if (current_task.Period > 0) {
            SCH_Add_Task_Internal(current_task.pTask, current_task.Period, current_task.Period, current_task.TaskID);
        }

        if (!primask) {
            __enable_irq();
        }

        // Execute outside critical section
        if (current_task.pTask != 0) {
            (*current_task.pTask)();
        }
    } else {
        if (!primask) {
            __enable_irq();
        }
    }
}
