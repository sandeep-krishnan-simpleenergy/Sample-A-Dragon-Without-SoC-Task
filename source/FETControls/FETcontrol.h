/*
 * FETcontrol.h
 *
 *  Created on: 20-Dec-2022
 *      Author: electricals
 */

#ifndef FETCONTROLS_FETCONTROL_H_
#define FETCONTROLS_FETCONTROL_H_


//typedef struct ADCVoltAndTemp
//{
//	float adcCtrlBattVolt;
//
//
//	}
#define VOLTSENSE_R1 1000  //1MOhm
#define VOLTSENSE_R2 33     //33kohm
#define VOLTSENSE_R2_INV 0.030303f     //1/33kohm
#define ADC_CONVERSION     ((VOLTSENSE_R1+VOLTSENSE_R2)*VOLTSENSE_R2_INV) //0.031945
#define LOAD_VOLTAGE_THRESHOLD_V 1.0f           /*Changed from 50mV to 1V*/
#define LOAD_VOLTAGE_SPIKE_MAX_CNT 5U

//uint8_t Hw_version[8];
uint8_t dsg_fet_status();
uint8_t chg_fet_status();
void DischargeFETONOFF(uint8_t Input);
void ChargeFETONOFF(uint8_t Input);
float  read_pack_voltage();
float read_junction_voltage();
float  read_VbatNFuse_voltage();
float  read_VbatPPower_voltage();
float  read_VbatPControl_voltage();
void ReadHW_version();
float readLoadVoltage();
float Filter_LoadVoltage(float l_new_sample_f);
void LoadVoltageMedianFilter_Init(void);
extern uint8_t Hw_version[8];
extern uint8_t Hw_id,Rv_id;

volatile extern float VbatN_Pack;
volatile extern float l_raw_voltage_f;
volatile extern float VbatP_power;
extern uint16_t pack_underflowcounter;
extern uint8_t zero_count ;
extern uint8_t Hw_id,Rv_id;
//extern float g_raw_voltage_f;
//extern uint16_t grawpackvolt_overflow_counter;
//extern uint16_t gcanpackvolt_overflow_counter;
#endif /* FETCONTROLS_FETCONTROL_H_ */
