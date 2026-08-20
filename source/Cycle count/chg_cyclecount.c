/*
 * cycle_count.c
 *
 *  Created on: 29-Nov-2022
 *      Author: electricals
 */


#include "chg_cyclecount.h"

#include "main.h"
#include "soc_est.h"
#include "flash_manager.h"
#include "SOC_EKF.h"
uint8_t Current_SOC;
uint8_t Previous_SOC;
uint8_t SOC_charge_cycle_count;
uint8_t SOC_discharge_cycle_count;
uint8_t Total_Charge_Discharge_cycle_count;

extern DataFlashValues_t DataFlashValues;
void  ChgCycleCount(void)
{

	Current_SOC=  Cell_USOC_uint8_SOC_EKF;

if(Current_SOC-Previous_SOC>=1){
	SOC_charge_cycle_count++;
	Previous_SOC=Current_SOC;

}
else if(Previous_SOC-Current_SOC>=1){
	SOC_discharge_cycle_count ++;
}



	if(SOC_charge_cycle_count>=100 && SOC_discharge_cycle_count>= 100){
		Total_Charge_Discharge_cycle_count ++;
		SOC_charge_cycle_count =0;
		SOC_discharge_cycle_count =0;

	}
	DataFlashValues.CycleCount=Total_Charge_Discharge_cycle_count;
}






