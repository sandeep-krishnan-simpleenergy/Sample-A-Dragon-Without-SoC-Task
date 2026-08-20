/*
 * comm_manager.h
 *
 *  Created on: Jul 27, 2022
 *      Author: Subhash Bansal
 */

#ifndef COMM_MANAGER_COMM_MANAGER_H_
#define COMM_MANAGER_COMM_MANAGER_H_

#define CAN_PERIODICITY 100
#define UNDER_VOLTAGE_MAX_COUNTER 50
#define UNDER_VOLTAGE_CHG_MAX_COUNTER 600
#include "main.h"
#include <stdbool.h>

typedef enum{
	stateComm_SMBUS,
	stateComm_I2C,
	stateComm_CAN,
	stateComm_CHARGER
}commState_t;
extern float jnvolt,fuse,ppower,pcontrol,pack;
extern uint8_t smbus_ready ;
extern _Bool gl_adc_dma_reinitialized_bl;
extern uint8_t statuslatch;
extern volatile uint8_t gSC_LatchCounter_u8;
extern uint16_t gSC_FlagCounter_u16;

void smBusCommFunction(void);
void i2cBusCommFunction(void);
/************************************* UDS Simple Starts***************************************************/
void UDSTask(void *argument);
/************************************* UDS Simple Ends*****************************************************/
#endif /* COMM_MANAGER_COMM_MANAGER_H_ */
