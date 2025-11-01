/*
 * error.c
 *
 *  Created on: Oct 30, 2025
 *      Author: tanvietvo
 */

#include "main.h"

unsigned char Error_code_G = 0;

static unsigned char Last_error_code_G = 0;
static uint32_t Error_tick_count_G = 0;

void SCH_Report_Status()
{
	#ifdef SCH_REPORT_ERRORS
	if (Error_code_G != Last_error_code_G)
	{
		uint8_t errorCodeValue = 255 - Error_code_G;
		GPIOB->ODR = (GPIOB->ODR & 0xFF00) | errorCodeValue;
		Last_error_code_G = Error_code_G;
		if (Error_code_G != 0)
		{
			Error_tick_count_G = 60000;
		}
		else
		{
			Error_tick_count_G = 0;
		}
	}
	else
	{
		if (Error_tick_count_G != 0)
		{
			if (--Error_tick_count_G == 0)
			{
				Error_code_G = 0;
				GPIOB->ODR = (GPIOB->ODR & 0xFF00) | 0x00FF;
			}
		}
	}
 	#endif
}
