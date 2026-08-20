/*
 * mcu.c
 *
 *  Created on: Mar 3, 2022
 *      Author: electricals
 */

/*
 * direction of usage
*/

#include "../i2c_bus/i2c_bus.h"

#include "current.h"
#include "cmsis_os.h"
#include "stdbool.h"
#include "fault_manager.h"
#include "config.h"
#include "main.h"


#define INA237_ADDR 0x80
static volatile bool CurrentSensorI2cTxFlag;
static volatile bool CurrentSensorI2cTx1Flag;
static volatile bool CurrentSensorI2cRxFlag;
static volatile bool WordWrite;
uint32_t debug_i2ctx_counter=0, debug_i2crx_counter=0;
//uint32_t     flags;
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	BaseType_t *i2c_current_pxh=0;
	vTaskNotifyGiveFromISR(CompanionReadHandle, i2c_current_pxh);
	//flags = osThreadFlagsSet(CompanionReadHandle, 0x0004U);

	portYIELD_FROM_ISR(i2c_current_pxh);
	debug_i2ctx_counter++;
	if(debug_i2ctx_counter>=0xffffffff)
	{
		debug_i2ctx_counter=0;
	}
}


void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	BaseType_t *i2c_current_pxh=0;
	vTaskNotifyGiveFromISR(CompanionReadHandle, i2c_current_pxh);
	portYIELD_FROM_ISR(i2c_current_pxh);
	//flags = osThreadFlagsSet(CompanionReadHandle, 0x0008U);

	debug_i2crx_counter++;
	if(debug_i2crx_counter>=0xffffffff)
	{
		debug_i2crx_counter=0;
	}
}


void ina_i2c_write8(uint8_t data, uint8_t size)
{
	uint32_t i2c_tmp_notifyflag;

	if(HAL_I2C_Master_Transmit_IT(&hi2c3, INA237_ADDR, &data, size)!=HAL_OK)
	{
	}
	i2c_tmp_notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
//	i2c_tmp_notifyflag = osThreadFlagsWait(0x0004U, osFlagsWaitAny, SMBUS_DELAY);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++
//ina write cmd is used to set config values of sensor
//+++++++++++++++++++++++++++++++++++++++++++++++
void ina_i2c_write(uint8_t *data, uint8_t size)
{
	uint32_t i2c_tmp_notifyflag;

	if(HAL_I2C_Master_Transmit_IT(&hi2c3, INA237_ADDR,data, size) != HAL_OK)
	{
	}
	i2c_tmp_notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	//i2c_tmp_notifyflag = osThreadFlagsWait(0x0004U, osFlagsWaitAny, SMBUS_DELAY);

}

//+++++++++++++++++++++++++++++++++++++++++++++++++
//ina read cmd is used to reat currrent voltage power
//+++++++++++++++++++++++++++++++++++++++++++++++

void ina_i2c_read(uint8_t *buffer, uint8_t size)
{
	uint32_t i2c_tmp_notifyflag;

	if(HAL_I2C_Master_Receive_IT(&hi2c3, INA237_ADDR,buffer , size)!=HAL_OK)
	{
	}
	i2c_tmp_notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(SMBUS_DELAY));
	//i2c_tmp_notifyflag = osThreadFlagsWait(0x0008U, osFlagsWaitAny, SMBUS_DELAY);
}
