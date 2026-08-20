/*
 * app.c
 *
 *  Created on: 28-May-2022
 *      Author: electricals
 */

#include "main.h"
#include "temp.h"
#include "config.h"
#include "can_bus.h"
#include "companion.h"
#include "state_machine.h"
#include "bms_protection.h"
#include "../i2c_bus/i2c_bus.h"
#include "../sm_bus/smbus.h"
#include "flash_manager.h"
#include "soc_est.h"
#include "SOC_EKF.h"
#include "diagnostic.h"
#include "FETcontrol.h"
#include "home_charger.h"
#include "current.h"
#include "precharge.h"
#include "masterConfig.h"
#define ONEHRDELAY_STANDBY 36000U

systemState_t systemState;
//st_Diagnostic_faultflag Diagnostic_faultflag;
uint8_t prechargeenable;
//static uint16_t TRA_cnt;
uint32_t  AutoShutdownCnt;
uint32_t hal_tim_cant;

uint8_t standby_flag=0;
uint32_t prechg_delay=0;
uint32_t prechg_delay2=0;
prechg_complete_et prechg_complete=0;
uint8_t soctest;
uint8_t KeyToggleDetected;
uint8_t stable_count;
uint8_t REGOUTStatus;
uint8_t BCM_ShutCmd;
uint8_t keyoff_flag=0;
BP_transition_info BPtransition;
extern uint8_t PBPChargerDetected;
//IWDG_HandleTypeDef hiwdg;
FDCAN_HandleTypeDef *hfdcan;
extern INA_Registers_Typdef ina;
//typedef_hmitobms hmirx;
TenumPbstate Pbstate;
uint8_t Readcnt;
uint8_t BMSselftransitionIdle;
uint8_t BMSselftransitionStandby;
extern PBPCharingStatus ChargerStatus ;
extern union union_operation_status union_operation_status;
TypdefPchgStatus PchgStatus;
enum{
	Notdetected,detected
}Detection;
enum{
	POST_INIT,
	POST_DIAG,
	POST_DIAG_COMPLETE,
	POST_COMPLETE
}POST_states;


enum{
	SHUTDOWN_INIT,
	SHUTDOWN_AFE,
	SHUTDOWN_COMPLETE
}Shutdown_states;

enum
{
	PRE_CHG_INIT,
	PRE_CHG_SC_DETECTION,
	PRE_CHG_TIME_OUT_DETECTION,
	PRE_CHG_COMPLETE,
}g_pre_chg_states_et;

enum{
	none,
	idle_st,
	standby
} bmsselfTransitionState;

static uint8_t shutcnt =0;
uint8_t POST_Timer;
uint8_t POST_TimerComplete;

#define POSTCOUNTERMAX MASTER_CONFIGURATION_POSTCOUNTERMAX

//uint8_t DockConnector_status;  ///make it zero
//uint8_t pchgSCcnt;
_Bool pchgProcessStarted;
uint8_t pchg2ProcessStarted;
float MaxCellTemp;
float MaxFETTemp;
Typdef_fbms_msg26 AltBattMsg26;
uint32_t AFE_count=0;
uint8_t key_off_flag=0;
uint32_t shutdown_Delay_count=0;
uint8_t  shutdown_flag;
/*
 * ============================================================================================================
 *   IMPORTANT NOTE : CHG FET CANNOT BE TURNED ON WITHOUT ENABLING DSG FET.
 * ============================================================================================================
 */

//Test_Fault used for testing fault condition
/*
 * Things to be done
 * make function or flags of soc or overvoltage at 58.8 and read the flag in state machine
 * make a noted description of all logic
 *else part in the idle state needs to change
 *soc is removed. soc check should not be monitors
 *
 *
 */
uint8_t Test_Fault;
uint8_t readdsg,readchg;
uint8_t LatchResetCnt;
float init_packvolt;
float VpackN_Sense_Pchg;
float VpackN_Rise;
float VpackN_Ratio;
float final_packvolt;
float battvolt;
float batvoltpchg;


uint8_t Pchg1SCCalFlag;
uint8_t Pchg1SCstartFlag;
uint8_t Pchg1SCconversionFlag;

uint8_t Pchg1SC1CalFlag;
uint8_t Pchg1SC1startFlag;
uint8_t Pchg1SC1conversionFlag;

uint8_t Pchg1TOCalFlag;
uint8_t Pchg1TOstartFlag;
uint8_t Pchg1TOconversionFlag;

uint8_t ShutdownAFEFlag;

uint16_t prechgfaulttmout;
uint16_t prechgfaultsc;
uint16_t prechgfault;
_Bool gl_regen_flag_bl=false;

void ResetSPCLatch ()
{
	//1MS PULSE
	RESETLATCH(0);
	osDelay(1);
	RESETLATCH(1);

}

uint8_t keycnt=0;
uint8_t dockcnt=0;
#define KEYDEBOUNCETIME 0
#define DOCKDEBOUNCETIME 5		//changed from 0 to 5.
#define DOCKDEBOUNCETIMEON 5

void BatteryIsolationBreakdown()
{

}
uint8_t BatteryIsolationBreakdownDetection()
{
	if((AltBattMsg26.b.bmsstate == 1)||(AltBattMsg26.b.bmsstate == 2) ||(AltBattMsg26.b.bmsstate == 3))
	{
		if(ina.ina_current.data <-1)
			return detected ;
	}
	else
	{
		return Notdetected;
	}
}
void KeyMonitor()
{
	uint8_t  vehicle_key,dock;

	vehicle_key = HAL_GPIO_ReadPin(KEY_IN_GPIO_Port, KEY_IN_Pin);// READ KEY pc8
	dock = HAL_GPIO_ReadPin(DOCK_EN_MCU_GPIO_Port, DOCK_EN_MCU_Pin);

	if (msg26.b.key_status == 0){
		if (vehicle_key == 0){
			if(keycnt>=KEYDEBOUNCETIME){
				msg26.b.key_status = 1;     //update the key status
				keycnt = 0;
				KeyToggleDetected=1;
			}
			else{
				keycnt++;
			}
		}
		else{
			keycnt=0;
		}
	}
	else
	{
		if (vehicle_key == 1){
			if(keycnt>=KEYDEBOUNCETIME){
				msg26.b.key_status = 0;     //update the key status
				keycnt = 0;
			}
			else{
				keycnt++;
			}
		}
		else{
			keycnt=0;
		}
	}


	if (DockConnector_status== 0){
		if (dock == 0){
			if(dockcnt>=DOCKDEBOUNCETIME){
				DockConnector_status = 1;     //update the key status
				dockcnt = 0;
			}
			else{
				dockcnt++;
			}
		}
		else{
			dockcnt=0;
		}
	}
	else
	{
		if (dock == 1){
			if(dockcnt>=DOCKDEBOUNCETIME){
				DockConnector_status = 0;     //update the key status
				dockcnt = 0;
			}
			else{
				dockcnt++;
			}
		}
		else{
			dockcnt=0;
		}
	}
	sysStateMachine();

}

TenumPbstate SoCBasedLEDIndication()
{
	//uint8_t soc;

	//soc = rtCell_socD;

	//soc = rtCell_socD_uint8;
	if( (Cell_USOC_uint8_SOC_EKF > 20u) && (systemState.CurrentState != state_FAULT) && ((systemState.CurrentState !=  state_CHARGING) && (systemState.CurrentState  !=  state_PBPCHARGING))){
		return idle;
	}
	else if((systemState.CurrentState  ==  state_PBPCHARGING) && (ChargerStatus.ChargerOvervoltCuttoff == 1) &&(Cell_USOC_uint8_SOC_EKF > 99U))//#change
	{
		return idle;
	}
	else if((systemState.CurrentState == state_FAULT) || ( BMSFaultandAlertFlags.thermalrunaway == 1)||(BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt==1) ){
		return fault;
	}
	else if((systemState.CurrentState == state_PBPCHARGING) &&  (ChargerStatus.ChargerOvervoltCuttoff == 0) &&(Cell_USOC_uint8_SOC_EKF <= 99U)){
		return charging;
	}
	else if((Cell_USOC_uint8_SOC_EKF <20U) && ( systemState.CurrentState != state_FAULT )){
		return lowbat;
	}
	else{
		return idle;
	}
}



/*
 * State machine. Not implemeted
 */

void FETssatusupdate(){

	//	dsg_fetstatus =  chg_fet_status();
	//	chg_fetstatus = dsg_fet_status();
}

void POST_TimerRun(void)
{
	POST_Timer++;
	if(POST_Timer==POSTCOUNTERMAX)
	{
		POST_Timer =0;
		POST_TimerComplete=1;
	}

}

void LedIndication(TenumPbstate Pbstate)
{

	switch( Pbstate)
	{
	case fault :
		// red blink
		//green off

		GREENLEDSTATIC(0);
		REDLEDTOGGLE();

		break;
	case idle :
		//fullcharge or idle
		//static green

		GREENLEDSTATIC(1);
		REDLEDSTATIC(0);

		break;


	case  charging:
		//green blinky
		//stip red

		GREENLEDTOGGLE();
		REDLEDSTATIC(0);

		break;
	case  lowbat :
		//<20% staic red

		GREENLEDSTATIC(0);
		REDLEDSTATIC(1);
		break;

	}
}



/*
 * State machine version 2
 */
void Change_State(systemStates_t NewState)
{
	osMutexAcquire(state_mutexHandle, 10);

	switch (NewState)
	{

	case state_POWERON_SELFTEST:

		systemState.PreviosState = systemState.CurrentState;
		systemState.CurrentState = state_POWERON_SELFTEST;
		break;

	case state_IDLE:
		if ((systemState.CurrentState == state_STANDBY)||(systemState.CurrentState==state_POWERON_SELFTEST)||(systemState.CurrentState==state_CHARGING)||(systemState.CurrentState==state_BPTransition)||(systemState.CurrentState==state_DISCHARGING)||(systemState.CurrentState==state_FAULT)||(systemState.CurrentState == state_FOTA)||(systemState.CurrentState == state_CALIBRATION)||(systemState.CurrentState == state_AFECALIBRATION)){
			systemState.PreviosState = systemState.CurrentState;
			//	SOC_algo_ver5_initialize();
			systemState.CurrentState = state_IDLE;
		}
		break;

	case state_DISCHARGING:
		if (systemState.CurrentState==(state_IDLE)||(systemState.CurrentState==state_FOTA)){
			systemState.PreviosState = systemState.CurrentState;
			systemState.CurrentState = state_DISCHARGING;
		}

		break;

	case state_CHARGING:
		if ((systemState.CurrentState==state_IDLE )||( systemState.CurrentState==state_STANDBY )||((systemState.CurrentState==state_FOTA))){
			systemState.PreviosState = systemState.CurrentState;
			systemState.CurrentState = state_CHARGING;
		}
		break;

	case state_BPTransition:

		if ((systemState.CurrentState==state_IDLE)||(systemState.CurrentState==state_CHARGING)||(systemState.CurrentState==state_DISCHARGING)||(systemState.CurrentState==state_CHARGING)||(systemState.CurrentState==state_STANDBY)){
			systemState.PreviosState = systemState.CurrentState;
			systemState.CurrentState = state_BPTransition;
		}

		break;

	case state_FAULT:


		if((BMSFaultandAlertFlags.thermalrunaway == 1)&&(msg26.b.SC_latch_fault==0)){


		}
		else
		{
			systemState.PreviosState = systemState.CurrentState;
			systemState.CurrentState = state_FAULT;
		}

		break;


	case state_STANDBY:

		if (((systemState.CurrentState == state_FAULT)||(systemState.CurrentState == state_POWERON_SELFTEST)||(systemState.CurrentState == state_CHARGING)||(systemState.CurrentState==state_DISCHARGING)||(systemState.CurrentState==state_BPTransition)||(systemState.CurrentState==state_IDLE)||(systemState.CurrentState==state_PBPCHARGING)|| (systemState.CurrentState==state_FOTA))) //BRAHMOS
		{
			systemState.PreviosState=systemState.CurrentState;
			systemState.CurrentState=state_STANDBY;
			AutoShutdownCnt = 0; // Clear the counter
		}
		break;

	case state_SHUTDOWN :
		if ((systemState.CurrentState==state_IDLE)||(systemState.CurrentState==state_CHARGING)||(systemState.CurrentState==state_PBPCHARGING)||(systemState.CurrentState==state_DISCHARGING)||(systemState.CurrentState==state_STANDBY)||(systemState.CurrentState == state_FAULT)){

			systemState.PreviosState=systemState.CurrentState;
			systemState.CurrentState=state_SHUTDOWN;

		}

		break;

	case state_FOTA:

		if((systemState.CurrentState==state_IDLE) || (systemState.CurrentState==state_DISCHARGING) || (systemState.CurrentState==state_STANDBY) || (systemState.CurrentState==state_FAULT))  //BRAHMOS
		{
			systemState.PreviosState=systemState.CurrentState;
			systemState.CurrentState=state_FOTA;
		}

		break;
	case state_CALIBRATION:
		if(systemState.CurrentState!=state_CALIBRATION)
		{
			systemState.PreviosState=systemState.CurrentState;
			systemState.CurrentState=state_CALIBRATION;
		}
		break;

	case state_PBPCHARGING:
		if((systemState.CurrentState==state_STANDBY) ||(systemState.CurrentState==state_IDLE)  ){
			systemState.PreviosState=	systemState.CurrentState;
			systemState.CurrentState=state_PBPCHARGING;

		}
		break;

	case state_DIAGNOSTIC:
			if((systemState.CurrentState==state_STANDBY) ||(systemState.CurrentState==state_POWERON_SELFTEST)  ){
				systemState.PreviosState=	systemState.CurrentState;
				systemState.CurrentState=state_DIAGNOSTIC;

			}
			break;

	case state_AFECALIBRATION:
		if((systemState.CurrentState==state_IDLE) ||(systemState.CurrentState==state_DISCHARGING)  ){
						systemState.PreviosState=	systemState.CurrentState;
						systemState.CurrentState=state_AFECALIBRATION;

					}
		break;

	}
	osMutexRelease(state_mutexHandle);
}


/*
 * PD2- CHG FET PC12- DSG FET
 */


PchgState CheckPchgSC()
{

	if((init_packvolt-read_pack_voltage())<2){

		return PchgFault;

	}else
	{
		return PchgOk;
	}
}
PchgState CheckPchgTimeout()
{
	if((read_VbatPPower_voltage()-read_pack_voltage())>(0.95*sumofcellvolt)){

		return PchgOk;

	}else
	{
		return PchgFault;
	}
}


uint32_t ADCvalue_pchg;
uint32_t ADCvalue_pchg2[200];
uint32_t ADCAvg;
uint32_t  tick;
uint32_t packtest;

float packvolt;

HAL_StatusTypeDef adctest;


/**
 * @brief   Measures pack voltage during precharge operation
 * @details Performs ADC conversion to read pack voltage and converts raw ADC count to voltage
 * @return  float - Pack voltage in volts
 * @note    This function is used during precharge sequence to monitor pack voltage
 */
float PRE_CHG_PACK_VOLTAGE_MEASUREMENT(void)
{
    uint32_t l_ADCValue_U32 = 0U;

    float l_VbatP_f = 0.0f;
    float l_VbatN_f = 0.0f;
    float l_PackVoltage_f = 0.0f;

    HAL_ADC_Stop_DMA(&hadc1);

    /* Read VSENSE_VBATP (Bus+) */
    HAL_ADC_DeInit(&hadc1);

    ADCPchgConfig_batp();

    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

    HAL_ADC_Start(&hadc1);

    if(HAL_ADC_PollForConversion(&hadc1, 10U) == HAL_OK)
    {
        l_ADCValue_U32 = HAL_ADC_GetValue(&hadc1);

        l_VbatP_f = ADCVOLTCONV(l_ADCValue_U32) * ADC_CONVERSION;
    }

    HAL_ADC_Stop(&hadc1);

    /* Read VSENSE_VBATN_JN (Bus-) */
    HAL_ADC_DeInit(&hadc1);

    ADCPchgConfig();

    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

    HAL_ADC_Start(&hadc1);

    if(HAL_ADC_PollForConversion(&hadc1, 10U) == HAL_OK)
    {
        l_ADCValue_U32 = HAL_ADC_GetValue(&hadc1);

        l_VbatN_f = ADCVOLTCONV(l_ADCValue_U32) * ADC_CONVERSION;
    }

    HAL_ADC_Stop(&hadc1);

    /* Bus Voltage */
    l_PackVoltage_f = l_VbatP_f - l_VbatN_f;

    return l_PackVoltage_f;
}

/******************************************************************************
 * @brief   Calculate the expected 1RC voltage during precharge.
 *
 * @return  Expected 1RC voltage in volts.
 ******************************************************************************/
float PRE_CHG_1RC_MEASUREMENT(void)
{
    float l_1RC_Voltage_f = 0.0f;
    float l_VBat_Voltage_f = 0.0f;

    l_VBat_Voltage_f = sumofcellvolt;
    l_1RC_Voltage_f = l_VBat_Voltage_f * PRECHARGE_1RC_VOLTAGE_RATIO;

    return l_1RC_Voltage_f;
}

/******************************************************************************
 * @brief   Calculate the expected 1/2RC voltage during precharge.
 *
 * @return  Expected 1/2RC voltage in volts.
 ******************************************************************************/
float PRE_CHG_HALF_RC_VOLTAGE_MEASUREMENT(void)
{
    float l_1_2RC_Voltage_f = 0.0f;
    float l_VBat_Voltage_f = 0.0f;

    l_VBat_Voltage_f = sumofcellvolt;
    l_1_2RC_Voltage_f =l_VBat_Voltage_f * PRECHARGE_HALF_RC_VOLTAGE_RATIO;

    return l_1_2RC_Voltage_f;
}


/**
 * @brief   Reconfigures ADC for precharge operation
 * @details Stops ADC, initializes ADC, and sets state machine to initial precharge state
 * @note    This function is called when precharge sequence needs to be restarted
 */
void PRE_CHG_ADC_RECONFIGURE(void)
{
	HAL_ADC_Stop(&hadc1);
	HAL_ADC_DeInit(&hadc1);
	ADC1_INIT();
	HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
	g_pre_chg_states_et = PRE_CHG_INIT;
}


uint32_t g_PreChgDelay_u32 = 0;

/**
 * @brief   Enables precharge FETs and manages precharge sequence
 * @details Manages the state machine for precharge sequence, including SC detection, timeout detection, and completion
 * @note    This function is responsible for controlling the FETs and ADC during precharge
 */
void PreChargeFETEnable1(void)
{

	float l_PackVoltage_PCHG_f = 0.0f;




	switch(g_pre_chg_states_et)
	{
	case PRE_CHG_INIT:

		if( prechargerGetErrorCode_u8()>0)
		{
			prechg_complete = PCHG_START_FLAG;
			pchgProcessStarted = FALSE;
//			g_Do_not_update_ADC_Values_b = FALSE;
			PchgStatus.PchgSC=( (prechargerGetErrorCode_u8()&0X02)>0);
			PchgStatus.PchgTimeout=( (prechargerGetErrorCode_u8()&0X01)>0) || ( (prechargerGetErrorCode_u8()&0X04)>0);
			PchgStatus.PchgEnergyError=( (prechargerGetErrorCode_u8()&0X04)>0);
			timer1ms_StopIT();
            timer1ms_DeInit();
            prechargeResetData();
			PRE_CHG_ADC_RECONFIGURE();
			PRE_CHG(0);

			Change_State(state_FAULT);
		}
		else if(prechargeGetCompletionStatus_e()==E_PRECHARGE_OK)
		{

			g_pre_chg_states_et=PRE_CHG_COMPLETE;

			timer1ms_StopIT();
            timer1ms_DeInit();
			/* Reset my precharge Data*/
			/* Disable My Timer*/
		}
		else if(prechargeGetRequestStatus_e()==E_PRECHARGE_OK)
		{
			prechg_complete = PCHG_START_FLAG;
			pchgProcessStarted =TRUE;
//			g_Do_not_update_ADC_Values_b = TRUE;
		}
		else
		{

		}
		break;

	case PRE_CHG_SC_DETECTION:


		break;

	case PRE_CHG_TIME_OUT_DETECTION:



		break;

	case PRE_CHG_COMPLETE:

		if(dsg_fetstatus == 0)
		{
			DSG_FET(1);
			CHG_FET(1);
			//g_PreChgDelay_u32++;


		}
		else
		{
			PRE_CHG(0);

			g_PreChgDelay_u32 = 0;
			prechg_complete = PCHG_COMPLETE_FLAG;
			pchgProcessStarted = FALSE;

			PRE_CHG_ADC_RECONFIGURE();

			prechargeResetData();
//			g_Do_not_update_ADC_Values_b = FALSE;
			g_pre_chg_states_et = PRE_CHG_INIT;

		}

		break;

	}

}

void sysStateMachine(void)
{
	uint8_t POST_Status=1;


	/****************************************state machine starts*******************/

	switch (systemState.CurrentState)
	{
	/*****************************power on self test starts*******************/

	case state_POWERON_SELFTEST:

		msg26.b.bmsstate=0x0;

		switch(POST_states)
		{
		case POST_INIT:

			PRE_CHG(0);
			PRE_CHG2(0);
			DSG_FET(0);
			CHG_FET(0);
			BUCKEN(1);
			RESETLATCH(0);
			osDelay(1);
			RESETLATCH(1);
			ENVOLTSENSE(1);
			ShutdownAFEFlag = 0;

			if(SCLATCHSTATUS!=0){
				Change_State(state_FAULT);
				msg26.b.SC_latch_fault =1;

			}

			//if((dsg_fetstatus==0)&&(chg_fetstatus==0)&&(SCLATCHSTATUS==0))
			{

				POST_states=POST_DIAG;
			}


			break;

		case POST_DIAG:
			if(HAL_SMBUS_IsDeviceReady(&hsmbus1, COMPANION_SLAVE_ADDR, 10, 50)!=HAL_OK ){
				POST_Status=1;
			}
#if DIAG
			VsenseDisconnection();
			NTC_open_circuit_check();
			NTC_closed_circuit_check();
			DSGFET_closed_circuit_check();
			CHGFET_closed_circuit_check();  //need to be called during precharge
#endif
			if( Diagnostic_faultflag.CHGFET_closedckt||Diagnostic_faultflag.DSGFET_closedckt||Diagnostic_faultflag.ntc_open_ckt||Diagnostic_faultflag.ntc_closed_ckt||Diagnostic_faultflag.VoltDisconnectionFault){
				//POST_Status= 0;
			}
			if(POST_Status==1)
			{
				POST_states = POST_COMPLETE;
			}
			else
			{
				Change_State(state_FAULT);
			}
			break;

		case POST_COMPLETE:

			if(DataFlashValues.shutdown_NACK==1)
			{
				if((msg26.b.key_status==1) && (key_off_flag == 1))
				{
					DataFlashValues.shutdown_NACK=0;
					SaveData();
					key_off_flag = 0;
				}
				else if(msg26.b.key_status == 0)
				{
					  key_off_flag=1;
				}
				break;
			}

			POST_TimerRun();
			if(POST_TimerComplete==1)
			{
				SOC_AlgoInterfaceInit();
				POST_states = POST_INIT;
				Change_State(state_STANDBY);
			}
			break;
		default:
			POST_states = POST_INIT;
			break;

		}

		break;

		case state_IDLE:
			msg26.b.bmsstate=1;


			if(prechg_complete==PCHG_INIT_FLAG)
			{
				prechg_complete = PCHG_START_FLAG;
			}
			else if(prechg_complete == PCHG_START_FLAG)
			{
				if(sumofcellvolt > PRE_CHG_MIN_BATT_VOLTAGE && (gStableCellVoltage_u8 == 1))
				{
					if(prechargeSetPrechargeRequest_e()==E_PRECHARGE_OK)
					{

					}

					PreChargeFETEnable1();
				}
			}
			else if(prechg_complete == PCHG_COMPLETE_FLAG)
			{
				if (BPtransition.BP_transition.start__stop_transition_FB_PB){

					Change_State(state_BPTransition);
				}
				else{

					if(((bcm_rx.connected_charger == 1)&&(msg26.b.key_status==0))||(bcm_rx.vehicle_state == 7U)){

						Change_State(state_CHARGING);
					}
					if((bcm_rx.connected_charger == 0)&&(msg26.b.key_status==1)){

						Change_State(state_DISCHARGING);
					}

					if(ChargerStatus.ChargerPlugged){
						Change_State(state_PBPCHARGING);
					}
				}


			}
			BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.ChargerTurnoff_Fault = 0;

			if ((BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1 == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2 == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3 == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp == 1)
					||(BMSFaultandAlertFlags.MotorTurnoff_Fault == 1)
					||(BMSFaultandAlertFlags.shortcircuit_detected ==1)){

				Change_State(state_FAULT);
			}


			if(BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt == 1||BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt == 1){

				CHG_FET(0);
			}
			else
			{
				if(prechg_delay>=(PRECHG1_DELAY+1)&&(PchgStatus.PchgTimeout!=1))
				{
					CHG_FET(1);
				}
			}


			/*check undervoltage or soc or shutdown cmd to enter into shutdown state*/

			break;

		case state_CHARGING:
			msg26.b.bmsstate = 0x2;

			//			DSG_FET(1);
			//			CHG_FET(1);

			if ((BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg == 1)
					||(BMSFaultandAlertFlags.ChargerTurnoff_Fault == 1)
					||(BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp == 1)
					||(BMSFaultandAlertFlags.shortcircuit_detected ==1)){

				Change_State(state_FAULT);
			}

			//recovery of dicharge faults in charge state
//			if(bcm_rx.charging_on_progress == 1)
//			{
//			BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt=0;  // clear cell under volt during charging
//			BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt=0;
//			}


			if(BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt==1 || (BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt == 1)){

				CHG_FET(0); // recovered in idle state.
			}
			else{
				CHG_FET(1);
			}

			if(DockConnector_status == 0){

				Change_State(state_STANDBY);
			}


			if(((bcm_rx.connected_charger == 0)||(msg26.b.key_status==1))&&((bcm_rx.vehicle_state != 7U)) ){

				prechg_complete=PCHG_COMPLETE_FLAG;
				Change_State(state_IDLE);
			}

			if(BPtransition.BP_transition.start__stop_transition_FB_PB||BPtransition.BP_transition.start__stop_transition_FB_PB){

				Change_State(state_BPTransition);
			}

			/*check undervoltage or shutdown cmd to enter into shutdown state*/

			break;

		case state_DISCHARGING:

			msg26.b.bmsstate = 0x3;

			if(BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt == 1||BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt == 1){

				CHG_FET(0);
			}
			else{

				CHG_FET(1);
			}

			if(DockConnector_status == 0){
				Change_State(state_STANDBY);
			}

			if((BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1 == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2 == 1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3 == 1)

					||(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp==1)
					||(BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp == 1)
					||(BMSFaultandAlertFlags.MotorTurnoff_Fault == 1)
					||(BMSFaultandAlertFlags.shortcircuit_detected ==1)){


				Change_State(state_FAULT);
			}

			BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt=0;  //clear charging based faults
			BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt=0;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt=0;  //clear charging based faults
			BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt=0;

			if((msg26.b.key_status==0)||(bcm_rx.connected_charger == 1)){

				prechg_complete=PCHG_COMPLETE_FLAG;
				Change_State(state_IDLE);
			}

			if(BPtransition.BP_transition.start__stop_transition_FB_PB || BPtransition.BP_transition.start__stop_transition_FB_PB){

				Change_State(state_BPTransition);
			}

			/*check undervoltage or soc or shutdown cmd to enter into shutdown state*/

//			if((BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt==1)||(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt)\
//					||(BCM_ShutCmd==0x1)){
//
//				Change_State(state_SHUTDOWN);
//			}

			/*check undervoltage or soc or shutdown cmd to enter into shutdown state*/

			break;
#if BATSW
		case state_BPTransition:
			msg26.b.bmsstate =0x4;

#if (MASTER_CONFIGURATION_TRANSITION_STEP == 1)


			if(BPtransition.BP_transition.CHG_FB){


				CHG_FET(1);


			}
			else{

				CHG_FET (0);

			}

			if(BPtransition.BP_transition.DSG_FB){

				if(dsg_fetstatus == 0){

					PRE_CHG2(1);
					osDelay(4);
					DSG_FET(1);
					osDelay(4);
					PRE_CHG2(0);

				}
			}
			else
			{
				DSG_FET(0);
				prechg_delay2=0;

			}
#else



			if(BPtransition.BP_transition.CHG_PB){

				CHG_FET(1);
				//	chg_fetstatus =1;

			}
			else{

				CHG_FET (0);
				//chg_fetstatus =  0;
			}

			if(BPtransition.BP_transition.DSG_PB){

				if(dsg_fetstatus == 0){            // necessary to check dsg fet status before pchg enable

					PRE_CHG2(1);				 // Turn-On Precharge FET
					pchg2ProcessStarted = 1;
					//	prechg_delay2++;
					osDelay(4);
					DSG_FET(1);
					osDelay(4);			 // Precharge FET Overlap Time = 50ms
					PRE_CHG2(0);
					pchg2ProcessStarted = 0;
					//	dsg_fetstatus =1;
					//prechg_delay2=0;


				}

			}
			else
			{
				DSG_FET(0);
				prechg_delay2=0;
				//	dsg_fetstatus =0;

			}

#endif

			dsg_fetstatus = ((GATE_FET_DSG_GPIO_Port->ODR>>10) & 0x0001) ;
			chg_fetstatus = ((GATE_FET_CHG_GPIO_Port->ODR>>9) & 0x0001);

			if((dsg_fetstatus)&&(chg_fetstatus)&&(BPtransition.BP_transition.start__stop_transition_FB_PB==0)){
				prechg_complete=PCHG_COMPLETE_FLAG;
				BMSselftransitionStandby =0;
				pchg2ProcessStarted = 0;
				Change_State(state_IDLE);
			}
			else if((dsg_fetstatus==0)&&(chg_fetstatus==0)&&(BPtransition.BP_transition.start__stop_transition_FB_PB==0)){

				BMSselftransitionStandby = 0;
				pchg2ProcessStarted = 0;
				Change_State(state_STANDBY);
			}

			else if(BPtransition.BP_transition.start__stop_transition_FB_PB==0){
				Change_State(state_STANDBY);
				BMSselftransitionStandby= 1;
				pchg2ProcessStarted = 0;
			}


			break;


#endif

		case state_FAULT:

			msg26.b.bmsstate =0x5;
			PRE_CHG(0);
			PRE_CHG2(0);
			CHG_FET(0);
			DSG_FET(0);




			if((BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1== 0)
					&&(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2==0)
					&&(BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3==0)
					//&&(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp==0)
					&&(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp==0)
					//&&(BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt==0)
					//&&(BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt==0)
					&&(BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp==0)
					&&(BMSFaultandAlertFlags.DischargingFaultFlags.FETUnderTemp==0)
					//&&(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt==0)
					//&&(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt==0)
					&&(BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg==0)
					//&&(BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp==0)
					&&(BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp==0)
					//&&(BMSFaultandAlertFlags.ChargingFaultFlags.FETOverTemp==0)
					&&(BMSFaultandAlertFlags.shortcircuit_detected ==0)
					&&(BMSFaultandAlertFlags.MotorTurnoff_Fault == 0)
					&&(BMSFaultandAlertFlags.ChargerTurnoff_Fault == 0)
					&&(PchgStatus.PchgSC == 0)
					&&(PchgStatus.PchgTimeout ==0 ) && (PchgStatus.PchgEnergyError == 0)){
				Change_State(state_STANDBY);

			}

			if((BMSFaultandAlertFlags.thermalrunaway == 1)&&(msg26.b.SC_latch_fault==0)){
							Change_State(state_STANDBY);
						}

#if 0

			if(MaxCellTemp>60 )  // if any fault occurred other than OTP
			{
				if(MaxCellTemp > THERMALALARM_TMP) {

					BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp = 1;

					if(TRA_cnt>10){

						BMSFaultandAlertFlags.thermalrunaway = 1;
						Change_State(state_STANDBY);
						TRA_cnt=11;
					}
					else
					{
						TRA_cnt++;
					}


				}
				else{
					TRA_cnt =0;
				}
			}
#endif
			/*check undervoltage or soc or shutdown cmd to enter into shutdown state*/

//			if((( BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt == 1 ) && (sumofcellvolt<35U))\
//					||( BCM_ShutCmd == 0x1) ){
//
//				Change_State(state_SHUTDOWN);
//			}
			/*check undervoltage or soc or shutdown
			 *  cmd to enter into shutdown state*/
			if((PchgStatus.PchgTimeout ==1)||(msg26.b.SC_latch_fault==1))
			 {
				shutdown_Delay_count++;
				   if(shutdown_Delay_count>=600)
					{
				      shutdown_Delay_count=0;
				 	  shutdown_flag=1;
					  Change_State(state_SHUTDOWN);
					}
			else
               {
		        shutdown_flag=0;
			   }
		   }
			break;

		case state_STANDBY :


			msg26.b.bmsstate =0x6;
			prechg_complete = PCHG_INIT_FLAG;


			PRE_CHG(0);
			PRE_CHG2(0);
			CHG_FET(0);
			DSG_FET(0);



			if(BPtransition.BP_transition.start__stop_transition_FB_PB){
				Readcnt=0;
				Change_State(state_BPTransition);
			}

			/*fault checking in stand by mode starts*/

			if ((BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp == 1)||(BMSFaultandAlertFlags.shortcircuit_detected ==1))
			{
				Change_State(state_FAULT);
				Readcnt=0;
			}

#if (MASTER_CONFIGURATION_STANDBY_TO_IDEAL_TRANSITION == 1)

			if(DockConnector_status == 1)
			{
					if(Readcnt>5)
					{

						if(((read_pack_voltage()>(LOADDETECTVOLT))&&(AltBattMsg26.b.bmsstate == state_STANDBY||AltBattMsg26.b.bmsstate == 0)))
						{
							if(BCommLostCnt2>5U)
							{
							standby_flag=0;
							prechg_delay=0;

							Readcnt=0;
							gl_regen_flag_bl=false;
							Change_State(state_IDLE);
							}
							else
							{
								gl_regen_flag_bl=true;
							}
						}
					}
					else{
						++Readcnt;
					}
			}
#else
			if(DockConnector_status == 1)
			{
				 if((BCMCanLostFlag == 0) || ((BCMCanLostFlag == 1) && (KeyToggleDetected == 1)))
				 {

					if(Readcnt>15)
					{
						KeyToggleDetected=0;


						if(((read_pack_voltage()>(LOADDETECTVOLT))&&(AltBattMsg26.b.bmsstate == state_STANDBY||AltBattMsg26.b.bmsstate == 0)&&(AltBattMsg26.b.Regen_flag!=1)) /*&& (AltBattMsg26.b.bmsstate!=state_FAULT)*/)
						{
							if(stable_count > 5)
							{
								prechg_delay=0;
								Readcnt=0;
								stable_count=0;
								Change_State(state_IDLE);
							}
							else
							{
								stable_count ++;
							}
						}
						else
						{
							stable_count=0;
						}
					}
					else
					{
						++Readcnt;
					}
				}
			}
#endif
			//			#endif
			/*portable battery pack charger detected when removed out of the vehicle*/



//			if(((BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt==1)&&(sumofcellvolt<35U)&&(bcm_rx.connected_charger !=1))\
//					||(BCM_ShutCmd==0x1)){
//
//				standby_flag=0;
//				Change_State(state_SHUTDOWN);
//
//			}
			/*check undervoltage or soc or shutdown cmd to enter into shutdown state*/

			break;

		case state_SHUTDOWN :

			msg26.b.bmsstate =0x7;
			dsg_fetstatus=dsg_fet_status();
			chg_fetstatus = chg_fet_status();



			switch(Shutdown_states)
			{



			case SHUTDOWN_INIT:
				SaveData();
				Shutdown_states = SHUTDOWN_AFE;
				break;
			case SHUTDOWN_AFE:
				PRE_CHG(0);
				PRE_CHG2(0);
				CHG_FET(0);
				DSG_FET(0);
				MyMacWriteStatus(0x10);
				ShutdownAFEFlag = 1;
				if(union_operation_status.struct_operation_status.Shutdown_via_cmd){

					Shutdown_states = SHUTDOWN_COMPLETE;
				}

				break;
			case SHUTDOWN_COMPLETE:
				AFE_count++;
				if(SmbusErrorFlag)
				{
					++shutcnt;
					//pull down Buck en pin.
					if(shutcnt>=10){
						BUCKEN(0);    //#newhw
						shutcnt =0;
					}
				}
			
				else if(AFE_count>=50)
				{
					AFE_count=0;
					Shutdown_states = SHUTDOWN_INIT;
					BCM_ShutCmd=0;
					DataFlashValues.shutdown_NACK=1;
					SaveData();
					HAL_NVIC_SystemReset();
				}
				break;
			}
			break;



			case state_FOTA:
				msg26.b.bmsstate =0x8;
				break;
			case state_CALIBRATION:

				msg26.b.bmsstate =0x9;
				break;

			case state_PBPCHARGING :

				msg26.b.bmsstate =0x2;

				DSG_FET(1);
				CHG_FET(1);

				if ((BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg == 1)
						||(BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp ==1)
						||(BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp == 1)
						||(BMSFaultandAlertFlags.shortcircuit_detected ==1)){

					stop_charging();
					Change_State(state_FAULT);
				}

				//recovery of dicharge faults in charge state

				if(BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt==1||(BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt == 1)){

					stop_charging();
					CHG_FET(0);
				}
				else{
					CHG_FET(1);
				}

				if((DockConnector_status == 0) ||  (ChargerStatus.ChargerPlugged == 0) || (ChargerStatus.ChargerConnectionFault == 1)){

					stop_charging();
				}
				else{
					charger_application();
				}

				break;


				case state_DIAGNOSTIC:


				break ;
			case state_AFECALIBRATION:
				msg26.b.bmsstate = state_AFECALIBRATION;



						break;
	}
}












