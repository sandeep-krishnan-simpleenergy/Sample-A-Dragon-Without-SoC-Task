/*
 * comm_manager.c
 *
 *  Created on: Jul 27, 2022
 *      Author: Subhash Bansal
 */


#include "comm_manager.h"

#include "main.h"
#include "smbus.h"
#include "companion.h"
#include "can_bus.h"
#include "bms_protection.h"
#include "config.h"
#include "state_machine.h"
#include "home_charger.h"
#include "FETcontrol.h"
#include "temp.h"
#include "diagnostic.h"
#include "SOC_EKF.h"
#include "stdlib.h"
#include "api_can_tx.h"


//uint8_t BMSOpVoltage;
uint32_t gUV_Consistancy_Counter_u8=0;
uint8_t ChgDemandMSGFlag;
#define SMBUSTRIAL 10
uint8_t OTP_Disable_Flag=0;
#define SMBUSTIMEOUT 50
uint32_t ackf_errcnt = 0,ackf_errcnt1 = 0;
uint8_t smbus_ready = 0;
commState_t commState;
extern uint8_t Fota_flag;
//uint8_t DockConnector_status;
extern uint8_t PBPChargerDetected;
//uint8_t dsg_fetstatus,chg_fetstatus;
float jnvolt,fuse,ppower,pcontrol,pack;
uint8_t statuslatch;
//uint8_t LatchResetCnt;
//uint8_t BCM_ShutCmd;
static uint8_t overtempcnt=0;
volatile uint8_t AltBattCanRxFlag;
extern PBPCharingStatus ChargerStatus ;
uint8_t AltBattcommFail;

volatile uint8_t gSC_LatchCounter_u8 =0;
uint16_t gSC_FlagCounter_u16 =0;
/******/
uint32_t smbusfaultcnt;

extern float MaxCellTemp1;//change forvariation in adc
extern float MinCellTemp2;//check for varaiation in adc
extern float afemaxTemp1;//check for variation in adc

//extern osThreadId_t CompanionReadHandle;
extern osThreadId_t UDSTaskHHandle;
extern uint8_t shutdown_flag;
uint16_t pack_volt;
uint8_t ADC_Stuck_Counter;
_Bool gl_adc_dma_reinitialized_bl;

void CompanionReadTask(void *argument)
{

	uint32_t tick;
	osDelay(50);
	INA237_init(&ina);
	/* Infinite loop */
	for(;;)
	{

		tick = osKernelGetTickCount();

		TESTLED(1)
if(systemState.CurrentState!=state_AFECALIBRATION){
		smBusCommFunction();
}
		i2cBusCommFunction();

#if DIAG
		dsg_fet_status();
	    chg_fet_status();
#endif

		dsg_fetstatus = ((GATE_FET_DSG_GPIO_Port->ODR>>10) & 0x0001) ;
		chg_fetstatus = ((GATE_FET_CHG_GPIO_Port->ODR>>9) & 0x0001);
		KeyMonitor();
		if(systemState.CurrentState!=state_POWERON_SELFTEST)
		{

			GetMaxMinCellTemp1();
			GetMaxafeTemp2();

			if(  (MaxCellTemp1-MinCellTemp2<=0.5f)  && (abs(MaxCellTemp1-afemaxTemp1)>=5.0f))
			{
				HAL_DMA_DeInit(&hdma_adc1);
				HAL_ADC_DeInit(&hadc1);
				DMA_INIT();
				ADC1_INIT();
				HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
				gl_adc_dma_reinitialized_bl= !gl_adc_dma_reinitialized_bl;
			}


			thermal_run_away();
		}



		statuslatch=SCLATCHSTATUS;


		if((DockConnector_status == 0)&&(systemState.CurrentState != state_POWERON_SELFTEST)&&(systemState.CurrentState != state_FAULT)){

			if(systemState.CurrentState ==  state_PBPCHARGING)
			{
				stop_charging();
			}
			pchgProcessStarted=false;
			Change_State(state_STANDBY);

		}

		HW_ShortCircuit_Debounce();
		if(systemState.CurrentState !=  state_POWERON_SELFTEST)
		  		{
		  			UV_ShutDownHandler();
		  		}
		xTaskNotify(watchdogHandle,0x1,eSetBits);

		TESTLED(0)
		osDelayUntil(100+tick);

	}
}


void CanComm(void *argument)
{
	/* USER CODE BEGIN CanComm */
	/* Infinite loop */
	uint8_t can_cnt = 1;
	uint8_t chg_demand_flag=0;
	uint32_t tick;
   float volatile load_voltage = 0.0f;

	for(;;)
	{

		tick = osKernelGetTickCount();

		if( smbus_ready == 1 )
		{
			osMutexAcquire(can_mutexHandle, 10);

			can_update_buffer();
			chg_demand_flag=ChgDemandMSGFlag;

			osMutexRelease(can_mutexHandle);

			can_tx_message();

			if(can_cnt%2==0)
			{
			    load_voltage = readLoadVoltage();
				PackVotgmv 	= (uint32_t)(load_voltage * 1000.0f);
				if (PackVotgmv > 65535) PackVotgmv = 65535;

				if((ChargerStatus.ChargerHandshakeResponseReceived == 1) && (systemState.CurrentState == state_PBPCHARGING))
				{

					BMS_Charger_Demand_Message();
				}

			}
		}
		if(can_cnt>=10)
		{
			can_cnt=1;
		}
		else{
			can_cnt++;
		}


		BCommLostCnt++;
		BCommLostCnt1++;
		BCommLostCnt2++;


		if(BCommLostCnt> CANLOST_DELAY  ){
			memset(AltBattMsg26.bms_safety_status,0,sizeof(AltBattMsg26));
		BCommLostCnt =0;
		}


		if(BCommLostCnt1> CANLOST_DELAY  ){
		memset(BPtransition.transition,0,sizeof(BPtransition));
		BCommLostCnt1 =0;
		}

		if(BCommLostCnt2> 10){
			memset(&bcm_rx,0,sizeof(bcm_rx));
			BCommLostCnt2 =0;
			BCMCanLostFlag = 1U;
			}


		xTaskNotify(watchdogHandle,0x2,eSetBits);

		osDelayUntil(CAN_PERIODICITY+tick);
	}
	//we need mutex for shutdown

	/* USER CODE END CanComm */
}


void smBusCommFunction(void)
{
	if(HAL_SMBUS_IsDeviceReady(&hsmbus1, COMPANION_SLAVE_ADDR, SMBUSTRIAL, SMBUSTIMEOUT)==HAL_OK)
	{

		GetMacValues();
		if (ShutdownAFEFlag != 1)
		{
			GetSbsValues();
		}
		osMutexAcquire(can_mutexHandle, 10);
		union_mac_data();
		update_cell_voltage();
		osMutexRelease(can_mutexHandle);


				FaultRecoveryFunction();
				Check_overvoltage_fault();
				Check_undervoltage_fault();
				CheckCellUnderVoltfault();
				CheckCellOverVoltfault();


#if DIAG
		if(systemState.CurrentState == state_IDLE || systemState.CurrentState == state_DISCHARGING || systemState.CurrentState ==state_CHARGING || systemState.CurrentState ==state_PBPCHARGING){
				DSGFET_open_circuit_check();
		}
		else if(systemState.CurrentState == state_FAULT || systemState.CurrentState  == state_STANDBY){

				DSGFET_closed_circuit_check();
		}

#endif

		ackf_errcnt = 0;
		smbus_ready = 1;
		SmbusErrorFlag = 0;
	}
	else
	{
		ackf_errcnt ++;

		if( ackf_errcnt >= 5 )
		{
			SmbusErrorFlag = 1;

//			HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 1);
//			osDelay(1);
//			HAL_GPIO_WritePin(COMP_RST_GPIO_Port, COMP_RST_Pin, 0);
//			osDelay(1);

			HAL_SMBUS_DeInit(&hsmbus1);
			HAL_SMBUS_Init(&hsmbus1);

			ackf_errcnt=0;
		}
	}
}


void checkLoadOffFault()
{
	if(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp)
	{
		if(overtempcnt < 45)
		{
			overtempcnt = overtempcnt + 1;
		}
		else if((overtempcnt >= 45) && (overtempcnt < 50))
		{
			if((ina.ina_current.data<-2.0) || (ina.ina_current.data>1.0))
			{
				OTP_Disable_Flag = 1;
				overtempcnt = 50;
			}
			else
			{
				OTP_Disable_Flag = 0;
				overtempcnt = overtempcnt + 1;
			}
		}
		else if(overtempcnt >= 50)
		{
			if(OTP_Disable_Flag == 1)
			{
				BMSFaultandAlertFlags.MotorTurnoff_Fault = 1;
			}
			else
			{
			}
			overtempcnt = 0;
		}
	}
	else
	{
		BMSFaultandAlertFlags.MotorTurnoff_Fault = 0;
		OTP_Disable_Flag = 0;
		overtempcnt = 0;
	}
}


void checkChargerOffFault()
{
	if(BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp)
	{
		if(overtempcnt < 45)
		{
			overtempcnt = overtempcnt + 1;
		}
		else if((overtempcnt >= 45) && (overtempcnt < 50))
		{
			if((ina.ina_current.data<-2.0f) || (ina.ina_current.data>1.0f))
			{
				OTP_Disable_Flag = 1;
				overtempcnt = 50;
			}
			else
			{
				OTP_Disable_Flag = 0;
				overtempcnt = overtempcnt + 1;

			}
		}
		else if(overtempcnt >= 50)
		{
			if(OTP_Disable_Flag == 1)
			{
				BMSFaultandAlertFlags.ChargerTurnoff_Fault = 1;
			}
			else
			{
			}
			overtempcnt = 0;
		}
	}
	else
	{
		BMSFaultandAlertFlags.ChargerTurnoff_Fault = 0;
		OTP_Disable_Flag = 0;
		overtempcnt = 0;
	}
}


void i2cBusCommFunction(void)
{
	MeasureAllAdcValues();
	pack=read_pack_voltage();
	jnvolt=	read_junction_voltage();
	fuse=read_VbatNFuse_voltage();
	ppower=read_VbatPPower_voltage();
	pcontrol=read_VbatPControl_voltage();

#if CURRENT_SENSOR
	INA237_Current(&ina);
	//INA237_Voltage(&ina);
#endif

	if(systemState.CurrentState == state_DISCHARGING || systemState.CurrentState == state_IDLE || systemState.CurrentState == state_STANDBY){

		Check_overtemp_fault_Dchg();
		checkLoadOffFault();
		Check_undertemp_fault_DSG();
		Check_current_fault_DSG();
		Check_Fet_overtemp_fault_Dchg();
	}
	else if(systemState.CurrentState == state_CHARGING ||systemState.CurrentState == state_PBPCHARGING ){

		Check_overtemp_fault_Chg();
		checkChargerOffFault();
		Check_undertemp_fault_Chg();
		Check_current_fault_CHG();

	}
}

void SoC_CalculationTask(void *argument)
{
    uint32_t tick = 0;

    // Initialize the timer with this task's handle

    tick = osKernelGetTickCount();
    for (;;)
    {

        // Wait for 250ms timer event
        if (systemState.CurrentState != state_POWERON_SELFTEST)
            {
                rt_OneStep();        // SoC algorithm processing
                ChgCycleCount();     // Cycle counting
            }

			tick += 250U;          /*250 ms period*/
   			 osDelayUntil(tick);
    }
}

/****************************************UDS SIMPLE Starts************************************************/
/* USER CODE END Header_UDS */
void UDSTask(void *argument)
{uint32_t tick;
/* USER CODE BEGIN UDS */

/* Infinite loop */
for(;;)
{

	tick = osKernelGetTickCount();

	//if(Fota_flag==1)
	{
		TP_MainFun();
		UDS_MainFun();
		TP_SendMsgMainFun();

		if((gs_stUdsInfo.CurSessionMode==PROGRAM_SESSION)&&(systemState.CurrentState!=state_FOTA))
		{
			osThreadSetPriority(CompanionReadHandle,osPriorityLow);
			osThreadSetPriority(UDSTaskHHandle,osPriorityLow1);
			Change_State(state_FOTA);
		}
	 if((gs_stUdsInfo.CurSessionMode==CALIBRATION_SESSION)&&(systemState.CurrentState!=state_CALIBRATION))
		{
			Change_State(state_CALIBRATION);
		}
		else if(((gs_stUdsInfo.CurSessionMode!=PROGRAM_SESSION)&&(systemState.CurrentState==state_FOTA)))
		{
			osThreadSetPriority(CompanionReadHandle,osPriorityLow1);
			osThreadSetPriority(UDSTaskHHandle,osPriorityLow);
			Change_State(systemState.PreviosState);
		}
		else if((gs_stUdsInfo.CurSessionMode!=CALIBRATION_SESSION)&&(systemState.CurrentState==state_CALIBRATION))
		{
			Change_State(systemState.PreviosState);
		}
		else
		{
			//No action
		}

		xTaskNotify(watchdogHandle,0x4,eSetBits);

		osDelayUntil(5+tick);//BRAHMOS
	}



	/*
		osDelay(10);*/

}

/* USER CODE END UDS */
}
/****************************************UDS SIMPLE Ends**************************************************/
