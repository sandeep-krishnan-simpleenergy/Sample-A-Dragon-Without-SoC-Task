/*
 * bms_protection.c
 *
 *  Created on: May 28, 2022
 *      Author: electricals
 */

#include "bms_protection.h"
#include "main.h"
#include "can_bus.h"
#include "companion.h"
#include "cmsis_os.h"
#include "temp.h"
#include "current.h"
#include "config.h"
#include "state_machine.h"
#include "soc_est.h"
#include "SOC_EKF.h"
#include "diagnostic.h"
#include "comm_manager.h"
#include "masterConfig.h"
//rtos includes
#include "queue.h"
#define HOMOLOGATIONCODE 1
st_BMSFaultandAlertFlags BMSFaultandAlertFlags;
tenum_FlagState FlagState;

volatile uint16_t over_current_fault_cnt;



volatile uint8_t overcurrent_chg_fault;
volatile uint16_t overcurrent_chg_cnt_recov;
volatile float gMinCellVolt_f = 0.0f;

uint8_t CurrentDirectionDsgCnt=0;
uint16_t CurrentDirectionDsgRecovCnt=0;
uint16_t CurrentDirectionChgCnt=0;
uint16_t CurrentDirectionChgRecovCnt=0;

uint16_t gUV_ShutdownCounter_u16 = 0U;
bms_operatingmode_et gbms_operatingmode_e=0U;
bms_operatingmode_et gPreviousOperationmode_e=0U;
bms_operatingmode_et gCurrentOperationmode_e=0U;



float sumofcellvolt;
volatile uint16_t gBattVoltage_u16=0;
float testvolt;
uint8_t recoveryfromfault;
float cell_volt[14];
int16_t motor_speed;
float dummytest;
uint8_t BMSOpVoltage;
uint8_t FetsShortCircuitStatus, OpenCircuitStatus;
extern float MaxCellTemp;
float MaxCellTemp1;//change forvariation in adc
float MinCellTemp2;//check for varaiation in adc
float afemaxTemp1;//check for variation in adc
float MinCellTemp;
 extern float MaxFETTemp;
float InstCurrent,PackUV_F,PackUV_A;



float testfettemp;
float testmaxtemp,testmintemp;

//cell voltage scaling factor
#define CELL_VOLTAGE_SCALE_FACTOR_F  (10000.0f)




/*
 * ========================================================================================
 * monitor overvoltage fault
 * =========================================================================================
 */
float testtemp;

float MaxCellVolt()
{
	uint8_t i;
	float maxvolt;

	maxvolt = cell_volt[0];
	for (i=1;i<14;i++){

		if (cell_volt[i]>maxvolt){

			maxvolt=cell_volt[i];
		}
	}
	return maxvolt;
}


float MinCellVolt()
{
	uint8_t i;
	float minvolt;

	minvolt = cell_volt[0];
	for(i=1;i<14;i++){

		if(cell_volt[i]<minvolt){

			minvolt=cell_volt[i];
		}
	}
	gMinCellVolt_f = minvolt;
	return minvolt;
}


void update_cell_voltage()
{
	float cell_avg_volt[14]={0.0};
	float cell_buffer[10]={0.0};
	float cell_avg;
	float sum_volt;
	uint8_t cell=0U;

	cell_volt[0]  = (float)(((float)gFilteredCellVoltage_u16a[1])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[1]  = (float)(((float)gFilteredCellVoltage_u16a[2])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[2]  = (float)(((float)gFilteredCellVoltage_u16a[3])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[3]  = (float)(((float)gFilteredCellVoltage_u16a[4])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[4]  = (float)(((float)gFilteredCellVoltage_u16a[5])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[5]  = (float)(((float)gFilteredCellVoltage_u16a[6])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[6]  = (float)(((float)gFilteredCellVoltage_u16a[7])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[7]  = (float)(((float)gFilteredCellVoltage_u16a[8])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[8]  = (float)(((float)gFilteredCellVoltage_u16a[9])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[9]  = (float)(((float)gFilteredCellVoltage_u16a[10])  / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[10] = (float)(((float)gFilteredCellVoltage_u16a[11]) / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[11] = (float)(((float)gFilteredCellVoltage_u16a[12]) / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[12] = (float)(((float)gFilteredCellVoltage_u16a[13]) / (float)CELL_VOLTAGE_SCALE_FACTOR_F);
	cell_volt[13] = (float)(((float)gFilteredCellVoltage_u16a[14]) / (float)CELL_VOLTAGE_SCALE_FACTOR_F);

	//cell_volt[0]=(float)((Cell_Voltage1[1]<<8)|(Cell_Voltage2[0]))/1000;
//		cell_volt[1]=(float)((Cell_Voltage2[1]<<8)|(Cell_Voltage2[0]))/1000;
//		cell_volt[2]=(float)((Cell_Voltage3[1]<<8)|(Cell_Voltage3[0]))/1000;
//		cell_volt[3]=(float)((Cell_Voltage4[1]<<8)|(Cell_Voltage4[0]))/1000;
//		cell_volt[4]=(float)((Cell_Voltage5[1]<<8)|(Cell_Voltage5[0]))/1000;
//		cell_volt[5]=(float)((Cell_Voltage6[1]<<8)|(Cell_Voltage6[0]))/1000;
//		cell_volt[6]=(float)((Cell_Voltage7[1]<<8)|(Cell_Voltage7[0]))/1000;
//		cell_volt[7]=(float)((Cell_Voltage8[1]<<8)|(Cell_Voltage8[0]))/1000;
//		cell_volt[8]=(float)((Cell_Voltage9[1]<<8)|(Cell_Voltage9[0]))/1000;
//		cell_volt[9]=(float)((Cell_Voltage10[1]<<8)|(Cell_Voltage10[0]))/1000;
//		cell_volt[10]=(float)((Cell_Voltage11[1]<<8)|(Cell_Voltage11[0]))/1000;
//		cell_volt[11]=(float)((Cell_Voltage12[1]<<8)|(Cell_Voltage12[0]))/1000;
//		cell_volt[12]=(float)((Cell_Voltage13[1]<<8)|(Cell_Voltage13[0]))/1000;
//		cell_volt[13]=(float)((Cell_Voltage14[1]<<8)|(Cell_Voltage14[0]))/1000;

//	cell_avg_volt[cell]=0;
	for(int cell=0;cell<MAX_NUMBER_CELL;cell++ )
	{
		for(int i=0;i<10;i++)
		{
			cell_buffer[i]=cell_volt[cell];
			cell_avg_volt[cell]=(cell_avg_volt[cell] + cell_buffer[i]);
		}
		 cell_avg_volt[cell] = (float)(cell_avg_volt[cell]/10.0f);
		sum_volt = sum_volt + (cell_avg_volt[cell] * 1000);
	}
	sumofcellvolt = (float)(sum_volt/1000);
	gBattVoltage_u16 = sum_volt;
	sum_volt=0.0f;cell_avg=0.0f;

	//rtCell_voltage=MinCellVolt();
//	rtCell_voltage = (real32_T)MinCellVolt();
	msgSOC.b.Battery_Voltage=gBattVoltage_u16;
}
//float test_temp;

void GetMaxCellTemp()
{
	float tmp,tmp2;
	uint8_t i;

	tmp=Tc[2];
	tmp2=Tc[2];
	for(i=2;i<9;i++)
	{
		if(Tc[i]>tmp){
			tmp=Tc[i];
		}
		else if(Tc[i]<tmp2){
			tmp2=Tc[i];
		}
		else{
			// no task
		}
	}


	if(gNTCshort_u8 == 0)
			MaxCellTemp = tmp;
		else
			MaxCellTemp = 207;    // when there is an NTC short max batt is displayed as 207

		if(gNTCopen_u8 == 0)
			MinCellTemp = tmp2;
		else
			MinCellTemp = -47;   // when there is an NTC open min batt is disaplyed as -47


//	MaxCellTemp=testmaxtemp; //#change
//	MinCellTemp=testmintemp; //#change

}

/* get max and min for 5 temperatues8*/
void GetMaxMinCellTemp1()
{
	float cellmaxtmp,cellmintmp2;
	uint8_t i;

	cellmaxtmp=Tc[2];
	cellmintmp2=Tc[2];
	for(i=2;i<7;i++)
	{
		if(Tc[i]>cellmaxtmp)
		{
			cellmaxtmp=Tc[i];
		}
		else if(Tc[i]<cellmintmp2)
		{
			cellmintmp2=Tc[i];
		}

	}

	MaxCellTemp1=cellmaxtmp;
	MinCellTemp2=cellmintmp2;
}


void GetMaxafeTemp2()
{
	float afemaxtmp;
	uint8_t i;

	afemaxtmp=Tc[7];
	//cellmintmp2=Tc[2];
	for(i=7;i<9;i++)
	{
		if(Tc[i]>afemaxtmp)
		{
			afemaxtmp=Tc[i];
		}


	afemaxTemp1=afemaxtmp;

	}
}

float fettesttmp;
void GetMaxFETTemp()
{
	float tmp,tmp2;
	//discharge_fet_temperature = 60;
	tmp=discharge_fet_temperature;
	tmp2=charge_fet_temperature;

	if(tmp<tmp2){
		MaxFETTemp=tmp2;
	}
	else{
		MaxFETTemp=tmp;

	}
//	MaxFETTemp = testfettemp; //#change
}

void Check_overvoltage_fault()
{
	static uint8_t overvoltage_fault_cnt=0;
	static uint8_t overvoltage_alert_cnt=0;
	static uint8_t overvoltage_recov_fault_cnt=0;
	static uint16_t OV_err_cnt;
	float volt=sumofcellvolt;
	uint8_t faultBuffDet[5];
	uint8_t faultBuffRecv[]={1U};
	faultBuffDet[0]=0;
	faultBuffDet[1]=0;  // error code initialise
	faultBuffDet[2]=1; // detected

if(systemState.CurrentState!=state_STANDBY)
{
	if (  (volt)>=(PACKOVERVOLT_DCHG_ALERT)  )
	{
		++overvoltage_alert_cnt;
		if(overvoltage_alert_cnt>= ALERT_COUNT){ //changed from 20u to 10u
                	overvoltage_alert_cnt  =10U;       
			if(systemState.CurrentState == state_CHARGING){
				BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt =true;
			}
			else{
				BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt=true ;
			}


			if(((volt)>=(PACKOVERVOLT_DCHG)) && (BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt ==false||(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt==false))){

				overvoltage_fault_cnt  ++;

				if(overvoltage_fault_cnt > FAULT_COUNT){

					if(systemState.CurrentState == state_CHARGING){
						BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt =true;
					}
					else{
						BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt =true;
					}

					OV_err_cnt++;
					faultBuffDet[3]=(uint8_t )OV_err_cnt;
					faultBuffDet[4]=(uint8_t )(OV_err_cnt>>8); // sending 16bit value into two 8bit values
					if (xQueueSend(errWriteHandlerQueue, &faultBuffDet[0], 100) != pdPASS){

					}

				}
				else{
					//nothing
				}
			}
			else{
				overvoltage_fault_cnt=0U;
			}
		}
		else{
			// no task
		}
	}


	else{
		overvoltage_alert_cnt=0U;
	}

}
else{

	//do nothing
}

#if HOMOLOGATIONCODE
	/*pack over voltage recovery */

	if (((BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt ==true) ||
			(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt ==true) ||
			(BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt ==true) ||
			(BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt ==true)) && (volt < PACKOVERVOLT_DCHG_RECOVERY))
	   {
		   overvoltage_recov_fault_cnt++;

		   if (overvoltage_recov_fault_cnt >= RECOVERY_COUNT)
		   {
			   overvoltage_recov_fault_cnt =0U;

			   BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt =false;
			   BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt = false;
			   BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt =false;
			   BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt =false;
			   if (xQueueSend(errWriteHandlerQueue, &faultBuffRecv[0], 100) != pdPASS)
			   {
				   // Handle queue send failure if needed
			   }
		   }
	   }
	   else
	   {
		   overvoltage_recov_fault_cnt = 0U;
	   }

#endif
}


void Check_undervoltage_fault(){

	static uint8_t undervoltage_fault_cnt=0;
	static uint8_t undervoltage_alert_cnt=0;
	static uint16_t PUV_err_cnt=0;   // global
	float volt=sumofcellvolt;
	uint8_t faultBuffDet[5];
	uint8_t faultBuffRecv[]={1U};
	faultBuffDet[0]=2;
	faultBuffDet[1]=0;
	faultBuffDet[2]=1;

	if  (volt< PACKUNDERVOLT_DCHG_ALERT ) {

		++undervoltage_alert_cnt;
		if(undervoltage_alert_cnt>=ALERT_COUNT ){ //changed from 5u to 10u
			BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderVolt = bmsTRUE;
			if((volt<(PACKUNDERVOLT_DCHG))&&(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt==0)){

				undervoltage_fault_cnt++;
				if(undervoltage_fault_cnt >= FAULT_COUNT){

					BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt=1;
					PUV_err_cnt++;
					faultBuffDet[3]=(uint8_t )PUV_err_cnt;
					faultBuffDet[4]=(uint8_t )(PUV_err_cnt>>8); // sending 16bit value into two 8bit values
					if (xQueueSend(errWriteHandlerQueue, &faultBuffDet[0], 100) != pdPASS){

					}
				}
				else{
					// no task
				}
			}
			else
			{
				undervoltage_fault_cnt=bmsFALSE;
			}
		}
	}
	else{
		undervoltage_alert_cnt=0;

	}
	//Flag to be cleared in charge cycle
}


void CheckSOCCutOFF()
{

	if(SOC_Info_Un.SOC_Struct.SOC<=5)
	{
		//BMSFaultFlag.DischargingFaultFlags.LowSOC = 1;
	}
	/* Recovery in next charge cycle */
}

void CheckCellUnderVoltfault()
{
	uint8_t faultBuffDet[5];
	static uint16_t CUV_err_cnt;
	faultBuffDet[0]=8;
	faultBuffDet[1]=0;  // error code initialise
	faultBuffDet[2]=1; // detected
	static uint16_t CellUnderVoltFaultCnt=0;
	static uint16_t CellUnderVoltAlertCnt=0;
	static uint16_t CellUnderVoltRecCnt=0;
	InstCurrent = ina.ina_current.data;

	PackUV_F =CELLUNDEROLT_DCHG;
	PackUV_A =CELLUNDEROLT_DCHG_ALERT;

	if(MinCellVolt()<PackUV_A ){

		++CellUnderVoltAlertCnt;
		if(CellUnderVoltAlertCnt>=ALERT_COUNT){  //changed from 20u to 10u


			BMSFaultandAlertFlags.DischargingAlertFlags.CellUnderVolt= 1;

			if(MinCellVolt()<PackUV_F ){

				++CellUnderVoltFaultCnt;
				if(CellUnderVoltFaultCnt >= FAULT_COUNT){

					CellUnderVoltFaultCnt=0;
					BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt=1;

					CUV_err_cnt++;
					faultBuffDet[3]=(uint8_t )CUV_err_cnt;
					faultBuffDet[4]=(uint8_t )(CUV_err_cnt>>8); // sending 16bit value into two 8bit values
					if (xQueueSend(errWriteHandlerQueue, &faultBuffDet[0], 100) != pdPASS){
					}
				}
				else{
					//no task
				}
			}
			else{
				CellUnderVoltFaultCnt=0;
			}
		}
	}
	else{
		CellUnderVoltAlertCnt=0;
	}

	if((BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt ==1)&&(MinCellVolt()>CELLUNDERVOLT_RECOV))
	{
		if(CellUnderVoltRecCnt>RECOVERY_COUNT)
		{
			BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt =0;
			BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt =0;
			BMSFaultandAlertFlags.DischargingAlertFlags.CellUnderVolt =0;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderVolt =0;
			CellUnderVoltRecCnt =0;
		}
		else{
		++CellUnderVoltRecCnt;
		}
	}
	/* Flag to be cleared in charge cycle */
}


void CheckCellOverVoltfault()
{
	//regen TBD
		static uint8_t CellOverVoltFaultCnt=0U;
		static uint8_t CellOverVoltAlertCnt=0U;
		static uint8_t cellvoltage_recov_fault_cnt=0U;
		if(systemState.CurrentState != state_STANDBY)
		{
				if(MaxCellVolt()>CELLOVERVOLT_DCHG_ALERT)
				{
					++CellOverVoltAlertCnt;

					if(CellOverVoltAlertCnt>=ALERT_COUNT)// changed from 20u to 10u
					{
						CellOverVoltAlertCnt=10U;
						if(systemState.CurrentState == state_CHARGING)
						{
							BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt=true;
						}

						else
						{
							BMSFaultandAlertFlags.DischargingAlertFlags.CellOverVolt =true;
						}

						 if((MaxCellVolt() > CELLOVERVOLT_DCHG) &&((BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt==false) || (BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt==false)))
						 {
							++CellOverVoltFaultCnt;
							if(CellOverVoltFaultCnt >= FAULT_COUNT)
							{
								if(systemState.CurrentState == state_CHARGING)
								{
									BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt = true;
							    }
								else
								{
									BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt = true;
								}
						   }
						 	else
							{
								// no task
							}
						}
						else
						{
							CellOverVoltFaultCnt=0U;
						}

				}
			}
			else

			{

				CellOverVoltAlertCnt=0U;
			}
}
				else{
					//do nothing
				}

			/*cell over voltage recovery */
		if (((BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt == true) ||
		         (BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt == true) ||
		         (BMSFaultandAlertFlags.DischargingAlertFlags.CellOverVolt == true) ||
		         (BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt == true)) &&(MaxCellVolt() < CELLOVERVOLT_DCHG_RECOVERY))
		    {
		        cellvoltage_recov_fault_cnt++;

		        if (cellvoltage_recov_fault_cnt >= RECOVERY_COUNT)
		        {
		            cellvoltage_recov_fault_cnt = 0U;

		            BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt =false;
		            BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt =false;
		            BMSFaultandAlertFlags.DischargingAlertFlags.CellOverVolt =false;
		            BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt =false;
		        }
		    }
		    else
		    {
		        cellvoltage_recov_fault_cnt = 0U;
		    }
		}

		/*else if(systemState.CurrentState == state_DISCHARGING || systemState.CurrentState == state_IDLE )
		{

					if(MaxCellVolt()>CELLOVERVOLT_DCHG && BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt== 0){

						++CellOverVoltFaultCnt;
						if(CellOverVoltFaultCnt >= OVER_VOLT_DISCHG_CHK_CYCLE){

							CellOverVoltFaultCnt=0;
							BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt = 1;
						}
					}
					else
					{
						CellOverVoltFaultCnt=0;
					}*/

			/*cell over voltage recovery */

			/*if((BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt== bmsTRUE) && (MaxCellVolt() < CELLOVERVOLT_DCHG_RECOVERY)){

				cellvoltage_recov_fault_cnt ++;

				if(cellvoltage_recov_fault_cnt >= OVER_VOLT_DISCHG_CHK_CYCLE){
					cellvoltage_recov_fault_cnt = bmsFALSE;

					BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt = bmsFALSE;
				}
			}
			else
			{
				cellvoltage_recov_fault_cnt = 0;
			}
		}
}*/

/*
 * ========================================================================================
 * monitor over temperature  fault
 * =========================================================================================
 */

void Check_overtemp_fault_Dchg()
{

	static uint8_t  cell_ovtemp_dsg_alert_cnt=0;
	static uint8_t  cell_temp_fault_cnt=0;
	static uint8_t cell_temp_recov_cnt=0;


	osMutexAcquire(can_mutexHandle, 10);
	GetMaxCellTemp();
	osMutexRelease(can_mutexHandle);

	/* cell over temperature during discharging */
	//MaxCellTemp=	testvolt;
	if (MaxCellTemp>CELLOVERTEMP_DSG_ALERT ){

		++cell_ovtemp_dsg_alert_cnt;
		if(cell_ovtemp_dsg_alert_cnt>ALERT_COUNT){ //changed from 20u to 10u
			BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp = 1;

			if ((MaxCellTemp>CELLOVERTEMP_DSG) && (BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp == 0)){

				++cell_temp_fault_cnt;
				if (cell_temp_fault_cnt>OVER_TEMP_CHK_CYCLE){ //changed from 20u to 50u

					BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp = 1;

				}
				else{

				}
			}
			else{
				cell_temp_fault_cnt=0;
			}
		}
	}
	else{

		cell_ovtemp_dsg_alert_cnt=0;
	}
#if HOMOLOGATIONCODE
	/* cell over temperature recovery during discharging */

	if((MaxCellTemp<CELLOVERTEMP_DSG_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp == 1)){
		if(cell_temp_recov_cnt > OVER_TEMP_REC_CHK_CYCLE){
			BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp = 0;
			cell_temp_recov_cnt=0;
		}
		else
		{
			++cell_temp_recov_cnt;
		}
	}
	else{
		cell_temp_recov_cnt=0;
	}

#endif
}



void Check_Fet_overtemp_fault_Dchg()
{

	static uint8_t  cell_ovtemp_dsg_alert_cnt=0;
	static uint8_t  cell_temp_fault_cnt=0;
	static uint8_t  cell_temp_recov_cnt=0;


	osMutexAcquire(can_mutexHandle, 10);
	GetMaxFETTemp();
	osMutexRelease(can_mutexHandle);

	/* cell over temperature during discharging */

	if (MaxFETTemp>FETOVERTEMP_ALERT ){

		++cell_ovtemp_dsg_alert_cnt;
		if(cell_ovtemp_dsg_alert_cnt>OVER_TEMP_CHK_CYCLE){
			BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp = 1;

			if ((MaxFETTemp>FETOVERTEMP) && (BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp == 0)){

				++cell_temp_fault_cnt;
				if (cell_temp_fault_cnt>OVER_TEMP_CHK_CYCLE){

					BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp = 1;
				}
				else{

				}
			}
			else{
				cell_temp_fault_cnt=0;
			}
		}
	}
	else{

		cell_ovtemp_dsg_alert_cnt=0;
	}
#if HOMOLOGATIONCODE
	/* cell over temperature recovery during discharging */

	if((MaxFETTemp<FETOVERTEMP_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp == 1)){
		++cell_temp_recov_cnt;
		if(cell_temp_recov_cnt > OVER_TEMP_CHK_CYCLE){
			BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp = 0;
		}
	}
	else{
		cell_temp_recov_cnt=0;
	}

#endif
}


void Check_undertemp_fault_DSG()
{

	static uint8_t  cell_untemp_dsg_alert_cnt=0;
	static uint8_t  cell_untemp_dsg_fault_cnt=0;
	static uint8_t  cell_untemp_dsg_recov_cnt=0;
	osMutexAcquire(can_mutexHandle, 10);

	GetMaxCellTemp();
	osMutexRelease(can_mutexHandle);
	/* cell under temperature during discharging */

	if (MinCellTemp<CELLUNDERTEMP_DSG_ALERT){
		++cell_untemp_dsg_alert_cnt;
		if(cell_untemp_dsg_alert_cnt>ALERT_COUNT){
			BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp = 1;

			if ((MinCellTemp<CELLUNDERTEMP_DSG) && (BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp == 0)){

				++cell_untemp_dsg_fault_cnt;
				if (cell_untemp_dsg_fault_cnt>FAULT_COUNT){

					cell_untemp_dsg_fault_cnt=0;
					BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp = 1;

				}
				else{

				}
			}
			else{
				cell_untemp_dsg_fault_cnt=0;
			}
		}
	}
	else{
		cell_untemp_dsg_alert_cnt=0;

	}
#if HOMOLOGATIONCODE
	/* cell under temperature recovery during discharging */

	if((MinCellTemp>CELLUNDERTEMP_DSG_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp == 1)){
		++cell_untemp_dsg_recov_cnt;
		if(cell_untemp_dsg_recov_cnt > RECOVERY_COUNT){
			BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp = 0;
		}
	}
	else{
		cell_untemp_dsg_recov_cnt=0;
	}

#endif
}

void Check_overtemp_fault_Chg()
{

	static uint8_t  cell_ovtemp_fault_CHG_cnt=0;
	static uint8_t cell_ovtemp_recov_CHG_cnt=0;
	static uint8_t  cell_ovtemp_alert_CHG_cnt=0;
	osMutexAcquire(can_mutexHandle, 10);

	GetMaxCellTemp();
	osMutexRelease(can_mutexHandle);

	/*cell over temperature during charging*/

	if (MaxCellTemp>CELLOVERTEMP_CHG_ALERT){

		++cell_ovtemp_alert_CHG_cnt;
		if(cell_ovtemp_alert_CHG_cnt>ALERT_COUNT){



			BMSFaultandAlertFlags.ChargingAlertFlags.PackOverTemp = 1;

			if ((MaxCellTemp>CELLOVERTEMP_CHG) && (BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp == 0)){

				++cell_ovtemp_fault_CHG_cnt;
				if (cell_ovtemp_fault_CHG_cnt>OVER_TEMP_CHK_CYCLE){

					BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp = 1;

				}
				else{

				}
			}
			else{
				cell_ovtemp_fault_CHG_cnt=0;
			}
		}
	}
	else{

		cell_ovtemp_alert_CHG_cnt=0;
	}
#if HOMOLOGATIONCODE
	/* cell over temperature recovery during charging */


#endif


}





// 	/*fet over temperature during discharging*/

// 	/*fet over temperature during charing */
// }
void Check_undertemp_fault_Chg()
{

	static uint8_t  cell_untemp_fault_CHG_cnt=0;
	static uint8_t cell_untemp_recov_CHG_cnt=0;
	static uint8_t  cell_untemp_alert_CHG_cnt=0;

	osMutexAcquire(can_mutexHandle, 10);
	GetMaxCellTemp();
	osMutexRelease(can_mutexHandle);

	/*cell under temperature during charging*/
	if (MinCellTemp<CELLUNDERTEMP_CHG_ALERT){

		++cell_untemp_alert_CHG_cnt;
		if(cell_untemp_alert_CHG_cnt>ALERT_COUNT){


			BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp = 1;

			if ((MinCellTemp<CELLUNDERTEMP_CHG) && (BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp == 0)){

				++cell_untemp_fault_CHG_cnt;
				if (cell_untemp_fault_CHG_cnt>FAULT_COUNT){

					BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp = 1;

				}
				else{

				}
			}
			else{
				cell_untemp_fault_CHG_cnt=0;
			}
		}
	}
	else{
		cell_untemp_alert_CHG_cnt=0;

	}
#if HOMOLOGATIONCODE
	/* cell under temperature recovery during charging */

	if((MinCellTemp>CELLUNDERTEMP_CHG_RECOV) && ( BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp == 1|| BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp == 1)){
		++cell_untemp_recov_CHG_cnt;
		if(cell_untemp_recov_CHG_cnt > RECOVERY_COUNT){
			BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp = 0;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp = 0;
		}
	}
	else{
		cell_untemp_recov_CHG_cnt=0;
	}

#endif
}

/*
 * ============================================================================================
 * monitor current based fault
 * ============================================================================================
 */

uint32_t current_cnt;

void Check_current_fault_DSG(){

	static uint16_t over_current_faultl3_dsg_cnt=0;
	static uint16_t over_current_faultl2_dsg_cnt=0;
	static uint16_t over_current_faultl1_dsg_cnt=0;
	static uint16_t over_current_alertl3_dsg_cnt=0;
	static uint16_t over_current_alertl2_dsg_cnt=0;
	static uint16_t over_current_alertl1_dsg_cnt=0;
	static uint16_t over_current_fault_recov_cnt1;
	static uint16_t over_current_fault_recov_cnt2;
	static uint16_t over_current_fault_recov_cnt3;
	float temp_current = 0;

	osMutexAcquire(can_mutexHandle, 10);
	temp_current = ina.ina_current.data;
	osMutexRelease(can_mutexHandle);

	if ((temp_current <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L3_ALERT)){

		++over_current_alertl3_dsg_cnt;
		if(over_current_alertl3_dsg_cnt>=ALERT_COUNT){

			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L3=1;
			/*         overcurrent 250A @ 30 sec              */

			if(((temp_current) <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L3) && (BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3 == 0)){

				++over_current_faultl3_dsg_cnt;
				if(over_current_faultl3_dsg_cnt>=OVERCURRENT_DURATION_L3)
				{
					BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3=0x1;
					over_current_faultl3_dsg_cnt=0;
				}
			}
			else
			{
				over_current_faultl3_dsg_cnt=0;
			}
		}
	}
	else{

		over_current_alertl3_dsg_cnt=0;
		over_current_faultl3_dsg_cnt=0;
	}

	 if (temp_current <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L2_ALERT){

		++over_current_alertl2_dsg_cnt;
		if(over_current_alertl2_dsg_cnt>ALERT_COUNT){
			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L2=1;
			if(((temp_current) <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L2) && (BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2 == 0)){

				++over_current_faultl2_dsg_cnt;
				if(over_current_faultl2_dsg_cnt>=OVERCURRENT_DURATION_L2){
					BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2=0x1;
					over_current_faultl2_dsg_cnt=0;

				}
				else{
					// no task
				}
			}
			else{
				over_current_faultl2_dsg_cnt=0;
			}
		}
	}
		else{

			over_current_alertl3_dsg_cnt=0;
			over_current_faultl2_dsg_cnt=0;
		}

	 if(temp_current <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L1_ALERT){
		++over_current_alertl1_dsg_cnt;
		if(over_current_alertl1_dsg_cnt>ALERT_COUNT){

			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L1=1;
			if(((temp_current) <= MASTER_CONFIGURATION_OVERCURRENT_DSG_L1) && (BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1== 0)){
				++over_current_faultl1_dsg_cnt;
				if(over_current_faultl1_dsg_cnt>=OVERCURRENT_DURATION_L1){
					BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1=0x1;
					over_current_faultl1_dsg_cnt=0;

				}
				else{
					// no task
				}
			}
			else{
				over_current_faultl1_dsg_cnt=0;

			}
		}
	}
	else{

		over_current_alertl1_dsg_cnt=0;
		over_current_faultl1_dsg_cnt=0;
	}

#if HOMOLOGATIONCODE
	// as soon as cutoff happens current become zero and waits for 60 secs

	if((BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L1 == 1) && ((temp_current > MASTER_CONFIGURATION_OVERCURRENT_DSG_L1_ALERT))){
		++over_current_fault_recov_cnt1;
		if(over_current_fault_recov_cnt1>=OVERCURRENT_DCHG_RECOV_DURATION)
		{
			over_current_fault_recov_cnt1=0;

			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L1 = 0;

		}
	}
	else{

		over_current_fault_recov_cnt1=0;
	}


	if((BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L2 == 1)&&(temp_current > MASTER_CONFIGURATION_OVERCURRENT_DSG_L2_ALERT)){
		++over_current_fault_recov_cnt2;
		if(over_current_fault_recov_cnt2>=OVERCURRENT_DCHG_RECOV_DURATION)
		{
			over_current_fault_recov_cnt2=0;

			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L2 = 0;

		}
	}
	else{

		over_current_fault_recov_cnt2=0;
	}


	if((BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L3 == 1) &&(temp_current > MASTER_CONFIGURATION_OVERCURRENT_DSG_L3_ALERT)){
		++over_current_fault_recov_cnt3;
		if(over_current_fault_recov_cnt3>=OVERCURRENT_DCHG_RECOV_DURATION)
		{
			over_current_fault_recov_cnt3=0;


			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L3 = 0;
		}
	}
	else{

		over_current_fault_recov_cnt3=0;
	}


#endif
	// current during charging
}

void Check_current_fault_CHG(){


	static  uint8_t overcurrent_alert_chg_cnt=0;
	static  uint8_t overcurrent_fault_chg_cnt=0;
	float temp_current = 0;
	osMutexAcquire(can_mutexHandle, 10);
     temp_current =ina.ina_current.data; // #change_131
	osMutexRelease(can_mutexHandle);

	if(temp_current > MASTER_CONFIGURATION_OVERCURRENT_CHG_ALERT){

		++overcurrent_alert_chg_cnt;
		if(overcurrent_alert_chg_cnt>ALERT_COUNT){
			BMSFaultandAlertFlags.ChargingAlertFlags.Overcurrent_chg=1;
			if(((temp_current) > MASTER_CONFIGURATION_OVERCURRENT_CHG)&& (BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg == 0)){

				++overcurrent_fault_chg_cnt;
				if(overcurrent_fault_chg_cnt>=20)
				{
					BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg = 1;
					overcurrent_fault_chg_cnt=0;
				}
			}
			else
			{
				overcurrent_fault_chg_cnt=0;
			}
		}
	}
	else{
		overcurrent_alert_chg_cnt=0;
	}

#if HOMOLOGATIONCODE
	/*overcurrent fault recovery during charging  */

	if( BMSFaultandAlertFlags.ChargingAlertFlags.Overcurrent_chg ==1 ){

		if(overcurrent_chg_cnt_recov>=OVERCURRENT_CHG_RECOV_DURATION){

			BMSFaultandAlertFlags.ChargingAlertFlags.Overcurrent_chg =0;

			overcurrent_chg_cnt_recov=0;
		}
		else{
			++overcurrent_chg_cnt_recov;
		}
	}
	else
	{
		overcurrent_chg_cnt_recov=0;
	}

#endif
}


#define OK 1
#define FAULT 0
#define check 0
#if check
void CheckFetOpenCktDetection()
{
	INA237_Voltage(&ina);

	{
		BMSOpVoltage=(uint8_t )ina.Vbus.data+2.5;
		if((BMSOpVoltage<(sumofcellvolt+2))&&(BMSOpVoltage>(sumofcellvolt-2)))  //fets off ==batvolt
			//fets_on==batvolt/2
		{
			if((READ_CHG_FET&&READ_DSG_FET)==0)
			{
				FetsShortCircuitStatus=RESET;
			}
			else
			{
				FetsShortCircuitStatus=SET;
			}
		}
		else if(BMSOpVoltage>=(sumofcellvolt/2))
		{
			if((READ_CHG_FET||READ_DSG_FET)==1)
			{
				FetsShortCircuitStatus=RESET;
			}
			else
			{
				FetsShortCircuitStatus=SET;
			}
		}
	}
}


void CheckFetClosedCktDetection()
{

	INA237_Voltage(&ina);
	if((READ_CHG_FET||READ_DSG_FET)==1)
	{

		if(BMSOpVoltage==sumofcellvolt)
		{
			OpenCircuitStatus=OK;
		}
		else
		{
			OpenCircuitStatus=FAULT;
		}
	}
	else
	{
		if((READ_CHG_FET||READ_DSG_FET)==1)
		{

			if(BMSOpVoltage==sumofcellvolt)
			{
				OpenCircuitStatus=OK;
			}
			else
			{
				OpenCircuitStatus=FAULT;
			}
		}
	}
}
#endif


/*
 * =======================================================================================
 * fault flag updates
 * =======================================================================================
 */

/*
fault_status_typedef check_fault_flag()
{
	if((BMSFaultFlag.DischargingFaultFlags.Overcurrent==1)||(Over_fet_temp_fault[0]==1)||(Over_fet_temp_fault[1]==1)||(Over_Cell_temp_fault[0]==1)\
			||(Over_Cell_temp_fault[1]==1)||(Over_Cell_temp_fault[2]==1||Over_Cell_temp_fault[3]==1)||(Over_fet_temp_fault[0]==1\
					||Over_fet_temp_fault[1]==1)||(overvoltage_fault==1)||(undervoltage_fault==1)||(BMSFaultFlag.DischargingFaultFlags.Overcurrent==0x1)||\
					(BMSFaultFlag.ChargingFaultFlags.Overcurrent==1||CellOverVoltDetected==1||CellUnderVoltDetected==1))
	{
		return !NO_FAULT;
	}
	else
		return NO_FAULT;
}
 */
// dont allow other battery pack to
#if 0
static float tmp[4][2];
static float delta[4];

void  rateofTemperatureChange()
{
	static uint8_t i=0,j=0,cnt=0;

	while(cnt<2)
	{
		for(j=0; j<4  ; j++)
		{
			tmp[j][i]=Tc[j];
			delta[j]=tmp[j][1]-tmp[j][0];

			if(delta[j]>=MAX_RATEOFTEMP && ((BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp))){
				// set alert
				BMSFaultandAlertFlags.thermalrunaway=1;
			}
		}
		cnt++;
	}

	i++;


	if(i>1){
		i=0;
	}
	if(cnt>1){
		cnt=0;
	}
}

static float tmp[4][2];
static float delta[4];

#endif
uint8_t CTP_SlopFlag_1,CTP_DeltaFlag_2,CTP_Flag_3;
float Ttemp[7];
float tempPrev[7];
float rateofchangeoftemp[7];
float Tavg[7];
uint8_t ratecounter=0,i=0,j=0,power=0,false_counter=0;
float sum=0;
void thermal_run_away()
{
	/*
	 *  lOCAL VARIABLE INITIALISATION
	 */
	static uint16_t TRA_cnt;
	static uint16_t TRC_cnt;

	/*
	 * CTP DETECTION MECHANISM
	 */

	if(MaxCellTemp > THERMALALARM_TMP)
	{
#if 1
#if 1
		for(i=0;i<7;i++)
		{
			Ttemp[i]=Ttemp[i]+Tc[i+2];
		}

		ratecounter++;
		if(ratecounter>10)     /*** CHANGED FROM 10 TO 50 AS PART OF NEW THERMAL RUN-AWAY LOGIC ***/   /** THIS LOGIC IMPLIES CHANGE OF (1°C/5sec) **/ /**As per the ARAI requirement, there should be 5 min early warning in case of thermal runaway and we are not sure whether we are meeting after adding this third logic.**/
		{
			ratecounter=0;


			for(i=0;i<7;i++)
			{
				Tavg[i]=Ttemp[i]*0.1f;    /*** CHANGED FROM 0.1 TO 0.02 AS PART OF NEW THERMAL RUN-AWAY LOGIC ***/ /**As per the ARAI requirement, there should be 5 min early warning in case of thermal runaway and we are not sure whether we are meeting after adding this third logic.**/

		if(power == 0)
		{
			tempPrev[i]=Tavg[i];

		}

		rateofchangeoftemp[i]=Tavg[i]-tempPrev[i];

		tempPrev[i]=Tavg[i];
		Ttemp[i]=0;
	}
	power =1;


//		if(((rateofchangeoftemp[0]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[1]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[2]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[3]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[4]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[5]>=MAX_RATEOFTEMP)  || (rateofchangeoftemp[6]>=MAX_RATEOFTEMP)   )  &&   (BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp == 1 ) )
		if(((rateofchangeoftemp[0]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[1]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[2]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[3]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[4]>=MAX_RATEOFTEMP) || (rateofchangeoftemp[5]>=MAX_RATEOFTEMP)  || (rateofchangeoftemp[6]>=MAX_RATEOFTEMP)   ) )
		{
			false_counter++;
			if(false_counter>THERML_FAULT_CNT)
			{
				CTP_SlopFlag_1 =1;

			}
		}
		else
		{
			false_counter=0;
			CTP_SlopFlag_1 = 0;

		}


		}
#endif




		if((MaxCellTemp - MinCellTemp) > THERMALALARM_DELTA)
		{
			if(TRA_cnt>10)
			{
				CTP_DeltaFlag_2 =1;
				TRA_cnt=0;
			}
			else
			{
				TRA_cnt++;
			}

		}
		else
		{
			CTP_DeltaFlag_2 = 0;
			TRA_cnt =0;
		}

#endif



		if((CTP_DeltaFlag_2 == 1) && (CTP_SlopFlag_1 == 1)&&(BMSFaultandAlertFlags.thermalrunaway==0))
		{
			BMSFaultandAlertFlags.thermalrunaway = 1;
		
		}

	}





	/*
	 *  CTP RECOVERY MECHANISM
	 */



	if(MaxCellTemp < THERMALALARM_REC)
	{
		if(TRC_cnt>10)
		{

			if(BMSFaultandAlertFlags.thermalrunaway == 1)
			{

				BMSFaultandAlertFlags.thermalrunaway = 0;
			
			}
			TRC_cnt=0;
		}
		else
		{
			TRC_cnt++;
		}

	}
	else
	{
		TRC_cnt =0;
	}


}






/*
 * RECOVERY FUNCTIONS FOR PROTECTION
 */

void FaultRecoveryFunction()
{
	/*pack over voltage recovery*/
	static uint16_t overvoltage_recov_fault_cnt=0;
	static uint16_t cellvoltage_recov_fault_cnt;
	static uint16_t  cell_temp_recov_cnt=0;
	static uint16_t fet_temp_recov_cnt=0;
	static uint16_t  cell_untemp_dsg_recov_cnt=0;
	static uint16_t  cell_ovtemp_recov_CHG_cnt=0;
	static uint16_t  cell_untemp_recov_CHG_cnt=0;
	static uint16_t overcurrent_chg_cnt_recov=0;
	static uint16_t over_current_fault_recov_cnt;

	float volt=sumofcellvolt;
	float temp_current = 0;
	//MaxCellVolt();
	osMutexAcquire(can_mutexHandle, 10);
	GetMaxCellTemp();
	GetMaxFETTemp();
	temp_current = ina.ina_current.data;
	osMutexRelease(can_mutexHandle);

	//pack over volt recovery
	if((BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt==bmsTRUE\
			||BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt==1\
			||BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt==1\
			||BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt==1) && (volt < PACKOVERVOLT_DCHG_RECOVERY)){

		overvoltage_recov_fault_cnt ++;

		if(overvoltage_recov_fault_cnt >= RECOVERY_COUNT){
			overvoltage_recov_fault_cnt =bmsFALSE;

			BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt = bmsFALSE;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt=bmsFALSE;
			BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt = bmsFALSE;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt=bmsFALSE;

		}
	}
	else
	{
		overvoltage_recov_fault_cnt = 0;
	}


	/*cell over voltage recovery */

	if((BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt==bmsTRUE\
			||BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt==1) && (MaxCellVolt() < CELLOVERVOLT_DCHG_RECOVERY)){

		cellvoltage_recov_fault_cnt ++;

		if(cellvoltage_recov_fault_cnt >= RECOVERY_COUNT){
			cellvoltage_recov_fault_cnt = bmsFALSE;

			BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt = bmsFALSE;
			BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt=bmsFALSE;

		}
	}
	else
	{
		cellvoltage_recov_fault_cnt = 0;
	}


	/* pack over temperature recovery during discharging */

	if((MaxCellTemp<CELLOVERTEMP_DSG_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp == 1)){
		if(cell_temp_recov_cnt > OVER_TEMP_REC_CHK_CYCLE){
			BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.MotorTurnoff_Fault = 0;
			cell_temp_recov_cnt=0;
		}
		else
		{
			++cell_temp_recov_cnt;
		}
	}
	else{
		cell_temp_recov_cnt=0;
	}



	/* FET over temperature recovery during discharging */

	if((MaxFETTemp<FETOVERTEMP_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp == 1)){
		++fet_temp_recov_cnt;
		if(fet_temp_recov_cnt > OVER_TEMP_CHK_CYCLE){
			BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp = 0;
		}
	}
	else{
		fet_temp_recov_cnt=0;
	}


	/* Pack under temperature recovery during discharging */

	if((MinCellTemp>CELLUNDERTEMP_DSG_RECOV) && ( BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp == 1||BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp == 1)){
		++cell_untemp_dsg_recov_cnt;
		if(cell_untemp_dsg_recov_cnt > RECOVERY_COUNT){
			BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp = 0;
		}
	}
	else{
		cell_untemp_dsg_recov_cnt=0;
	}


	/* pack over temperature recovery during charging */

	if((MaxCellTemp<CELLOVERTEMP_CHG_RECOV) && ( BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp == 1||BMSFaultandAlertFlags.ChargingAlertFlags.PackOverTemp == 1)){

		if(cell_ovtemp_recov_CHG_cnt > OVER_TEMP_REC_CHK_CYCLE){
			BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackOverTemp = 0;
			BMSFaultandAlertFlags.ChargerTurnoff_Fault =0;
			cell_ovtemp_recov_CHG_cnt=0;
		}
		else{
			++cell_ovtemp_recov_CHG_cnt;
		}
	}
	else{
		cell_ovtemp_recov_CHG_cnt=0;
	}


	/* pack under temperature recovery during charging */

	if((MinCellTemp>CELLUNDERTEMP_CHG_RECOV) && ( BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp == 1|| BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp == 1)){
		++cell_untemp_recov_CHG_cnt;
		if(cell_untemp_recov_CHG_cnt > RECOVERY_COUNT){
			BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp= 0;
			BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp = 0;
		}
	}
	else{
		cell_untemp_recov_CHG_cnt=0;
	}


	// as soon as cutoff happens current become zero and waits for 60 secs

	if((BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1 == 1)\
			|| (BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2 == 1)\
			|| (BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3 == 1)){

		++over_current_fault_recov_cnt;

		if(over_current_fault_recov_cnt>=OVERCURRENT_DCHG_RECOV_DURATION)
		{
			over_current_fault_recov_cnt=0;
			BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1 = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L1 = 0;
			BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2 = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L2 = 0;
			BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3 = 0;
			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L3 = 0;
		}
	}
	else{

		over_current_fault_recov_cnt=0;
	}



	/*overcurrent fault recovery during charging  */

	if(BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg==1){

		if(overcurrent_chg_cnt_recov>=OVERCURRENT_CHG_RECOV_DURATION){ //changed from 600u to 50u

			BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg = 0;
			BMSFaultandAlertFlags.ChargingAlertFlags.Overcurrent_chg =0;


			overcurrent_chg_cnt_recov=0;
		}
		else{
			++overcurrent_chg_cnt_recov;
		}
	}
	else
	{
		overcurrent_chg_cnt_recov=0;
	}

}
void HW_ShortCircuit_Debounce(void)
{
	if ((statuslatch != 0) && (shutdown_flag == 0))
	{   //CHANGE_SHUT

	
			BMSFaultandAlertFlags.shortcircuit_detected =1;


	}
}
void ResetLatchFault(void)
{
		RESETLATCH(0);
		osDelay(1);
		RESETLATCH(1);
}

void UV_SetOperationMode(void)
{
	if((((gMinCellVolt_f > CELLUNDEROLT_DCHG) && (BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt == 0U))|| (gbms_operatingmode_e == BMS_STATE_ACTIVE)) && (bcm_rx.connected_charger == 0) )
	{
		gbms_operatingmode_e = BMS_STATE_ACTIVE;
	}
	else if((bcm_rx.connected_charger == 0) && (gPreviousOperationmode_e != BMS_STATE_CHARGER_CONNECTED))
	{
		gbms_operatingmode_e = BMS_STATE_WAKEUP;
	}
	else if((bcm_rx.connected_charger == 1) && (bcm_rx.charging_on_progress == 0))
	{
		gbms_operatingmode_e = BMS_STATE_CHARGER_CONNECTED;
	}
	else if((bcm_rx.connected_charger == 1) && (bcm_rx.charging_on_progress == 1))
	{
		gbms_operatingmode_e = BMS_STATE_CHARGING_ON_PROGRESS;
	}
	else
	{
		gbms_operatingmode_e = BMS_STATE_ACTIVE;
	}


}
uint16_t UV_SetThreshold(bms_operatingmode_et abms_operatingmode_e)
{
	uint16_t lThreshold_u16 =0;

	switch(abms_operatingmode_e)
	{
	case BMS_STATE_WAKEUP:
			lThreshold_u16 = UNDER_VOLTAGE_CHGR_NOT_CONCT_COUNTER;
			gPreviousOperationmode_e = gCurrentOperationmode_e;
			gCurrentOperationmode_e = BMS_STATE_WAKEUP;
			break;

	case BMS_STATE_ACTIVE:
			lThreshold_u16 = UNDER_VOLTAGE_COUNTER;
			gPreviousOperationmode_e = gCurrentOperationmode_e;
			gCurrentOperationmode_e = BMS_STATE_ACTIVE;
			break;

	case BMS_STATE_CHARGER_CONNECTED:
			lThreshold_u16 = UNDER_VOLTAGE_CHGR_CONCT_COUNTER;
			gPreviousOperationmode_e = gCurrentOperationmode_e;
			gCurrentOperationmode_e = BMS_STATE_CHARGER_CONNECTED;
			break;

	case BMS_STATE_CHARGING_ON_PROGRESS:
			lThreshold_u16 = UNDER_VOLTAGE_CHGR_NOT_CONCT_COUNTER;
			gPreviousOperationmode_e = gCurrentOperationmode_e;
			gCurrentOperationmode_e = BMS_STATE_CHARGING_ON_PROGRESS;
			break;

	default:
			lThreshold_u16 = UNDER_VOLTAGE_COUNTER;
			gPreviousOperationmode_e = gCurrentOperationmode_e;
			gCurrentOperationmode_e = BMS_STATE_ACTIVE;

	}
	if(gCurrentOperationmode_e != gPreviousOperationmode_e)
	{
		gUV_ShutdownCounter_u16 = 0;
	}

	return lThreshold_u16;
}

void UV_ShutDownHandler(void)
{


	static uint16_t lthreshold_u16=0;

	UV_SetOperationMode();

	lthreshold_u16 = UV_SetThreshold(gbms_operatingmode_e);


	if((BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt == 1U) || (BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderVolt == 1U)|| (BCM_ShutCmd == 0x1U))

		{
				if(gbms_operatingmode_e != BMS_STATE_CHARGING_ON_PROGRESS)
				{
					gUV_ShutdownCounter_u16++;

					if (gUV_ShutdownCounter_u16 > lthreshold_u16)
					{
								Change_State(state_SHUTDOWN);
						gUV_ShutdownCounter_u16=0;
					}

				}
		}

}

void GeneratePreChargePulseSequence(void)
{
    uint8_t l_PulseCount_u8 = 0u;
    for (l_PulseCount_u8 = 0; l_PulseCount_u8 < 3; l_PulseCount_u8++)
    {
        PRE_CHG(1);
        osDelay(3);
        PRE_CHG(0);
        osDelay(3);
    }
}

