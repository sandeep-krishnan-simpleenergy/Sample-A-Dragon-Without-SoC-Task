/*
 * smbus.c
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */


#include "../sm_bus/smbus.h"

#include "main.h"
#include "cmsis_os.h"
#include "config.h"
#include "fault_manager.h"

extern SMBUS_HandleTypeDef hsmbus1;
#define DeviceAdd 0x16
static volatile uint8_t SmbusTxStatusFlag=0;
static volatile uint8_t SmbusRxStatusFlag=0;
volatile extern uint8_t SmbusErrorFlag;
uint32_t smbus_cnt;
uint8_t mac_data[8];
uint32_t notifyflag;
uint32_t ReturnStatus;
extern osEventFlagsId_t ReceiveCompleteHandle,TransmitCompleteHandle;

HAL_StatusTypeDef SmbusStatus;
//osThreadId_t CompanionReadHandle;
uint32_t debug_smbustx_counter=0,debug_smbusrx_counter=0,debug_smbuserr_counter=0;
uint32_t     flagsX;
uint32_t     flags;


void HAL_SMBUS_MasterRxCpltCallback(SMBUS_HandleTypeDef *hsmbus)
{

	BaseType_t *smbus_pxh=0;
	//vTaskNotifyGiveFromISR(CompanionReadHandle, smbus_pxh);

	flags = osThreadFlagsSet(CompanionReadHandle, 0x0002U);


	//portYIELD_FROM_ISR(smbus_pxh);


	debug_smbusrx_counter++;
	if(debug_smbusrx_counter>=0xffffffff)
	{
		debug_smbusrx_counter=0;
	}
}


void HAL_SMBUS_MasterTxCpltCallback(SMBUS_HandleTypeDef *hsmbus)
{
	BaseType_t *smbus_pxh=0;
//	vTaskNotifyGiveFromISR(CompanionReadHandle, smbus_pxh);
	 flags = osThreadFlagsSet(CompanionReadHandle, 0x0001U);

	//portYIELD_FROM_ISR(smbus_pxh);
	debug_smbustx_counter++;
	if(debug_smbustx_counter>=0xffffffff)
	{
		debug_smbustx_counter=0;
	}
}


void HAL_SMBUS_ErrorCallback(SMBUS_HandleTypeDef *hsmbus)
{
#if 0
	if((hsmbus->ErrorCode & HAL_SMBUS_ERROR_ACKF)!=0)
	{
		ackf_errcnt++;
		if(ackf_errcnt>10u)
		{
			SmbusErrorFlag=1;
			HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 1);
			//COMPRST(1)
			osDelay(1);
			HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 0);
			osDelay(1);
			ackf_errcnt=0;
		}
	}
#endif


	if(hsmbus->ErrorCode ==  HAL_SMBUS_ERROR_ARLO){
		HAL_SMBUS_DeInit(&hsmbus1);
		HAL_SMBUS_Init(&hsmbus1);
//		HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 1);
//				//COMPRST(1)
//				osDelay(1);
//				HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 0);
//		hsmbus->State = HAL_SMBUS_STATE_RESET;
//		HAL_SMBUS_Init(&hsmbus1);
//	hsmbus->ErrorCode=HAL_SMBUS_ERROR_NONE;
//	hsmbus->Instance->CR1 &= ~(SMBUS_IT_ERRI|SMBUS_IT_TCI|SMBUS_IT_STOPI|SMBUS_IT_NACKI|SMBUS_IT_RXI|SMBUS_IT_TXI);

//	HAL_SMBUS_Master_Abort_IT(&hsmbus1, DeviceAdd);

		debug_smbuserr_counter++;
	}
	if(debug_smbuserr_counter>=0xffffffff)
	{
		debug_smbuserr_counter=0x0;
	}
}


void MyMacReadStatus( uint8_t MacCmd , uint8_t *mac_data)
{
	uint8_t cmd[4]={0x44,0x02,0x00,0x00};
	cmd[2]=MacCmd;
	uint8_t mac_cmd=0x44;
	HAL_StatusTypeDef SmbusStatus;
	uint8_t rxsize;
		if(MacCmd==0x72)
		{
			rxsize=19;
		}
		else
		{
			rxsize=8;
		}

#if 0
	SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, cmd, sizeof(cmd), SMBUS_FIRST_AND_LAST_FRAME_NO_PEC);
	notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	if(notifyflag!=HAL_OK){
	}

	SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, &mac_cmd, 1, SMBUS_FIRST_FRAME  );
	notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	if(notifyflag!=HAL_OK){
	}

	SmbusStatus=HAL_SMBUS_Master_Receive_IT(&hsmbus1, DeviceAdd, mac_data, 8, SMBUS_LAST_FRAME_NO_PEC  );
	notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	if(notifyflag!=HAL_OK){
	}
#else

	SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, cmd, sizeof(cmd), SMBUS_FIRST_AND_LAST_FRAME_NO_PEC);

	notifyflag = osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
	if(notifyflag==1)
	{
		SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, &mac_cmd, 1, SMBUS_FIRST_FRAME  );
		notifyflag = osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag==1)
		{
			SmbusStatus=HAL_SMBUS_Master_Receive_IT(&hsmbus1, DeviceAdd, mac_data, rxsize, SMBUS_LAST_FRAME_NO_PEC  );
			notifyflag = osThreadFlagsWait(0x0002U, osFlagsWaitAny, SMBUS_DELAY);
			if(notifyflag==1)
			{

			}
		}
	}
#endif
}


void MySbsReadStatus(uint8_t SbsCmd, volatile uint8_t *sbs_data )
{
	HAL_StatusTypeDef SmbusStatus;

#if 0
	SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, &SbsCmd, 1, SMBUS_FIRST_FRAME  );
	notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	if(notifyflag!=HAL_OK){
	}

	SmbusStatus=HAL_SMBUS_Master_Receive_IT(&hsmbus1, DeviceAdd, sbs_data, sizeof(sbs_data), SMBUS_LAST_FRAME_NO_PEC  );
	notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	if(notifyflag!=HAL_OK){
	}

#else
	SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, &SbsCmd, 1, SMBUS_FIRST_FRAME  );


	notifyflag = osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
	if(notifyflag==1)
	{
		SmbusStatus=HAL_SMBUS_Master_Receive_IT(&hsmbus1, DeviceAdd, sbs_data, sizeof(sbs_data), SMBUS_LAST_FRAME_NO_PEC  );
		notifyflag = osThreadFlagsWait(0x0002U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag==1)
		{
		}
	}
#endif
}


void MyMacWriteStatus(uint8_t cmd )
{
	uint8_t dsg[]={0x44,0x2,0x20,0x00,0xc2};
	uint8_t fet_mac[]={0x44,0x2,0x22,0x00,0xe8};
	uint8_t chg[]={0x44,0x2,0x1f,0x00,0xf8};
	uint8_t shutdown[]={0x44,0x2,0x10,0x00}; //3b

	switch(cmd)
	{
	case 0x22:

		SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, fet_mac, 5, SMBUS_FIRST_AND_LAST_FRAME_NO_PEC  );
		notifyflag=osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag!=HAL_OK){
		}
		break;

	case 0x20:

		SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, dsg, 5, SMBUS_FIRST_AND_LAST_FRAME_NO_PEC  );

		notifyflag=osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag!=HAL_OK){
		}
		break;

	case 0x1f:
		SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, chg, 5, SMBUS_FIRST_AND_LAST_FRAME_NO_PEC  );

		notifyflag=osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag!=HAL_OK){
		}
		break;

	case 0x10:
		SmbusStatus=HAL_SMBUS_Master_Transmit_IT(&hsmbus1, DeviceAdd, shutdown, 4, SMBUS_FIRST_AND_LAST_FRAME_NO_PEC  );

		notifyflag=osThreadFlagsWait(0x0001U, osFlagsWaitAny, SMBUS_DELAY);
		if(notifyflag!=HAL_OK){
		}
		break;

	default: __NOP();
	}
}
