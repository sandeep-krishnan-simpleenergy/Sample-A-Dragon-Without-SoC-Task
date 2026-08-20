/*
 * soc_est.h
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */

#ifndef SOC_ALGO_SOC_EST_H_
#define SOC_ALGO_SOC_EST_H_

#include "stdint.h"


#define SOCINFO_ADDRESS 0x0803F000u

#define KWHINFO_ADDRESS 0x0803F010u



#define SOH_DUMMY 1.0f
#define SOC_INIT_DUMMY 15
#define AH_ADJ_FACTOR 0.903814095f

#define CYCLE_TIME_MS 1000 // mention cycle time in millisecond

#define CALIB_MIN_CELLVOLT 2.8f

#define CALIB_MAX_CELLVOLT 4.18f

#define TOTAL_CAPACITY 70.0f

#define DOD 0.90f

#define PARALLEL_CELLS 14.0f
typedef struct
{
    float Ah;
    uint8_t SOC;
    uint8_t SOC_init;
    uint8_t As_InitStatus;
}SOC_InfoTypedef;

typedef union
{
    SOC_InfoTypedef SOC_Struct;
    uint64_t SOC_Flash;
}SOC_Info_UN_Typedef;

typedef struct
{
    float Discharge_Kwh;
    float Charge_Kwh;
    uint8_t KwhStatus;
}Kwh_InfoTypedef;

typedef union
{
	Kwh_InfoTypedef Kwh_Struct;
    uint64_t Kwh_Flash[2];
}Kwh_Info_UnType;


void SOC_Calc_Task(void);
void SOC_init(void);

float Get_MinCellVolt(void);

extern SOC_Info_UN_Typedef SOC_Info_Un;
extern Kwh_Info_UnType Kwh_Info_Un;


#endif /* SOC_ALGO_SOC_EST_H_ */
