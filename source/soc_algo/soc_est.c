/*
 * soc_est.c
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */
#if 0
#include "soc_est.h"

#include "bms_protection.h"
#include "current.h"
#include "cmsis_os.h"


SOC_Info_UN_Typedef SOC_Info_Un;
Kwh_Info_UnType Kwh_Info_Un;


float CellVoltLookUp[101]=
       {4.128,4.0466,4.0236,4.0091,3.9989,3.9914,3.9856,3.9809,3.9769,3.9731,
		3.9694,3.9656,3.9615,3.9571,3.9521,3.9464,3.9398,3.9322,3.9236,3.9139,
		3.9036,3.8926,3.8814,3.87,3.8588,3.8477,3.8373,3.8304,3.8182,3.8093,
		3.8011,3.7931,3.7854,3.7779,3.7703,3.7627,3.7549,3.7469,3.7387,3.7303,
		3.7216,	3.7127,3.7127,3.7038,3.6944,3.6851	,3.6756	,	3.6661,3.6466,3.6367,
		3.6268,3.6168,	3.6068,	3.5969,	3.5871,	3.5775,3.568	,3.5586	,3.5495	,3.5404,
		3.5316,3.5228,3.5142	,3.5057	,3.4973	,3.489	,3.4807,3.4724,3.4641	,3.4558	,
		3.4473,	3.4386,	3.4296,	3.420,3.4112	,3.4018	,	3.3919,3.3817	,	3.3706,3.3586,
		3.3448,3.3294	,3.3127	,	3.2946,	3.2748,	3.253,	3.229,	3.2027,	3.1743,3.1443,
		3.1132	,3.0816	,3.0491	,3.0149,2.9773	,2.935	,2.8851	,2.8253	,2.7496,2.6464,2.5002
};


float CellAhLookUp[101]=
{4.9789,4.9294,4.8793,4.8296,4.7799,4.7302,4.6802,4.6304,4.5806,4.5308,
		4.4811,4.4314,4.3818,4.3318,4.2822,4.2323,4.1826,4.1328,4.0829,4.0331,
		3.9833,3.9333,3.8837,3.8341,3.7843,3.7341,3.6844,3.6499,3.5852,3.5351,
		3.4857,3.4357,3.3860,3.3360,3.2861,3.2366,3.1868,3.1366,3.0869,3.0371,
		2.9873, 2.9376, 2.9376, 2.8881,2.8380, 2.7883, 2.7383, 2.6886,2.5893,2.5391,
		2.4895, 2.4400,	2.3898,2.3404,	2.2902,	2.2407,	2.1910,2.1409	,2.0913	,2.0412	,
		1.9917,	1.9417,	1.8923,1.8425,1.7926,1.7429	,1.6929,1.6429,	1.5932,1.5433,
		1.4938,1.4441,1.3939,1.3443	,1.2945	,1.2448,1.1949,	1.1454,1.0953	,1.0458,
		0.9957,0.9459,0.8960,0.8462,0.7969, 0.7470	,0.6972	,	0.6474,	0.5977,0.4979,
		0.4979,0.4481,0.3983,0.3486	,0.2986	,0.2491	,0.1992	,	0.1494,0.0996,0.0497,0.0001
};

//timer counters
uint8_t Sec_Counter,Min_Counter;

//test variables
float Cellvoltagemax,Cellvoltagemin;
float Currentval,Packvoltage;

//functions
static float interpolation(float x,float x1,float x2,float y1,float  y2)
{
	float y;
	y = y1+(((x-x1)*(y2-y1))/(x2-x1));
	return y;
}

float Get_MaxCellVolt()
{
	float maxvolt;
	maxvolt = cell_volt[0];
	uint8_t i;
	for(i=1;i<14;i++)
	{
		if(cell_volt[i]>maxvolt)
		{
			maxvolt=cell_volt[i];
		}
	}
    return maxvolt;
}


float Get_MinCellVolt()
{
	float minvolt;
	uint8_t i;

		minvolt = cell_volt[0];
		for(i=1;i<14;i++)
		{
			if(cell_volt[i]<minvolt)
			{
				minvolt=cell_volt[i];
			}
		}
	    return minvolt;

}

float Get_VoltageValue()
{
	return sumofcellvolt;
}

float Get_CurrentValue()
{

	float current_p = ina.ina_current.data;
    return current_p;

}

void Get_values()
{
	Cellvoltagemax=Get_MaxCellVolt();
	Cellvoltagemin = Get_MinCellVolt();
	Currentval = Get_CurrentValue();
	Packvoltage = Get_VoltageValue();
}

void SOC_init(void)  // To be called at initial program
{
    uint64_t *SOCInfo_Ptr;
    uint64_t *KwhInfo_Ptr;
    SOCInfo_Ptr = (uint64_t *)SOCINFO_ADDRESS;
    SOC_Info_Un.SOC_Flash = *SOCInfo_Ptr;

    if(SOC_Info_Un.SOC_Struct.As_InitStatus==0xff)
    {
    	SOC_Info_Un.SOC_Struct.Ah = 0;
    	SOC_Info_Un.SOC_Struct.As_InitStatus = 0;
    	SOC_Info_Un.SOC_Struct.SOC = 0;
    	SOC_Info_Un.SOC_Struct.SOC_init =0;
    }
    KwhInfo_Ptr = (uint64_t *)KWHINFO_ADDRESS;
    Kwh_Info_Un.Kwh_Flash[0] = KwhInfo_Ptr[0];
    Kwh_Info_Un.Kwh_Flash[1] = KwhInfo_Ptr[1];

    if(Kwh_Info_Un.Kwh_Struct.KwhStatus!=1u)
    {
    	Kwh_Info_Un.Kwh_Struct.Charge_Kwh = 0;
    	Kwh_Info_Un.Kwh_Struct.Discharge_Kwh = 0;
    }

}

void Ah_Initial_estimation(void)
{
	uint8_t P_SOC;
	float Cell_Ah;
	float Cell_Volt;
	uint8_t i;

	Cell_Volt = Get_MaxCellVolt();

	for(i=0;i<100;i++)
	{
		if(Cell_Volt<CellVoltLookUp[i]&&Cell_Volt>=CellVoltLookUp[i+1])
		{
			Cell_Ah = interpolation(Cell_Volt, CellVoltLookUp[i], CellVoltLookUp[i+1],  CellAhLookUp[i], CellAhLookUp[i+1]);
			P_SOC = ((Cell_Ah*14.0f*DOD)/TOTAL_CAPACITY)*100;
			break;
		}
		else if(Cell_Volt>CellVoltLookUp[0])
		{
			P_SOC = 100;
			break;
		}
		else if(Cell_Volt<CellVoltLookUp[100])
		{
			P_SOC = 0;
			break;
		}
	}

	SOC_Info_Un.SOC_Struct.SOC_init = P_SOC;
	SOC_Info_Un.SOC_Struct.As_InitStatus =1;
}

float Get_SOH(void)
{
#ifdef SOH_DUMMY
    return SOH_DUMMY;
#else

    //real SOH calculated value

#endif
}


void Ah_ColoumCounting(void)
{
    float Current_Value;
    Current_Value = Get_CurrentValue();
   SOC_Info_Un.SOC_Struct.Ah = SOC_Info_Un.SOC_Struct.Ah + ((Current_Value)*0.25f*0.0002777f);
}

void SOC_Re_Calibrate(void)
{
    float Max_CellVoltage,Min_CellVoltage;
    Max_CellVoltage = Cellvoltagemax;
    Min_CellVoltage = Cellvoltagemin;

    if(Min_CellVoltage<=CALIB_MIN_CELLVOLT)
    {
        SOC_Info_Un.SOC_Struct.Ah = 0;
        SOC_Info_Un.SOC_Struct.SOC = 0;
        SOC_Info_Un.SOC_Struct.SOC_init = 0;
    }
    else if(Max_CellVoltage>=CALIB_MAX_CELLVOLT)
    {
        SOC_Info_Un.SOC_Struct.Ah = 0;
        SOC_Info_Un.SOC_Struct.SOC = 100;
        SOC_Info_Un.SOC_Struct.SOC_init = 100;
    }
}



uint16_t FindSector(uint32_t Adress)
{

  uint16_t Sector = ((Adress - 0x08000000)/0x1000);
  return Sector;

}



void Flash_Erase(uint32_t Adress,uint32_t Length)
{

  FLASH_EraseInitTypeDef F_Erase_Config;
  uint32_t Page_Error;
  HAL_FLASH_Unlock();
  uint32_t Start_Adress = Adress;
  uint32_t End_adress = Adress+Length;
  uint16_t Start_Sector = FindSector(Start_Adress);
  uint16_t End_Sector = FindSector(End_adress);
  uint16_t Nb_Sector = End_Sector - Start_Sector+1;

  F_Erase_Config.Banks = FLASH_BANK_1;
  F_Erase_Config.NbPages = Nb_Sector;
  F_Erase_Config.Page =Start_Sector;
  F_Erase_Config.TypeErase = FLASH_TYPEERASE_PAGES;

  if(HAL_FLASHEx_Erase(&F_Erase_Config, &Page_Error)!=HAL_OK)
  {

  }

  HAL_FLASH_Lock();

}



void Write_Flash(uint64_t *Data,uint32_t Address,uint32_t Length)
{
  uint8_t i;

  HAL_FLASH_Unlock();

  for(i=0;i<Length;i++)
  {
    HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address+i*8, (uint64_t)Data[i]);
  }

  HAL_FLASH_Lock();

}

//void Save_Data(void)
//{
//	Kwh_Info_Un.Kwh_Struct.KwhStatus = 1;
//	Flash_Erase(SOCINFO_ADDRESS,1);
//	Write_Flash(&SOC_Info_Un.SOC_Flash,SOCINFO_ADDRESS,1);
//	//Flash_Erase(KWHINFO_ADDRESS,1);
//	Write_Flash(Kwh_Info_Un.Kwh_Flash,KWHINFO_ADDRESS,3);
//}

void SOC_Calculation(void)
{
    float P_SOH;
    P_SOH = Get_SOH();
    SOC_Info_Un.SOC_Struct.SOC =  SOC_Info_Un.SOC_Struct.SOC_init + (SOC_Info_Un.SOC_Struct.Ah/(DOD*TOTAL_CAPACITY*P_SOH))*100;

    if(SOC_Info_Un.SOC_Struct.SOC>100u)
    {
    	SOC_Info_Un.SOC_Struct.SOC = 100u;
    }
}


void KwH_Calculation(void)
{
	float BattVoltage,BattCurrent;
	BattCurrent = Currentval;
	BattVoltage = Packvoltage;

	if( BattCurrent < 0 )
	{
		Kwh_Info_Un.Kwh_Struct.Discharge_Kwh = Kwh_Info_Un.Kwh_Struct.Discharge_Kwh + ((BattCurrent*(-1.0f)*BattVoltage)*0.25f*0.0002777f);
	}
	else
	{
		Kwh_Info_Un.Kwh_Struct.Charge_Kwh = Kwh_Info_Un.Kwh_Struct.Charge_Kwh + ((BattCurrent*BattVoltage)*0.25f*0.0002777f);
	}
}


// Called every CYCLE_TIME_MS (check SOC.h)
void SOC_Calc_Task(void)
{
	  //  osMutexAcquire(myMutex02Handle, 10);
		Get_values();
		//osMutexRelease(myMutex02Handle);

		if(SOC_Info_Un.SOC_Struct.As_InitStatus!=1)
		{
		   Ah_Initial_estimation();  // OCV AH
		}
		else
		{
			Ah_ColoumCounting();
			SOC_Re_Calibrate();
			SOC_Calculation();
		}
		KwH_Calculation();
		Min_Counter++;
		if(Min_Counter>240)
		{
			Min_Counter=0;
			//Save_Data();
		}
}
#endif
#include "soc_est.h"
#include "bms_protection.h"
#include "current.h"
#include "cmsis_os.h"

extern osMutexId_t myMutex02Handle;
float ocv;
float dynamic_voltage;

//float CellVoltLookUp[101]=
//{4.128,4.0466,4.0236,4.0091,3.9989,3.9914,3.9856,3.9809,3.9769,3.9731,
//3.9694,3.9656,3.9615,3.9571,3.9521,3.9464,3.9398,3.9322,3.9236,3.9139,
//3.9036,3.8926,3.8814,3.87,3.8588,3.8477,3.8373,3.8304,3.8182,3.8093,
//3.8011,3.7931,3.7854,3.7779,3.7703,3.7627,3.7549,3.7469,3.7387,3.7303,
//3.7216,	3.7127,3.7127,3.7038,3.6944,3.6851	,3.6756	,	3.6661,3.6466,3.6367,
//3.6268,3.6168,	3.6068,	3.5969,	3.5871,	3.5775,3.568	,3.5586	,3.5495	,3.5404,
//3.5316,3.5228,3.5142	,3.5057	,3.4973	,3.489	,3.4807,3.4724,3.4641	,3.4558	,
//3.4473,	3.4386,	3.4296,	3.420,3.4112	,3.4018	,	3.3919,3.3817	,	3.3706,3.3586,
//3.3448,3.3294	,3.3127	,	3.2946,	3.2748,	3.253,	3.229,	3.2027,	3.1743,3.1443,
//3.1132	,3.0816	,3.0491	,3.0149,2.9773	,2.935	,2.8851	,2.8253	,2.7496,2.6464,2.5002
//
//};
//
//
//float CellAhLookUp[101]=
//{4.9789,4.9294,4.8793,4.8296,4.7799,4.7302,4.6802,4.6304,4.5806,4.5308,
//4.4811,4.4314,4.3818,4.3318,4.2822,4.2323,4.1826,4.1328,4.0829,4.0331,
//3.9833,3.9333,3.8837,3.8341,3.7843,3.7341,3.6844,3.6499,3.5852,3.5351,
//3.4857,3.4357,3.3860,3.3360,3.2861,3.2366,3.1868,3.1366,3.0869,3.0371,
//2.9873, 2.9376, 2.9376, 2.8881,2.8380, 2.7883, 2.7383, 2.6886,2.5893,2.5391,
//2.4895, 2.4400,	2.3898,2.3404,	2.2902,	2.2407,	2.1910,2.1409	,2.0913	,2.0412	,
//1.9917,	1.9417,	1.8923,1.8425,1.7926,1.7429	,1.6929,1.6429,	1.5932,1.5433,
//1.4938,1.4441,1.3939,1.3443	,1.2945	,1.2448,1.1949,	1.1454,1.0953	,1.0458,
//0.9957,0.9459,0.8960,0.8462,0.7969, 0.7470	,0.6972	,	0.6474,	0.5977,0.4979,
//0.4979,0.4481,0.3983,0.3486	,0.2986	,0.2491	,0.1992	,	0.1494,0.0996,0.0497,0.0001
//};

float CellVoltLookUp[]={
		4.18,4.1012,4.0783,4.0543,4.0071,3.9544,3.9122,3.8527,3.8085,3.7672,3.7240,3.6769,3.6183,3.5623,3.5161,3.4716,3.3986,3.3032,3.2027,3.0793,2.8287
};

float CellSocLookUp[]={
		100 , 95, 90, 85,80,75,70,65,60,55,50,45,40,35,30,25,20,15,10,5,0
};

float DCIR_CHG[]={23.8,25.9,25.2,25,25.4,26.4,26.6,32.3,42.3,70.5};

float DCIR_DSG[]={29.5,26.3,29.3,28.7,25.7,26.4,26.4,26.5,33.6,44.1};

uint8_t Cell_IR_LookUp[]={100 , 90, 80, 70, 60, 50, 40, 30, 20, 10, 0};

SOC_Info_UN_Typedef SOC_Info_Un;

Kwh_Info_UnType Kwh_Info_Un;

//timer counters

uint8_t Sec_Counter,Min_Counter;

//test variables

float Cellvoltagemax,Cellvoltagemin;
float Currentval,Packvoltage;

float SOC_Div;

float L_RecalibCounter,R_RecalibCounter;
uint8_t H_RecalibFlag,L_RecalibFlag;

//functions
//Convergence may be needs to implemented
// Parabolic equation starts from 3.1 V
// Based on Temperature - next version for ocv_lower_region

static float interpolation(float x,float x1,float x2,float y1,float  y2)
{
	float y;
	y = y1+(((x-x1)*(y2-y1))/(x2-x1));
	return y;
}
void  ocv_lower_region(float I, float soc)
{

   float DCIR;

   if (Cellvoltagemin <= 3.13)
    {
	   DCIR = interpolation(soc,0.0f,10.0f,70.5f,44.1f);
	   dynamic_voltage = ((I*DCIR*0.001)/PARALLEL_CELLS);
	   ocv = Cellvoltagemin - dynamic_voltage; // Dividing by number of cells in parallel
	   Cellvoltagemin = ocv;
    }
}



float Get_MaxCellVolt()
{
	float maxvolt;
	maxvolt = cell_volt[0];
	uint8_t i;
	for(i=1;i<14;i++)
	{
		if(cell_volt[i]>maxvolt)
		{
			maxvolt=cell_volt[i];
		}
	}
	return maxvolt;

}

float Get_MinCellVolt()
{
	float minvolt;
	uint8_t i;

	minvolt = cell_volt[0];
	for(i=1;i<14;i++)
	{
		if(cell_volt[i]<minvolt)
		{
			minvolt=cell_volt[i];
		}

	}

	return minvolt;
}

float Get_VoltageValue()
{
	return sumofcellvolt;
}

float Get_CurrentValue()
{
	float current_p = ina.ina_current.data;
	return current_p;
}

void Get_values()
{
	Cellvoltagemax=Get_MaxCellVolt();
	Cellvoltagemin = Get_MinCellVolt();
	Currentval = Get_CurrentValue();
	Packvoltage = Get_VoltageValue();
}

void SOC_init(void)  // To be called at initial program
{
	uint64_t *SOCInfo_Ptr;
	uint64_t *KwhInfo_Ptr;
	SOCInfo_Ptr = (uint64_t *)SOCINFO_ADDRESS;
	SOC_Info_Un.SOC_Flash = *SOCInfo_Ptr;

	if(SOC_Info_Un.SOC_Struct.As_InitStatus==0xff)
	{
		SOC_Info_Un.SOC_Struct.Ah = 0;
		SOC_Info_Un.SOC_Struct.As_InitStatus = 0;
		SOC_Info_Un.SOC_Struct.SOC = 0;
		SOC_Info_Un.SOC_Struct.SOC_init =0;
	}
	KwhInfo_Ptr = (uint64_t *)KWHINFO_ADDRESS;
	Kwh_Info_Un.Kwh_Flash[0] = KwhInfo_Ptr[0];
	Kwh_Info_Un.Kwh_Flash[1] = KwhInfo_Ptr[1];

	if(Kwh_Info_Un.Kwh_Struct.KwhStatus!=1u)
	{
		Kwh_Info_Un.Kwh_Struct.Charge_Kwh = 0;
		Kwh_Info_Un.Kwh_Struct.Discharge_Kwh = 0;
	}
}

void Ah_Initial_estimation(void)
{

	float P_SOC;
	float Cell_Ah;
	float Cell_Volt;
	uint8_t i;

	Cell_Volt = Get_MaxCellVolt();

	for(i=0;i<20;i++)
	{
		if(Cell_Volt<CellVoltLookUp[i]&&Cell_Volt>=CellVoltLookUp[i+1])
		{
			P_SOC = interpolation(Cell_Volt, CellVoltLookUp[i], CellVoltLookUp[i+1],  CellSocLookUp[i], CellSocLookUp[i+1]);
			//P_SOC = ((Cell_Ah*14.0f*DOD)/TOTAL_CAPACITY)*100.0f;
			break;
		}
		else if(Cell_Volt>CellVoltLookUp[0])
		{
			P_SOC = 100;
			break;
		}
		else if(Cell_Volt<CellVoltLookUp[100])
		{
			P_SOC = 0;
			break;
		}
	}

	SOC_Info_Un.SOC_Struct.SOC_init = (uint8_t)P_SOC;
	//   SOC_Info_Un.SOC_Struct.SOC_init = SOC_INIT_DUMMY; // test value
	SOC_Info_Un.SOC_Struct.As_InitStatus =1;
}

float Get_SOH(void)
{
#ifdef SOH_DUMMY
	return SOH_DUMMY;
#else

	//real SOH calculated value

#endif
}


void Ah_ColoumCounting(void)
{
	float Current_Value;
	Current_Value = Get_CurrentValue();
	SOC_Info_Un.SOC_Struct.Ah = SOC_Info_Un.SOC_Struct.Ah + ((Current_Value)*0.25f*0.0002777f);
}

void SOC_Re_Calibrate(void)
{
	float Max_CellVoltage,Min_CellVoltage;
	Max_CellVoltage = Cellvoltagemax;
	Min_CellVoltage = Cellvoltagemin;

	if(Min_CellVoltage<=CALIB_MIN_CELLVOLT)
	{

		if(L_RecalibCounter>8)
		{

			L_RecalibFlag = 1;

			SOC_Info_Un.SOC_Struct.Ah = 0;
			SOC_Info_Un.SOC_Struct.SOC = 0;
			SOC_Info_Un.SOC_Struct.SOC_init = 0;

		}
		else{
			L_RecalibCounter++;
		}

	}
	else if(Max_CellVoltage>=CALIB_MAX_CELLVOLT)
	{

		if(R_RecalibCounter>8)
		{
			H_RecalibFlag=1;

			SOC_Info_Un.SOC_Struct.Ah = 0;
			SOC_Info_Un.SOC_Struct.SOC = 100;
			SOC_Info_Un.SOC_Struct.SOC_init = 100;

		}
		else{
			R_RecalibCounter++;
		}
	}
	else
	{
		R_RecalibCounter=0;
		L_RecalibCounter=0;
	}

	//if(RecalibFlag==1)
	{
		if(Max_CellVoltage<4.17f&& H_RecalibFlag)
		{

			H_RecalibFlag=0;
		}


		if(Max_CellVoltage>2.98f && L_RecalibFlag)
		{

			L_RecalibFlag=0;
		}
	}
}


uint16_t FindSector(uint32_t Adress)
{

	uint16_t Sector = ((Adress - 0x08000000)/0x1000);
	return Sector;

}



void Flash_Erase(uint32_t Adress,uint32_t Length)
{

	FLASH_EraseInitTypeDef F_Erase_Config;
	uint32_t Page_Error;
	HAL_FLASH_Unlock();
	uint32_t Start_Adress = Adress;
	uint32_t End_adress = Adress+Length;
	uint16_t Start_Sector = FindSector(Start_Adress);
	uint16_t End_Sector = FindSector(End_adress);
	uint16_t Nb_Sector = End_Sector - Start_Sector+1;

	F_Erase_Config.Banks = FLASH_BANK_1;
	F_Erase_Config.NbPages = Nb_Sector;
	F_Erase_Config.Page =Start_Sector;
	F_Erase_Config.TypeErase = FLASH_TYPEERASE_PAGES;

	if(HAL_FLASHEx_Erase(&F_Erase_Config, &Page_Error)!=HAL_OK)
	{


	}

	HAL_FLASH_Lock();

}



void Write_Flash(uint64_t *Data,uint32_t Address,uint32_t Length)
{

	uint8_t i;

	HAL_FLASH_Unlock();

	for(i=0;i<Length;i++)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address+i*8, (uint64_t)Data[i]);
	}

	HAL_FLASH_Lock();

}

void Save_Data(void)
{
	Kwh_Info_Un.Kwh_Struct.KwhStatus = 1;
	Flash_Erase(SOCINFO_ADDRESS,1);
	Write_Flash(&SOC_Info_Un.SOC_Flash,SOCINFO_ADDRESS,1);
	//Flash_Erase(KWHINFO_ADDRESS,1);
	Write_Flash(Kwh_Info_Un.Kwh_Flash,KWHINFO_ADDRESS,3);
}

//void SOC_Calculation(void)
//{
//	float P_SOH;
//	P_SOH = Get_SOH();
//
//
//	SOC_Info_Un.SOC_Struct.SOC =  SOC_Info_Un.SOC_Struct.SOC_init + (SOC_Info_Un.SOC_Struct.Ah/(DOD*TOTAL_CAPACITY*P_SOH))*100;
//
//	    if((SOC_Info_Un.SOC_Struct.SOC>99u)&&(H_RecalibFlag!=1))
//	    {
//	    	SOC_Info_Un.SOC_Struct.SOC = 99;
//	    }
//	    if((SOC_Info_Un.SOC_Struct.SOC<1u)&&(L_RecalibFlag!=1))
//	      {
//	      	SOC_Info_Un.SOC_Struct.SOC =1;
//	      }
//}

void KwH_Calculation(void)
{
	float BattVoltage,BattCurrent;
	BattCurrent = Currentval;
	BattVoltage = Packvoltage;

	if(BattCurrent<0)
	{
		Kwh_Info_Un.Kwh_Struct.Discharge_Kwh = Kwh_Info_Un.Kwh_Struct.Discharge_Kwh + ((BattCurrent*(-1.0f)*BattVoltage)*0.25f*0.0002777f);  //1/3600
	}
	else
	{
		Kwh_Info_Un.Kwh_Struct.Charge_Kwh = Kwh_Info_Un.Kwh_Struct.Charge_Kwh + ((BattCurrent*BattVoltage)*0.25f*0.0002777f);   //1/3600
	}
}

// Called every CYCLE_TIME_MS (check SOC.h)
void SOC_Calc_Task(void)
{
	//  osMutexAcquire(myMutex02Handle, 10);
	Get_values();
//	ocv_lower_region(Get_CurrentValue(),(float)SOC_Info_Un.SOC_Struct.SOC);
	//osMutexRelease(myMutex02Handle);

	if(SOC_Info_Un.SOC_Struct.As_InitStatus!=1)
	{
		Ah_Initial_estimation();
	}
	else
	{
		Ah_ColoumCounting();
		//SOC_Calculation();
		SOC_Re_Calibrate();
	}
	KwH_Calculation();
	Min_Counter++;
	if(Min_Counter>240)
	{
		Min_Counter=0;
		//Save_Data();
	}
}



