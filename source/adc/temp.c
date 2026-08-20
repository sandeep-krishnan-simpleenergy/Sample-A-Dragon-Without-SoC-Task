
/*
 * temp.c
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */

#include"temp.h"
#include"math.h"
#include "flash_manager.h"
#include "i2c_bus.h"
#include "state_machine.h"
#include "diagnostic.h"
#include "stdbool.h"
#include "can_bus.h"

extern ADC_HandleTypeDef hadc1;
uint8_t adc_convCpltFlag=1;
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc){

	adc_convCpltFlag=1;
}
/*-----------------------------------
 * stein-hart formula
 * ----------------------------------
 */
//
float R1 = 10000.0f;
float logR2, R2, T, Tf[6];
float  Tc[9];
//float c1 =0.5353261086e-03, c2 =   3.087300467e-04, c3 = -0.06182472699e-07;
float c1 =0.8260561234E-03, c2 =2.628945526e-04, c3 =1.361602091e-07;
float s1 =0.7929607655e-03,s2 = 2.696875013e-04, s3 =	0.9873333050e-07;

/* Temperature filtering variables for Tc array */
static float gPrevTc_f32a[9] = {0};
#define MAX_TEMP_CHANGE_TC 10.0f
#define AFE_TEMP_SHORT_LIMIT_TC 130.0f
#define AFE_TEMP_OPEN_LIMIT_TC -20.0f
#define FAULT_PERSISTENCE_COUNT_TC 3

uint32_t adc_value[12];

float test_temp;

volatile int8_t charge_fet_temperature;
volatile int8_t discharge_fet_temperature;
volatile int8_t  cell_temp_1;
volatile int8_t  cell_temp_2;
volatile int8_t  cell_temp_3;
volatile int8_t  cell_temp_4;
volatile int8_t cell_temp_5;
volatile int8_t AveragePackTemp;
volatile uint8_t gNTCspike_u8a[5]={0};
volatile uint8_t gAFENTCspike_u8a[2]={0};

volatile float BAT_VOLT_SENSE;
volatile float VSENSE_VBATN_FUSE;
volatile float VSENSE_VBATP;
volatile float VSENSE_VBATN_PACK;
volatile float VSENSE_VBATN_JN;
//#newhw

volatile float g_NTC_Temp_Celsius_fa[7] =  {0.0f};

HAL_StatusTypeDef adc_status;

uint32_t ADCvalue_pchg1;
uint8_t ADC_VALUES_ERROR;

/* Function to apply temperature filtering to Tc array */
void Temperature_Filter_Apply(uint8_t aIndex_u8, float aNewTemp_f32)
{
const uint8_t lSpikeIdx_u8 = (uint8_t)(aIndex_u8 - NTC_SENSOR_OFFSET);
const bool lIsOpen_bl = (((gNTCopen_u8 >>(aIndex_u8 - 2)) & 1) != 0u);
const bool lIsShort_bl = (((gNTCshort_u8 >>(aIndex_u8 - 2)) & 1) != 0u);
const float lDelta_f32 = fabsf(aNewTemp_f32 - gPrevTc_f32a[aIndex_u8]);
const bool lIsSpike_bl = (lDelta_f32 > MAX_TEMP_CHANGE_TC);

if ((lIsSpike_bl == true) &&
    (lIsOpen_bl  == false) &&
    (lIsShort_bl == false) &&
    (gNTCspike_u8a[lSpikeIdx_u8] < NTCSPIKECOUNT))
{
    /* Spike: hold previous value */
    Tc[aIndex_u8] = gPrevTc_f32a[aIndex_u8];
    gNTCspike_u8a[lSpikeIdx_u8]++;
}
else
{
    /* Normal reading or accepted step change */
    Tc[aIndex_u8]           = aNewTemp_f32;
    gPrevTc_f32a[aIndex_u8] = aNewTemp_f32;
    gNTCspike_u8a[lSpikeIdx_u8] = 0u;
}
}

void MeasureAllAdcValues()
{
	uint8_t lindex_u8=0;


	adc_status=	HAL_ADC_Start_DMA(&hadc1,adc_value , 12);
	if (adc_status == (HAL_ERROR || HAL_TIMEOUT))
	{
		ADC_VALUES_ERROR = 1;
	}

	//ch for temps channel no 5 to channel no 11

	for( lindex_u8=5;lindex_u8<7;lindex_u8++){

		// make this in macro
		R2=(R1*adc_value[lindex_u8]*(3.3/4095))/(3.3-adc_value[lindex_u8]*(3.3/4095));
		logR2 = logf(R2);                           //remove log function
		T = (1.0 / (s1 + s2*logR2 + s3*logR2*logR2*logR2));

		osMutexAcquire(can_mutexHandle, 10);
		Tc[lindex_u8-5] = T - 273.15;
		osMutexRelease(can_mutexHandle);
	}

	for(lindex_u8=7;lindex_u8<12;lindex_u8++){
		// make this in macro
		R2=(R1*adc_value[lindex_u8]*(3.3/4095))/(3.3-adc_value[lindex_u8]*(3.3/4095));
		logR2 = logf(R2);                           //remove log function
		T = (1.0 / (c1 + c2*logR2 + c3*logR2*logR2*logR2));

		osMutexAcquire(can_mutexHandle, 10);
		Tc[lindex_u8-5] = T - 273.15;
		osMutexRelease(can_mutexHandle);
	}

	// Apply temperature filtering to all Tc[] values before using them
	osMutexAcquire(can_mutexHandle, 10);
	for(lindex_u8=2; lindex_u8<7; lindex_u8++) {  // Filter Tc[0] to Tc[6] (excluding AFE temps)
		Temperature_Filter_Apply(lindex_u8, Tc[lindex_u8]);
	}
	osMutexRelease(can_mutexHandle);

	AveragePackTemp=(Tc[4]+Tc[5]+Tc[6]+Tc[2]+Tc[3])/4;
	osMutexAcquire(can_mutexHandle, 10);

	//Voltage
	BAT_VOLT_SENSE= ADCVOLTCONV(adc_value[0]);
	VSENSE_VBATN_FUSE=ADCVOLTCONV(adc_value[1]);
	VSENSE_VBATP=ADCVOLTCONV(adc_value[2]);
	VSENSE_VBATN_JN=ADCVOLTCONV(adc_value[3]);
	VSENSE_VBATN_PACK=ADCVOLTCONV(adc_value[4]);

	charge_fet_temperature=Tc[0];
	discharge_fet_temperature=Tc[1];
	cell_temp_1=Tc[3];
	cell_temp_2=Tc[4];
	cell_temp_3=Tc[5];
	cell_temp_4=Tc[6];
	cell_temp_5=Tc[2];
	Tc[7] = afe_temp.fbtemp2;
	Tc[8] = afe_temp.fbtemp3;

	g_NTC_Temp_Celsius_fa[0]=Tc[3];
	g_NTC_Temp_Celsius_fa[1]=Tc[4];
	g_NTC_Temp_Celsius_fa[2]=Tc[5];
	g_NTC_Temp_Celsius_fa[3]=Tc[6];
	g_NTC_Temp_Celsius_fa[4]=Tc[2];
	g_NTC_Temp_Celsius_fa[5]=Tc[7];
	g_NTC_Temp_Celsius_fa[6]=Tc[8];

//	AFE_NTC_open_circuit_check();
//	AFE_NTC_short_circuit_check();
	NTC_open_circuit_check();
	NTC_Short_circuit_check();

	CANTempOverflowCheck();


	osMutexRelease(can_mutexHandle);

}

void CANTempOverflowCheck()
{
	 volatile float temp1_scaled=0.0f;
	 volatile float temp2_scaled=0.0f;
	 volatile float temp3_scaled=0.0f;
	 volatile float temp4_scaled=0.0f;
	 volatile float temp5_scaled=0.0f;
	 volatile float temp6_scaled=0.0f;
	 volatile float temp7_scaled=0.0f;


		temp1_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[0]) - 80;
		temp2_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[1]) - 80;
		temp3_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[2]) - 80;
		temp4_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[3]) - 80;
		temp5_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[5]) - 80;
		temp6_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[6]) - 80;
		temp7_scaled = ( (int8_t)g_NTC_Temp_Celsius_fa[4]) - 80;


	if (ShutdownAFEFlag != 1)
	    {
			if(((gNTCopen_u8 >> 1) & 1)==1)
				{
					msg120.fbtemp1=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 1) & 1)==1)
				{
					msg120.fbtemp1=(int8_t)127;
				}
				else
				{
					msg120.fbtemp1 = (g_NTC_Temp_Celsius_fa[0] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[0] > 127) ? 127 : (int8_t)(temp1_scaled);
				}

			if(((gNTCopen_u8 >> 2) & 1)==1)
				{
					msg120.fbtemp2=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 2) & 1)==1)
				{
					msg120.fbtemp2=(int8_t)127;
				}
				else
				{
					msg120.fbtemp2 = (g_NTC_Temp_Celsius_fa[1] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[1] > 127) ? 127 : (int8_t)(temp2_scaled);
				}
			if(((gNTCopen_u8 >> 3) & 1)==1)
				{
					msg120.fbtemp3=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 3) & 1)==1)
				{
					msg120.fbtemp3=(int8_t)127;
				}
				else
				{
					msg120.fbtemp3 = (g_NTC_Temp_Celsius_fa[2] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[2] > 127) ? 127 : (int8_t)(temp3_scaled);
				}
			if(((gNTCopen_u8 >> 4) & 1)==1)
				{
					msg120.fbtemp4=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 4) & 1)==1)
				{
					msg120.fbtemp4=(int8_t)127;
				}
				else
				{
					msg120.fbtemp4 = (g_NTC_Temp_Celsius_fa[3] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[3] > 127) ? 127 : (int8_t)(temp4_scaled);
				}
			if(((gNTCopen_u8 >> 0) & 1)==1)
				{
					msg120.fbtemp5=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 0) & 1)==1)
				{
					msg120.fbtemp5=(int8_t)127;
				}
				else
				{
					msg120.fbtemp5 = (g_NTC_Temp_Celsius_fa[4] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[4] > 127) ? 127 : (int8_t)(temp7_scaled);
				}
			if(((gNTCopen_u8 >> 5) & 1)==1)
				{
					msg120.fbtemp6=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 5) & 1)==1)
				{
					msg120.fbtemp6=(int8_t)127;
				}
				else
				{
					msg120.fbtemp6 = (g_NTC_Temp_Celsius_fa[5] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[5] > 127) ? 127 : (int8_t)(temp5_scaled);
				}
			if(((gNTCopen_u8 >> 6) & 1)==1)
				{
					msg120.fbtemp7=(int8_t)-127;
				}
			else if (((gNTCshort_u8 >> 6) & 1)==1)
				{
					msg120.fbtemp7=(int8_t)127;
				}
				else
				{
					msg120.fbtemp7 = (g_NTC_Temp_Celsius_fa[6] < -128) ? -127 : (g_NTC_Temp_Celsius_fa[6] > 127) ? 127 : (int8_t)(temp6_scaled);
				}
	//
	//		msg120.fbtemp7 = ((int8_t) g_NTC_Temp_Celsius_fa[4]) - 80;
	//		msg120.fbtemp5 = ((int8_t) g_NTC_Temp_Celsius_fa[5]) - 80;
	//		msg120.fbtemp6 = ((int8_t) g_NTC_Temp_Celsius_fa[6]) - 80;



	    }

}

void ADCPchgConfig(void)
{

	/* USER CODE BEGIN ADC1_Init 0 */

	/* USER CODE END ADC1_Init 0 */

	ADC_MultiModeTypeDef multimode = {0};
	ADC_ChannelConfTypeDef sConfig = {0};

	/* USER CODE BEGIN ADC1_Init 1 */

	/* USER CODE END ADC1_Init 1 */
	/** Common config
	 */
	hadc1.Instance = ADC1;
	hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
	hadc1.Init.Resolution = ADC_RESOLUTION_12B;
	hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
	hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	hadc1.Init.LowPowerAutoWait = DISABLE;
	hadc1.Init.ContinuousConvMode = DISABLE;
	hadc1.Init.NbrOfConversion = 1;
	hadc1.Init.DiscontinuousConvMode = DISABLE;
	hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
	hadc1.Init.DMAContinuousRequests = DISABLE;
	hadc1.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
	hadc1.Init.OversamplingMode = DISABLE;
	if (HAL_ADC_Init(&hadc1) != HAL_OK)
	{
		Error_Handler();
	}
	/** Configure the ADC multi-mode
	 */
	multimode.Mode = ADC_MODE_INDEPENDENT;
	if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
	{
		Error_Handler();
	}
	/** Configure Regular Channel
	 */
	sConfig.Channel = ADC_CHANNEL_9;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_24CYCLES_5;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
	sConfig.OffsetNumber = ADC_OFFSET_NONE;
	sConfig.Offset = 0;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
	{
		Error_Handler();
	}

}



void ADCPchgConfig_batp(void)
{

	/* USER CODE BEGIN ADC1_Init 0 */

	/* USER CODE END ADC1_Init 0 */

	ADC_MultiModeTypeDef multimode = {0};
	ADC_ChannelConfTypeDef sConfig = {0};

	/* USER CODE BEGIN ADC1_Init 1 */

	/* USER CODE END ADC1_Init 1 */
	/** Common config
	 */
	hadc1.Instance = ADC1;
	hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
	hadc1.Init.Resolution = ADC_RESOLUTION_12B;
	hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
	hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	hadc1.Init.LowPowerAutoWait = DISABLE;
	hadc1.Init.ContinuousConvMode = DISABLE;
	hadc1.Init.NbrOfConversion = 1;
	hadc1.Init.DiscontinuousConvMode = DISABLE;
	hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
	hadc1.Init.DMAContinuousRequests = DISABLE;
	hadc1.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
	hadc1.Init.OversamplingMode = DISABLE;
	if (HAL_ADC_Init(&hadc1) != HAL_OK)
	{
		Error_Handler();
	}
	/** Configure the ADC multi-mode
	 */
	multimode.Mode = ADC_MODE_INDEPENDENT;
	if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
	{
		Error_Handler();
	}
	/** Configure Regular Channel
	 */


	sConfig.Channel = ADC_CHANNEL_7;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_24CYCLES_5;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
	sConfig.OffsetNumber = ADC_OFFSET_NONE;
	sConfig.Offset = 0;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
	{
		Error_Handler();
	}
}
