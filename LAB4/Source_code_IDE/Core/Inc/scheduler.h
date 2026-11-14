#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include "main.h"
#include <stdint.h>

//Timer 10ms
#define TICK                10

// Maximum tasks in system
#define SCH_MAX_TASKS       40
#define NO_TASK_ID          0

// Return codes and error codes
#define RETURN_NORMAL                       0
#define RETURN_ERROR                        1
#define ERROR_SCH_TOO_MANY_TASKS            1
#define ERROR_SCH_CANNOT_DELETE_TASK        2

typedef struct {
    void (*pTask)(void);    // Function pointer pointing to a task
    uint32_t Delay;         // Delay time (in ticks)
    uint32_t Period;        // Repetition cycle (in ticks, 0 = one-shot)
    uint8_t  RunMe;         // Flag indicating it is time to execute
    uint32_t TaskID;        // ID task
} sTask;

// 4 fucntions require
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);

void SCH_Init(void);
uint32_t get_time(void);

#endif /* INC_SCHEDULER_H_ */
