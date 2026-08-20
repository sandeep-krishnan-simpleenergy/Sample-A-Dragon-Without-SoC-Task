/*
 * app.h
 *
 *  Created on: 28-May-2022
 *      Author: electricals
 */

#ifndef STATE_MACHINE_STATE_MACHINE_H_
#define STATE_MACHINE_STATE_MACHINE_H_

#include "main.h"
#include "cmsis_os.h"
#include "bms_protection.h"
#if 1

# define FETSOFFJNVOLT sumofcellvolt*0.8
#define FETSOFFPACKVOLT  sumofcellvolt*0.8
#define FETSONJNVOLT 0.3f
#define FETSONPACKVOLT 0.3f
#define DSG_FET(state) HAL_GPIO_WritePin(GATE_FET_DSG_GPIO_Port, GATE_FET_DSG_Pin, state);
#define CHG_FET(state) HAL_GPIO_WritePin(GATE_FET_CHG_GPIO_Port, GATE_FET_CHG_Pin, state);

#else

#define DSG_FET(state) DischargeFETONOFF(state)
#define CHG_FET(state) ChargeFETONOFF(state)

#endif

#define PRE_CHG(state) HAL_GPIO_WritePin( GATE_FET_PCHG_WAKE_GPIO_Port,GATE_FET_PCHG_WAKE_Pin, state);
#define PRE_CHG2(state) HAL_GPIO_WritePin(GATE_FET_PCHG_BSW_GPIO_Port, GATE_FET_PCHG_BSW_Pin, state);

#define REGOUTSTATUS 0 //HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2);

#define 		  GREENLEDSTATIC(state) 		HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin,state);
#define 		  REDLEDSTATIC(state)           HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, state);
#define 		  GREENLEDTOGGLE() 		HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
#define 		  REDLEDTOGGLE()             HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
#define        TESTLED(state)    HAL_GPIO_WritePin(LED_TEST_GPIO_Port, LED_TEST_Pin,state);
#define        BUCKEN(state)   HAL_GPIO_WritePin(BUCK_EN_MCU_GPIO_Port, BUCK_EN_MCU_Pin,state)
#define        COMPRST(state)  HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, state);
#define        DOCKENSTATUS  HAL_GPIO_ReadPin(DOCK_EN_MCU_GPIO_Port, DOCK_EN_MCU_Pin)
#define        ENVOLTSENSE(state)  HAL_GPIO_WritePin(EN_VOLT_SENSE_GPIO_Port, EN_VOLT_SENSE_Pin, state);
#define        RESETLATCH(state)    HAL_GPIO_WritePin(RESET_LATCH_SCP_GPIO_Port, RESET_LATCH_SCP_Pin, state);
#define        SCLATCHSTATUS      HAL_GPIO_ReadPin(SCP_LATCH_GPIO_Port, SCP_LATCH_Pin)

typedef enum{
	state_POWERON_SELFTEST,
	state_IDLE,
	state_CHARGING,
	state_DISCHARGING,
	state_BPTransition,
	state_FAULT,
	state_STANDBY,
	state_SHUTDOWN,
	state_FOTA,
	state_CALIBRATION,
	state_PBPCHARGING,
	state_DIAGNOSTIC,
	state_AFECALIBRATION
}systemStates_t;



typedef enum{
	idle,
	fault,
  charging,
	lowbat
}TenumPbstate;
typedef struct {
	systemStates_t CurrentState;
	systemStates_t PreviosState;
}systemState_t;
typedef enum
{PchgOk,PchgFault}
PchgState;

typedef struct
{
	_Bool PchgSC ;
	_Bool PchgTimeout;
	_Bool PchgEnergyError;
}TypdefPchgStatus;


typedef enum
{
	PCHG_INIT_FLAG,
	PCHG_START_FLAG,
	PCHG_COMPLETE_FLAG,
}prechg_complete_et;

extern prechg_complete_et prechg_complete;
extern TypdefPchgStatus PchgStatus;
extern _Bool pchgProcessStarted;
extern uint8_t pchg2ProcessStarted;
extern uint8_t pchgSCcnt;
extern systemState_t systemState;
extern uint8_t LatchResetCnt;
extern osMutexId_t state_mutexHandle;
extern osMutexId_t can_mutexHandle;
extern st_BMSFaultandAlertFlags BMSFaultandAlertFlags;
extern uint32_t hal_tim_cant;
extern uint32_t  Counter1MS;
extern uint8_t standby_flag;
extern uint8_t AFE_cal_mode_flag;

extern float init_packvolt;
extern float VpackN_Sense_Pchg;
extern float VpackN_Rise;
extern float VpackN_Ratio;
extern float final_packvolt;
extern float MaxCellTemp;

extern uint8_t Pchg1SCCalFlag;
extern uint8_t Pchg1SCstartFlag;
extern uint8_t Pchg1SCconversionFlag;

extern uint8_t Pchg1SC1CalFlag;
extern uint8_t Pchg1SC1startFlag;
extern uint8_t Pchg1SC1conversionFlag;

extern uint8_t Pchg1TOCalFlag;
extern uint8_t Pchg1TOstartFlag;
extern uint8_t Pchg1TOconversionFlag;

extern uint16_t prechgfaulttmout;
extern uint16_t prechgfaultsc;
extern uint16_t prechgfault;

extern uint8_t BMSselftransitionIdle;
extern uint8_t BMSselftransitionStandby;

extern uint8_t ShutdownAFEFlag;
extern uint8_t prechg_complete;
extern _Bool gl_regen_flag_bl;

extern uint8_t  shutdown_flag;

void KeyMonitor();
void ShutdownCmd();
void sysStateMachine(void);
void Change_State(systemStates_t NewState);
float PRE_CHG_PACK_VOLTAGE_MEASUREMENT(void);
float PRE_CHG_1RC_MEASUREMENT(void);
float PRE_CHG_1_2RC_MEASUREMENT(void);
void PRE_CHG_ADC_RECONFIGURE(void);
TenumPbstate  SoCBasedLEDIndication();
void LedIndication(TenumPbstate state );
#endif /* STATE_MACHINE_STATE_MACHINE_H_ */
