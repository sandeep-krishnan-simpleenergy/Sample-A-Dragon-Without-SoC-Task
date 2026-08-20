/*
 * fault_handler.c
 *
 *  Created on: 06-Jun-2022
 *      Author: electricals
 */

#include "fault_manager.h"
#include "flash_manager.h"
#include "main.h"
#include "string.h"
#include "cmsis_os.h"
#include "queue.h"


const stFaultErrCode_t stFaultTable[] =
{
	{ FAULT_CODE_001, 'D','F'},
	{ FAULT_CODE_001, 'R','F'},
	{ FAULT_CODE_002, 'D','F'},
	{ FAULT_CODE_002, 'R','F'},
	{ FAULT_CODE_003, 'D','F'},
	{ FAULT_CODE_003, 'R','F'},
	{ FAULT_CODE_004, 'D','F'},
	{ FAULT_CODE_004, 'R','F'},
	{ FAULT_CODE_005, 'D','F'},
	{ FAULT_CODE_005, 'R','F'},
	{ FAULT_CODE_006, 'D','F'},
	{ FAULT_CODE_006, 'R','F'}
};



stFaultErrCode_t stFaultCode;


void CanErrorHandler()
{

}

void CanErrorRecovery()
{

}


void TimeoutTimer(uint32_t prev)
{

	if((HAL_GetTick()-prev)>400)
	{
		return ;
	}
}

/* USER CODE BEGIN Header_errManagerTask */
/**
* @brief Function implementing the errManager thread.
* @param argument: Not used
* @retval None
*/

faultState_t faultSatate;

/* USER CODE END Header_errManagerTask */
void errManagerTask(void *argument)
{
  /* USER CODE BEGIN errManagerTask */
  uint8_t recieved_data[FAULT_LOG_QUEUE_SIZE];

  /* Infinite loop */
  for(;;)
  {
	 memset(recieved_data,0,FAULT_LOG_QUEUE_SIZE);
	 //write request

	 if (xQueueReceive(errWriteHandlerQueue, &recieved_data[0], 1) == pdTRUE){

		memcpy(&stFaultCode.error_code,&recieved_data[0],7);
		memcpy(&stFaultCode.err_occurrance,&recieved_data[2],7);
		memcpy(&stFaultCode.err_counter,&recieved_data[3],7);
		stFaultCode.stFaulttimeStamp.date=12;
		stFaultCode.stFaulttimeStamp.hr=13;
		stFaultCode.stFaulttimeStamp.min=7;
		stFaultCode.stFaulttimeStamp.month=9;
		stFaultCode.stFaulttimeStamp.year=22;

		 faultSatate = stateFault_WRITE;
	 }
	 else{

	 }

	 //Read request
	 if (xQueueReceive(errReadHandlerQueue, &recieved_data[0], 1) == pdTRUE){

		 memcpy(&stFaultCode.error_code,&recieved_data[0],7);
		 faultSatate = stateFault_READ;
	 }
	 else{

	 }
	 switch(faultSatate)
	 {
		 case stateFault_IDLE:

		 	 break;
		 case stateFault_READ:
			 //Send read request
			if (xQueueSend(flashReadHandlerQueue,&recieved_data[0], 100) != pdPASS){

			}
			 faultSatate  = stateFault_IDLE;
			 break;
		 case stateFault_WRITE:
			 //Send write request
				if (xQueueSend(flashWriteHandlerQueue,&recieved_data[0], 100) != pdPASS){

				}
			 faultSatate  = stateFault_IDLE;
			 break;
		 default:
			 break;
	 }

	 //Write request for flash
	 if (xQueueReceive(flashWriteHandlerQueue, &recieved_data[0], 1) == pdTRUE){

		 memcpy(&stFaultCode.error_code,&recieved_data[0],7);
		 flashState = stateFlash_WRITE;
	 }
	 else{

	 }

	 //Read request for flash
	 if (xQueueReceive(flashReadHandlerQueue, &recieved_data[0], 1) == pdTRUE){

		 memcpy(&stFaultCode.error_code,&recieved_data[0],7);
		 flashState = stateFault_READ;
	 }
	 else{

	 }

	 sysFlashManager();

	 xTaskNotify(watchdogHandle,0x4,eSetBits);
     osDelay(100);

  }
  /* USER CODE END errManagerTask */

}
