/*
 * scheduler.c
 *
 *  Created on: Oct 30, 2025
 *      Author: tanvietvo
 */

#include "main.h"

//sTask SCH_tasks_G[SCH_MAX_TASKS];
static sTask g_task_pool[SCH_MAX_TASKS];
static sTask* g_free_tasks_list;

static sTask* g_timer_wheel[WHEEL_SIZE];
static uint8_t g_current_tick_index = 0;

void SCH_Init()
{
//	unsigned char i;
//	for (i = 0; i < SCH_MAX_TASKS; i++)
//	{
//		SCH_Delete_Task(i);
//	}

	for (int i = 0; i < WHEEL_SIZE; i++)
	{
		g_timer_wheel[i] = NULL;
	}

	g_free_tasks_list = &g_task_pool[0];
	for (int i = 0; i < SCH_MAX_TASKS - 1; i++)
	{
		g_task_pool[i].pNext = &g_task_pool[i+1];
	}
	g_task_pool[SCH_MAX_TASKS - 1].pNext = NULL;

	Error_code_G = 0;
//	Watchdog_init();
}

void SCH_Update()
{
//	unsigned char index;
//	for (index = 0; index < SCH_MAX_TASKS; index++)
//	{
//		if (SCH_tasks_G[index].pTask)
//		{
//			if (SCH_tasks_G[index].Delay == 0)
//			{
//				SCH_tasks_G[index].RunMe += 1;
//				if (SCH_tasks_G[index].Period)
//				{
//					SCH_tasks_G[index].Delay = SCH_tasks_G[index].Period;
//				}
//			}
//			else
//			{
//				SCH_tasks_G[index].Delay -= 1;
//			}
//		}
//	}

	g_current_tick_index = (g_current_tick_index + 1) % WHEEL_SIZE;
	sTask* expired_tasks_list = g_timer_wheel[g_current_tick_index];
	g_timer_wheel[g_current_tick_index] = NULL;

	while (expired_tasks_list != NULL)
	{
		sTask* current_task = expired_tasks_list;
		expired_tasks_list = expired_tasks_list->pNext;

		current_task->RunMe = 1;

		if (current_task->Period > 0)
		{
			uint32_t new_delay = current_task->Period;
			uint8_t expiration_index = (g_current_tick_index + new_delay) % WHEEL_SIZE;

			current_task->pNext = g_timer_wheel[expiration_index];
			g_timer_wheel[expiration_index] = current_task;
		}
		else
		{
			current_task->pNext = g_free_tasks_list;
			g_free_tasks_list = current_task;
		}
	}
}

unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int DELAY, unsigned int PERIOD)
{
//	unsigned char index = 0;
//	while ((SCH_tasks_G[index].pTask != 0) && (index < SCH_MAX_TASKS))
//	{
//		index++;
//	}
//
//	if (index == SCH_MAX_TASKS)
//	{
//		Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
//		return SCH_MAX_TASKS;
//	}
//
//	SCH_tasks_G[index].pTask = pFunction;
//	SCH_tasks_G[index].Delay = DELAY;
//	SCH_tasks_G[index].Period = PERIOD;
//	SCH_tasks_G[index].RunMe = 0;
//
//	return index;

	if (g_free_tasks_list == NULL)
	{
		Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
		return SCH_MAX_TASKS;
	}
	sTask* new_task = g_free_tasks_list;
	g_free_tasks_list = g_free_tasks_list->pNext;

	new_task->pTask = pFunction;
	new_task->Period = PERIOD;
	new_task->RunMe = 0;

	uint8_t expiration_index = (g_current_tick_index + DELAY) % WHEEL_SIZE;
	new_task->pNext = g_timer_wheel[expiration_index];
	g_timer_wheel[expiration_index] = new_task;

	return (new_task - g_task_pool);
}

void SCH_Dispatch_Tasks()
{
//	unsigned char index;
//	for (index = 0; index < SCH_MAX_TASKS; index++)
//	{
//		if (SCH_tasks_G[index].RunMe > 0)
//		{
//			 (*SCH_tasks_G[index].pTask)();
//			 SCH_tasks_G[index].RunMe -= 1;
//
//			 if (SCH_tasks_G[index].Period == 0)
//			 {
//				 SCH_Delete_Task(index);
//			 }
//		}
//	}

	for (int i = 0; i < SCH_MAX_TASKS; i++)
	{
		if (g_task_pool[i].RunMe > 0)
		{
			(*g_task_pool[i].pTask)();
			g_task_pool[i].RunMe = 0;
		}
	}

	SCH_Report_Status();
	SCH_Go_To_Sleep();
}

unsigned char SCH_Delete_Task(const uint32_t index)
{
	if (index >= SCH_MAX_TASKS)
	{
		Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
		return RETURN_ERROR;
	}

//	SCH_tasks_G[index].pTask = 0x0000;
//	SCH_tasks_G[index].Delay = 0;
//	SCH_tasks_G[index].Period = 0;
//	SCH_tasks_G[index].RunMe = 0;

	g_task_pool[index].pTask = NULL;
	return RETURN_NORMAL;
}

void SCH_Go_To_Sleep()
{

}
