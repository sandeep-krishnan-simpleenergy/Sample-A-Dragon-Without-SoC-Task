/*
 * FETcontrol.c
 *
 *  Created on: 20-Dec-2022
 *      Author: electricals
 */


#include "main.h"
#include "FETcontrol.h"
#include "temp.h"
#include "state_machine.h"
#include "math.h"
#include "api_medianFilter.h"
#include "companion.h"


/*
 *
 *
 *
 *
 * */


/* Median filter handle for Load Voltage */
static s_medianFilterHandle g_loadVoltMedianFilter_s;
static uint8_t g_loadVoltMedianInit_u8 = 0U;

float gPrevPackVoltage_f = 0.0f;
uint8_t gSpikeCounterPack_u8 = 0U;
s_medianFilterHandle gMedianPackVoltage_s={0};

#define LOAD_VOLTAGE_MEDIAN_FILTER_WINDOW 1

//#define ADC_CONVERSION     ((VOLTSENSE_R1+VOLTSENSE_R2)*VOLTSENSE_R2_INV) //0.031945
uint8_t Hw_version[8]={0};
uint8_t Hw_id,Rv_id;
// Moving average filter for PPower voltage
#define PPOWER_VOLTAGE_MA_WINDOW 4
#define LOAD_VOLTAGE_MA_WINDOW 5

s_medianFilterHandle medianfilter={0};



float FilterPackVoltage(float aRawPackVoltage)
{

    float lDeviation_f;
    u_medianValue lPutValue_u;
    u_medianValue lGetValue_u;


     if(gPrevPackVoltage_f== 0U)
          {
        	  gPrevPackVoltage_f = aRawPackVoltage;
          }
          else
          {
              lDeviation_f = aRawPackVoltage - gPrevPackVoltage_f;

              if(fabs(lDeviation_f) > LOAD_VOLTAGE_THRESHOLD_V)
              {
                  gSpikeCounterPack_u8++;

                  if(gSpikeCounterPack_u8 > SPIKE_COUNTER)
                  {
                	  
                        gPrevPackVoltage_f = aRawPackVoltage;
                      gSpikeCounterPack_u8 = 0U;

                  }
                  else
                  {
                
                  }
              }
              else
              {
                	  gPrevPackVoltage_f = aRawPackVoltage;
                         gSpikeCounterPack_u8 = 0U;
                  
              }
          }

          /*--------------------------------------------------
           * Median Filter Buffer Update
           *--------------------------------------------------*/

          lPutValue_u.f32=  gPrevPackVoltage_f;

         if(medianFilterPutAndGetMedian_e(&gMedianPackVoltage_s,lPutValue_u,&lGetValue_u) != E_MEDIAN_FILTER_OK)
          {
              /* Handle error */
			  lGetValue_u.f32 = gPrevPackVoltage_f;  /* Fallback to previous value */
          }

          return lGetValue_u.f32;

}

float read_junction_voltage()
{
	float VBatN_Jn = 0;
// put conversion formula
	VBatN_Jn= VSENSE_VBATN_JN * ADC_CONVERSION;

return VBatN_Jn;
}

volatile float VbatN_Pack=0;
float  read_pack_voltage()
{
	//put conversion formula
	VbatN_Pack = VSENSE_VBATN_PACK * ADC_CONVERSION;
	// Apply moving average filter
	return VbatN_Pack;


}

float  read_VbatNFuse_voltage()
{
//put coverion formula
	float VbatN_Fuse = 0;

	VbatN_Fuse = VSENSE_VBATN_FUSE * ADC_CONVERSION;

	return VbatN_Fuse;
}

volatile float VbatP_power=0;
float  read_VbatPPower_voltage()
{
	//put conversion formula
	VbatP_power = VSENSE_VBATP * ADC_CONVERSION;
	// Apply independent moving average filter for PPower voltage
	return VbatP_power;


}

float  read_VbatPControl_voltage()
{
//put coverion formula
	float Batt_Volt_Sense = 0;

		Batt_Volt_Sense = BAT_VOLT_SENSE * ADC_CONVERSION;

	return Batt_Volt_Sense;

}

void LoadVoltageMedianFilter_Init(void)
{
    (void)medianFilterInit_e(&gMedianPackVoltage_s,
                             MEDIAN_FILTER_MAX_WINDOW,   /* must be odd */
                             E_MEDIAN_FILTER_FLOAT);

}




float readLoadVoltage(void)
{
    volatile float v_pack_p = 0.0f;
    volatile float v_pack_n = 0.0f;
	volatile float l_raw_voltage_f=0;
	volatile float l_filtered_voltage_f=0;

    v_pack_p    = read_VbatPPower_voltage();
    v_pack_n = read_pack_voltage();

    l_raw_voltage_f = (float)(v_pack_p - v_pack_n);


    /* Put value into median filter */
	l_filtered_voltage_f= FilterPackVoltage(l_raw_voltage_f);

    return l_filtered_voltage_f;
}


/*****************************dsg fet status check ***********************************/

uint8_t dsg_fet_status(){

	uint8_t state;

	state=0;

#if 1
	if(read_junction_voltage()<=FETSONJNVOLT){
		return 1;
	}
	else if(read_junction_voltage() >= FETSOFFJNVOLT){//read_VbatPPower_voltage()-5.0f
		return 0;
	}
#else
	state=HAL_GPIO_ReadPin(DSG_FET_STATUS_GPIO_Port, DSG_FET_STATUS_Pin);
#endif
	return state;
}

/*****************************chg fet status check ***********************************/
uint8_t chg_fet_status(){

	uint8_t state;
	state=0;

#if 1
	if(read_pack_voltage() <= FETSONPACKVOLT){
		return 1;
	}
	else if(read_pack_voltage() >= FETSONPACKVOLT){
		return 0;
	}
#else
	state=HAL_GPIO_ReadPin(CHG_FET_STATUS_GPIO_Port, CHG_FET_STATUS_Pin);
#endif
	return state;
}


/*****************************************discharge fet on/off**********************************/

void DischargeFETONOFF(uint8_t Input)
{
	if(Input==0)
	{
		if(dsg_fet_status()== 1)//on
		{
			MyMacWriteStatus(0x20);  //  discharge fet off
		}
	}
	else
	{

		if( dsg_fet_status() == 0)//on
		{
			MyMacWriteStatus(0x20);  //  discharge fet on
		}
	}

}

/*****************************************charge fet on/off**********************************/
void ChargeFETONOFF(uint8_t Input)
{
	if(Input==0)
	{
		if(chg_fet_status()== 1)//on
		{
			MyMacWriteStatus(0x1f);	// charge fet off
		}
	}
	else
	{

		if(chg_fet_status() == 0)//off
		{
			MyMacWriteStatus(0x1f);	 // charge fet on
		}
	}
}

void ReadHW_version()
{
	uint8_t hw_id0=0,hw_id1=0, rev_id0,rev_id1;
	hw_id0=HAL_GPIO_ReadPin(HW_ID0B7_GPIO_Port, HW_ID0B7_Pin);
	hw_id1=HAL_GPIO_ReadPin(HW_ID0_GPIO_Port, HW_ID0_Pin);
	rev_id0=HAL_GPIO_ReadPin(REV_ID0_GPIO_Port, REV_ID0_Pin);
	rev_id1=HAL_GPIO_ReadPin(REV_ID1_GPIO_Port, REV_ID1_Pin);

	Hw_version[0]=hw_id0;
	Hw_version[1]=hw_id1;
	Hw_version[2]=rev_id0;
	Hw_version[3]=rev_id1;

Hw_id=(Hw_version[0]+(Hw_version[1]<<1));
Rv_id= (Hw_version[2]+(Hw_version[3]<<1));

}


