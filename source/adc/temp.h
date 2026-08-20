/*
 * temp.h
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */

#ifndef SENSOR_TEMP_H_
#define SENSOR_TEMP_H_

#include"main.h"

extern volatile int8_t charge_fet_temperature;
extern volatile int8_t discharge_fet_temperature;
extern volatile int8_t cell_temp_1;
extern volatile int8_t cell_temp_2;
extern volatile int8_t cell_temp_3;
extern volatile int8_t cell_temp_4;
extern volatile int8_t cell_temp_5;
extern volatile  int8_t AveragePackTemp;
extern float  Tc[9];
extern uint32_t adc_value[12];
//extern uint8_t gNTCopen_u8a[7];
//extern uint8_t gNTCshort_u8a[7];
extern volatile uint8_t gNTCspike_u8a[5];
extern volatile uint8_t gAFENTCspike_u8a[2];
extern volatile float g_NTC_Temp_Celsius_fa[7];

extern uint8_t ADC_VALUES_ERROR;
typedef struct AFE_temp
  {
	volatile  float  fbtemp1;
	volatile  float  fbtemp2;
	volatile  float fbtemp3;

  } typedef_AFE_temp;
  extern typedef_AFE_temp afe_temp;



extern volatile float BAT_VOLT_SENSE;
extern volatile float VSENSE_VBATN_FUSE;
extern volatile  float VSENSE_VBATP;
extern volatile float VSENSE_VBATN_PACK;
extern volatile  float VSENSE_VBATN_JN;
extern HAL_StatusTypeDef adc_status;
void MeasureAllAdcValues();
void ADCPchgConfig(void);
void ADCPchgConfig_batp(void);

#define ADCVOLTCONV(value) 3.300*0.00024414*(value)   // converts adc value to volt w.r.t 3.3v
#define NTCSPIKECOUNT 5
#define NTC_SENSOR_OFFSET 2
#endif /* SENSOR_TEMP_H_ */
