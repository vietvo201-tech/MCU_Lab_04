/*
 * scheduler.h
 *
 *  Created on: Oct 30, 2025
 *      Author: tanvietvo
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

typedef struct TASK_STRUCT
{
	void (*pTask)(void);
	uint32_t Delay;
	uint32_t Period;
	uint8_t RunMe;
	uint32_t TaskID;
	struct TASK_STRUCT *pNext;
} sTask;

#define SCH_MAX_TASKS 40
#define NO_TASKS_ID   0

#define RETURN_NORMAL 0
#define RETURN_ERROR  1

#define WHEEL_SIZE    256

extern sTask SCH_tasks_G[SCH_MAX_TASKS];

void SCH_Init();
void SCH_Update();
unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int, unsigned int);
void SCH_Dispatch_Tasks();
unsigned char SCH_Delete_Task(const uint32_t);
void SCH_Go_To_Sleep();

#endif /* INC_SCHEDULER_H_ */
