/*
 * wdt.c
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */

#include "wdt.h"
#include "main.h"
#include "config.h"


uint32_t notifyvalue;
/* USER CODE END Header_Watchdog_task */
void Watchdog_task(void *argument)
{
  /* USER CODE BEGIN Watchdog_task */
	/* Infinite loop */

	for(;;)
	{
		xTaskNotifyWait(0x0, 0x0, &notifyvalue, pdMS_TO_TICKS(300));

		if(notifyvalue==0x7)
		{
			ulTaskNotifyValueClear(NULL, 0x7);
#if WATCHDOG_EN
			HAL_IWDG_Refresh(&hiwdg);
#endif
		}

		osDelay(100);

	}
  /* USER CODE END Watchdog_task */
}

