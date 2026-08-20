/*
 * bms_protection.h
 *
 *  Created on: May 28, 2022
 *      Author: electricals
 */

#ifndef PROTECTION_BMS_PROTECTION_H_
#define PROTECTION_BMS_PROTECTION_H_

#include "bms_protection_cfg.h"
#include "current.h"


#define UNDER_VOLTAGE_CHGR_NOT_CONCT_COUNTER      100U
#define UNDER_VOLTAGE_CHGR_CONCT_COUNTER 		  600U
#define UNDER_VOLTAGE_COUNTER                     0U
#define SC_LATCH_COUNTER                          5U
#define SC_FAULT_FLAG_COUNTER                     10U


typedef enum
{
	BMS_STATE_WAKEUP,              /* Transitioned from shutdown */
    BMS_STATE_ACTIVE,              /* BMS fully operational */
    BMS_STATE_CHARGER_CONNECTED,   /* Charger connected, no charge current */
	BMS_STATE_CHARGING_ON_PROGRESS /* Charger actually pumping current */
} bms_operatingmode_et;

typedef enum{
	bmsFALSE,
	bmsTRUE
}tenum_FlagState;
typedef enum
{
  NO_FAULT= 0x00,
  OVERCURRENT_DURING_DISCHARGE    = 0x01,
  OVERCURRENT_DURING_CHARGE     = 0x02,
  OVERVOLTAGE_CELL=0X03,
  UNDERVOLTAGE_CELL=0x04,
  UNDER_FET_TEMPERATURE,
  OVER_FET_TEMPERATURE,
  UNDER_CELL_TEMPERATURE,
  OVER_CELL_TEMPERATURE,
  SHORT_CIRCUIT,
  OVERLOAD

}fault_status_typedef;

typedef struct{
	uint8_t Overcurrent_Fault_L1:1;
	uint8_t Overcurrent_Fault_L2:1;
	uint8_t Overcurrent_Fault_L3:1;
}st_OvercurrentFaultFlag;

typedef struct{
	uint8_t Overcurrent_Alert_L1:1;
	uint8_t Overcurrent_Alert_L2:1;
	uint8_t Overcurrent_Alert_L3:1;
}st_OvercurrentAlertFlag;



typedef struct
{
	uint8_t PackOverVolt :1;
	uint8_t PackOverTemp:1;
	uint8_t PackUnderTemp:1;
	uint8_t FETOverTemp:1;
	uint8_t FETUnderTemp:1;
	uint8_t CellOverVolt :1;
	uint8_t CellUnderVolt :1;
	uint8_t PackUnderVolt :1;
	st_OvercurrentFaultFlag Overcurrent ;

}st_DischargingFaultFlags;

typedef struct
{
	uint8_t Overcurrent_chg :1;
	uint8_t PackOverVolt :1;
	uint8_t PackOverTemp :1;
	uint8_t PackUnderTemp:1;
	uint8_t FETOverTemp:1;
	uint8_t FETUnderTemp:1;
	uint8_t CellOverVolt :1;
	uint8_t CellUnderVolt :1;
	uint8_t PackUnderVolt :1;

}st_ChargingFaultFlags;

typedef struct
{
	uint8_t PackOverVolt :1;
	uint8_t PackOverTemp:1;
	uint8_t PackUnderTemp:1;
	uint8_t FETOverTemp:1;
	uint8_t FETUnderTemp:1;
	uint8_t CellOverVolt :1;
	uint8_t CellUnderVolt :1;
	uint8_t PackUnderVolt :1;
	st_OvercurrentAlertFlag Overcurrent;

}st_DischargingAlertFlags;

typedef struct
{
	uint8_t Overcurrent_chg :1;
	uint8_t PackOverVolt :1;
	uint8_t PackOverTemp :1;
	uint8_t PackUnderTemp:1;
	uint8_t FETOverTemp:1;
	uint8_t FETUnderTemp:1;
	uint8_t CellOverVolt :1;
	uint8_t CellUnderVolt :1;
	uint8_t PackUnderVolt :1;

}st_ChargingAlertFlags;


typedef struct
{
	st_DischargingFaultFlags DischargingFaultFlags;
	st_ChargingFaultFlags ChargingFaultFlags;
	st_DischargingAlertFlags DischargingAlertFlags;
	st_ChargingAlertFlags ChargingAlertFlags;
	uint8_t thermalrunaway;
    uint8_t shortcircuit_detected;
    uint8_t MotorTurnoff_Fault;
    uint8_t ChargerTurnoff_Fault;
}st_BMSFaultandAlertFlags;


fault_status_typedef check_fault_flag();

extern uint8_t recoveryfromfault;

extern volatile uint16_t over_current_fault_cnt;
extern volatile uint16_t over_current_fault_recov_cnt;

extern volatile    uint16_t overcurrent_chg_cnt;

//extern volatile	uint16_t overcurrent_chg_cnt_recov;
extern volatile uint16_t overvoltage_fault_cnt;
extern volatile uint16_t overvoltage_recov_fault_cnt;
extern volatile uint8_t overvoltage_fault;

extern volatile uint16_t undervoltage_fault_cnt;
extern volatile uint16_t undervoltage_fault;
extern volatile uint16_t undervoltage_recov_fault_cnt;

extern uint8_t volatile CellOverVoltFault[14];
extern uint8_t volatile CellOverVoltDetected;
extern uint8_t volatile CellUnderVoltFault[14];
extern uint8_t volatile CellUnderVoltDetected;

extern uint8_t DSGDetectDuringCHG;
extern float cell_volt[14];
extern volatile uint8_t OverTemperatureDetected;

extern st_BMSFaultandAlertFlags BMSFaultandAlertFlags;
extern float sumofcellvolt;
extern uint8_t BMSOpVoltage;
extern volatile float gMinCellVolt_f ;
extern volatile uint16_t gBattVoltage_u16;

void thermal_run_away();
void Check_overvoltage_fault();
void Check_undervoltage_fault();
void CheckSOCCutOFF();
void Check_overtemp_fault_Dchg();
void Check_undertemp_fault_DSG();
void CheckCellUnderVoltfault();
void CheckCellOverVoltfault();
void Check_overtemp_fault_Chg();
void Check_undertemp_fault_Chg();
void update_cell_voltage();
void Check_current_fault_DSG();
void Check_current_fault_CHG();
float MaxCellVolt();
void  rateofTemperatureChange();
void Check_Fet_overtemp_fault_Dchg();
void FaultRecoveryFunction();
void GetMaxMinCellTemp1();
void GetMaxafeTemp2();
void UV_SetOperationMode(void);
uint16_t UV_SetThreshold(bms_operatingmode_et );
void UV_ShutDownHandler(void);
void ResetLatchFault(void);
void HW_ShortCircuit_Debounce(void);

#endif /* PROTECTION_BMS_PROTECTION_H_ */
