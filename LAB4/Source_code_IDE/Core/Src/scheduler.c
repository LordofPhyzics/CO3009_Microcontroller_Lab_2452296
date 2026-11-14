#include "scheduler.h"

sTask SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_num_tasks = 0;
uint8_t Error_code_G = 0;
static volatile uint32_t system_time_ms = 0;

// Insert tasks according to the Delta-List order
static void SCH_Insert_Sorted(sTask newTask) {
    uint8_t i = 0;
    while (i < current_num_tasks && newTask.Delay >= SCH_tasks_G[i].Delay) {
        newTask.Delay -= SCH_tasks_G[i].Delay;
        i++;
    }

    if (i < current_num_tasks) {
        SCH_tasks_G[i].Delay -= newTask.Delay;
    }

    for (uint8_t j = current_num_tasks; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    SCH_tasks_G[i] = newTask;
    current_num_tasks++;
}

void SCH_Init(void) {
    current_num_tasks = 0;
    Error_code_G = 0;
    system_time_ms = 0;
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = 0x0000;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    if (current_num_tasks >= SCH_MAX_TASKS || pFunction == 0x0000) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_MAX_TASKS;
    }

    // Find an unused TaskID
    uint32_t newTaskID = 1;
    for (uint32_t id = 1; id <= SCH_MAX_TASKS; id++) {
        uint8_t used = 0;
        for (uint8_t i = 0; i < current_num_tasks; i++) {
            if (SCH_tasks_G[i].TaskID == id) {
                used = 1;
                break;
            }
        }
        if (!used) {
            newTaskID = id;
            break;
        }
    }

    sTask newTask;
    newTask.pTask  = pFunction;
    newTask.Delay  = (DELAY >= TICK) ? (DELAY / TICK) : DELAY;
    newTask.Period = (PERIOD >= TICK) ? (PERIOD / TICK) : PERIOD;
    newTask.RunMe = (newTask.Delay == 0) ? 1 : 0;
    newTask.TaskID = newTaskID;

    SCH_Insert_Sorted(newTask);
    return newTaskID;
}

// SCH_Update O(1): only check the task at the front of the queue
void SCH_Update(void) {
    system_time_ms += TICK;

    if (current_num_tasks > 0 && SCH_tasks_G[0].pTask != 0x0000) {
        if (SCH_tasks_G[0].Delay > 0) {
            SCH_tasks_G[0].Delay--;
        }
        if (SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }
    }
}

void SCH_Dispatch_Tasks(void) {
    while (current_num_tasks > 0 && SCH_tasks_G[0].Delay == 0 && SCH_tasks_G[0].RunMe > 0) {
        sTask dueTask = SCH_tasks_G[0];

        // Remove a task from the front of the array
        for (uint8_t i = 0; i < current_num_tasks - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        current_num_tasks--;
        SCH_tasks_G[current_num_tasks].pTask  = 0x0000;
        SCH_tasks_G[current_num_tasks].Delay  = 0;
        SCH_tasks_G[current_num_tasks].Period = 0;
        SCH_tasks_G[current_num_tasks].RunMe  = 0;
        SCH_tasks_G[current_num_tasks].TaskID = 0;

        if (current_num_tasks > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        (*dueTask.pTask)();

        // If it is a recurring task, add it back to the queue.
        if (dueTask.Period > 0) {
            dueTask.Delay = dueTask.Period;
            dueTask.RunMe = 0;
            SCH_Insert_Sorted(dueTask);
        }
    }

    HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    int8_t foundIndex = -1;
    for (uint8_t i = 0; i < current_num_tasks; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return RETURN_ERROR;
    }

    if (foundIndex < current_num_tasks - 1) {
        SCH_tasks_G[foundIndex + 1].Delay += SCH_tasks_G[foundIndex].Delay;
    }

    for (uint8_t i = foundIndex; i < current_num_tasks - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }
    current_num_tasks--;
    SCH_tasks_G[current_num_tasks].pTask  = 0x0000;
    SCH_tasks_G[current_num_tasks].Delay  = 0;
    SCH_tasks_G[current_num_tasks].Period = 0;
    SCH_tasks_G[current_num_tasks].RunMe  = 0;
    SCH_tasks_G[current_num_tasks].TaskID = 0;

    return RETURN_NORMAL;
}

uint32_t get_time(void) {
    return system_time_ms;
}
