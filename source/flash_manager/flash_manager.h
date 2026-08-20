/*
 * flash_manager.h
 *
 *  Created on: Jul 26, 2022
 *      Author: Subhash Bansal
 */

#ifndef FLASH_MANAGER_FLASH_MANAGER_H_
#define FLASH_MANAGER_FLASH_MANAGER_H_

#include "flash_driver.h"

typedef enum{
	stateFlash_IDLE,
	stateFlash_READ,
	stateFlash_WRITE,
	stateFlash_FAULT,
	stateFlash_REINIT
}flashState_t;

extern flashState_t flashState;

void sysFlashManager();

#define DATAFLASH_ADDRESS   0x8079000  //CHANGED512
#define DATACRC_ADDRESS     0x80790B4 //0x803F800   /***THIS ADDRESS IS NOT BEING USED***/

typedef struct{
	float offset;
	int32_t Calibfactor1;
	int32_t Calibfactor2;
	int32_t Calibfactor3;
	int32_t Calibfactor4;
	int32_t Calibfactor5;
	int32_t Calibfactor6;
	int32_t Calibfactor7;
	int32_t Calibfactor8;
}Calibration_t;

typedef struct{
	Calibration_t Calib_Charge;
	Calibration_t Calib_Discharge;
	Calibration_t Calib_Temperature;
}Calibrationfactor_t;

typedef struct{
	uint8_t SerialNumber[16];
	uint64_t Charging_Wh;
	uint64_t Discharging_Wh;
	uint32_t CycleCount;
	uint8_t shutdown_NACK;
	Calibrationfactor_t Calibfactors;
	uint32_t data_CRC;
}DataFlashValues_t;

extern DataFlashValues_t DataFlashValues;


uint32_t calc_sw_crc(uint32_t A_Adress, uint32_t Check_Size,uint32_t CRC_Adress);

void SaveData(void);
extern uint8_t GetSavedData(void);

#endif /* FLASH_MANAGER_FLASH_MANAGER_H_ */

