/*
 * smbus.h
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */

#ifndef COMM_SMBUS_H_
#define COMM_SMBUS_H_

#include "main.h"
#include "sm_bus_cfg.h"


extern  uint8_t mac_data[8];
extern  uint8_t sbs_data[3];
 void MyMacReadStatus( uint8_t MacCmd, uint8_t *mac_data );
 void MySbsReadStatus( uint8_t SbsCmd, volatile uint8_t *sbs_data );
 void Measure_Cell_Fet_Temp(void );
 void MyMacWriteStatus(uint8_t cmd );
 extern  volatile uint8_t SmbusErrorFlag;


#endif /* COMM_SMBUS_H_ */
