/*
 * INA237.H
 *
 *  Created on: Dec 24, 2021
 *      Author: electricals
 */
/*
 ******************************************************************************
 * @file           : INA237.C
 * @brief          : INA237 current monitor driver
 * @version        : 3.5
 * @author         : K SHARON
 * @Organization   : Simple Energy Pvt Ltd
 * @Purpose        : SIMPLE ONE
 * @Type           : Confidential
 ******************************************************************************
 */
#ifndef CURRENT_H_
#define CURRENT_H_

#include "main.h"

typedef enum
{
	INA_Config_Reg_addrs,
	INA_AdcConfig_Reg_addrs ,
	INA_Shuntcal_Reg_addrs ,
	INA_VShunt_Reg_addrs =0x4,
	INA_Vbus_Reg_addrs ,
	INA_Dietemp_Reg_addrs,
	INA_Current_Reg_addrs,
	INA_Power_Reg_addrs ,
	INA_ALRT_Reg_addrs =0x0b,
	INA_Shunt_OV_Reg_addrs,
	INA_Shunt_UV_Reg_addrs ,
	INA_Bus_OV_Reg_addrs ,
	INA_Bus_UV_Reg_addrs ,
	INA_Temp_Limit_Reg_addrs=0x10 ,
	INA_PWR_Limit_Reg_addrs ,
	INA_MFR_ID_Reg_addrs=0x3e

}Reg_addrs;

/*
 * configuration register
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint8_t reserve1 :4;
			uint8_t ADCRange :1;
			uint8_t reserve2 :1;
			uint8_t Convdly :8;
			uint8_t reserve3 :1;
			uint8_t Reset:1;
		}INA_Config_datafield;
		uint16_t data;

	}INA_Config_union;


}INA_Config_typedef;

/*
 * adc configuration register
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint8_t AVG :3;
			uint8_t VTCT :3;
			uint8_t VSHCT :3;
			uint8_t VBUSCT :3;
			uint8_t MODE:4;
		}INA_AdcConfig_datafield;
		uint16_t data;

	}INA_AdcConfig_union;


}INA_AdcConfig_Typedef;

/*
 * shunt calibration
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct{
			uint16_t Shunt_cal :15;
			uint8_t reserve :1;

		}INA_Shuntcal_datafield;
		uint16_t data;

	}INA_Shuntcal_union;


}INA_Shuntcal_Typedef;

/*
 * voltage of shunt resisters
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	double data;

}INA_VShunt_Typedef;

/*
 * voltage of bus
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	double  data;

}INA_Vbus_Typedef;

/*
 * die temperature
 *
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint8_t reserve :4;
			uint16_t Dtemp :12;


		}INA_Dietemp_datafield;
		double data;

	}INA_Dietemp_union;


}INA_DieTemp_Typedef;

/*
 *  current register
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	float data;

}INA_Current_Typedef;

/*
 * power register
 *
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	uint32_t data :8;

}INA_Power_Typedef;

/*
 * alert register
 *
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{

			uint8_t Memstat:1;  // crc error
			uint8_t Cnvrf :1;    // conv is completed
			uint8_t Pol :1;      //
			uint8_t BusUl :1;
			uint8_t BusOl :1;
			uint8_t ShntUl :1;
			uint8_t ShntOl :1;
			uint8_t TempOl :1;
			uint8_t reserve1 :1;
			uint8_t MathOF :1;
			uint8_t reserve2 :2;
			uint8_t APol :1;
			uint8_t  SlowAlert:1;


		}INA_ALRT_datafield;
		uint16_t data;

	}INA_ALRT_union;


}INA_ALRT_Typedef;

/*
 * shunt over voltage
 *
 */

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	uint16_t data;

}INA_Shunt_OV_Typedef;

typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	uint16_t data;

}INA_Shunt_UV_Typedef;


/*
 * bus under voltage
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint16_t BUVL :15;
			uint8_t reserve :1;

		}INA_Power_datafield;
		uint16_t data;

	}INA_Power_union;


}INA_Bus_UV_Typedef;

/*
 * bus over voltage
 *
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint16_t BOVL :15;
			uint8_t reserve :1;

		}INA_Bus_OV_datafield;
		uint16_t data;

	}INA_Bus_OV_union;


}INA_Bus_OV_Typedef;

/*
 * temperature limit
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	union
	{
		struct
		{
			uint8_t reserve :4;
			uint16_t TOL : 12;

		}INA_Temp_Limit_datafield;
		uint16_t data;

	}INA_Temp_Limit_union;


}INA_Temp_Limit_Typedef;

/*
 * power
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	uint16_t data;

}INA_PWR_Limit_Typedef;

/*
 *
 * manufacture id
 */
typedef struct
{
	uint8_t  Reg_addrs;
	uint8_t  size;
	uint16_t data;

}INA_MFR_ID_Typedef;

typedef struct
{
	INA_Config_typedef Inacfg;
	INA_AdcConfig_Typedef adccfg;
	INA_Shuntcal_Typedef sntcal;
	INA_VShunt_Typedef vshunt;
	INA_Vbus_Typedef Vbus;
	INA_DieTemp_Typedef dtemp;
	INA_Current_Typedef ina_current;
	INA_Power_Typedef Ina_Power;
	INA_ALRT_Typedef ina_alrt;
	INA_Shunt_OV_Typedef sov;
	INA_Shunt_UV_Typedef suv;
	INA_Bus_OV_Typedef bov;
	INA_Bus_UV_Typedef buv;
	INA_Temp_Limit_Typedef  Tlimit;
	INA_PWR_Limit_Typedef PwrLimit;
	INA_MFR_ID_Typedef Mfr_id;

}INA_Registers_Typdef;
extern INA_Registers_Typdef ina;

void INA237_init(INA_Registers_Typdef *);
void INA237_Current(INA_Registers_Typdef *);
void INA237_Voltage(INA_Registers_Typdef *);
void INA237_Power(INA_Registers_Typdef *);
void INA237_Temp(INA_Registers_Typdef *);
void INA237_Shunt(INA_Registers_Typdef *a);
extern void (*i2c_wrt8)(uint8_t Data, uint8_t Size);
extern void (*i2c_wrt)(uint8_t *Data, uint8_t Size);
extern void (*i2c_rd)(uint8_t *pData, uint8_t Size);
int  write_ina273(uint8_t cmd,uint16_t data);
int read_ina273(uint8_t cmd);
extern float Raw_Current;


void funcmap();


#endif /* INC_INA237_H_ */
