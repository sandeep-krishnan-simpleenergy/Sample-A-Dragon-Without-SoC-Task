/*
 * INA237.C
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
  *******************************************************************************/
#include "current.h"
#include "i2c_bus.h"
#include "state_machine.h"
#include "flash_manager.h"
#include "SOC_EKF.h"
#include "main.h"

#define CUR_FACTOR 1.011f
#define INA237_ADDR 0x40
#define VBUS_CAL 3.125
#define CURRENT_CAL -0.010681152
#define TEMP_CAL 125
#define VSHUNT_CAL 1.25
//I2C_HandleTypeDef hi2c2;     L552RE

/*
 *       SHUNT_CAL = 819.2 x 10^6 x CURRENT_LSB x RSHUNT x 4         -----(1)

			where
		• 819.2 x 106   is an internal fixed value used to ensure scaling is maintained properly.
		• the value of SHUNT_CAL must be multiplied by 4 for ADCRANGE = 1.

		 	Current_LSB = Maximum Expected Current/2^15
 *
 *
 *
 */
float offset_current;
float Raw_Current;

typedef struct
{ float  Error_current_pt1;
  float  Error_current_pt2;
  float  Error_current_pt3;
  float  Error_current_pt4;
  float	 Error_current_pt5;
  float  Error_current_pt6;
  float  Error_current_pt7;
  float  Error_current_pt8;

}calibration_discharing;

typedef struct
{ float  Error_current_pt1;
  float  Error_current_pt2;
  float  Error_current_pt3;
  float  Error_current_pt4;
  float Error_current_pt5;

}calibration_charging;


_Bool cal_flag;
//INA_Registers_Typdef *ina273;
//extern float BMSTestvalue;
/*
 * select shunt resistor
 * config the device
 * shunt calib regist
 * fault threshold
 * calculate desired value
 *
 */

// these are different purpose i2c comm cant be converted to smbus
/*
 * @param cmd
 * @param data to be written
 */
extern volatile uint8_t count;

int write_ina273(uint8_t cmd,uint16_t data)
{
	uint8_t tm[3];

	tm[0]=cmd;
	tm[1]=(uint8_t)(data>>8); //most significant byte first
	tm[2]=(uint8_t )data;

	ina_i2c_write(tm, 3);

	return 0;
}
int data;

	uint8_t buffer[2];
int read_ina273(uint8_t cmd)
{

	ina_i2c_write8(cmd, 1);
	ina_i2c_read(buffer, 2);

	data=(uint16_t)(buffer[1]+(buffer[0]<<8));
	return data;

}


void INA237_init(INA_Registers_Typdef *ina273)
{
	ina273->Inacfg.Reg_addrs=0x0;
	ina273->Inacfg.size=0x2;
	ina273->Inacfg.INA_Config_union.data=0x40;

	//ina273->adccfg={0x1,2U,0xB904}; //0XB904
	ina273->adccfg.Reg_addrs=0x1;
	ina273->adccfg.size=0x2;
	ina273->adccfg.INA_AdcConfig_union.data=0xFB6B;

	//ina273->sntcal={0x2,2U,0x0032};
	ina273->sntcal.Reg_addrs=0x2;
	ina273->sntcal.size=0x2;
	ina273->sntcal.INA_Shuntcal_union.data=0x87A;//0xDAC;             // 0x7d0@200A  0xdac@350

	//// threshold
	//ina273->sov={0xc,2U,0x7fff};
	ina273->sov.Reg_addrs=0xc;
	ina273->sov.size=0x2;
	ina273->sov.data=0x7fff;

	//ina273->suv={0xd,2U,0x8000};

	ina273->suv.Reg_addrs=0xd;
	ina273->suv.size=0x2;
	ina273->suv.data=0x8000;

	//ina273->bov={0xE,2U,0x7fff};

	ina273->bov.Reg_addrs=0xe;
	ina273->bov.size=0x2;
	ina273->bov.INA_Bus_OV_union.data=0x7fff;

	//ina273->buv={0xF,2U,0x0000};

	ina273->buv.Reg_addrs=0xf;
	ina273->buv.size=0x2;
	ina273->buv.INA_Power_union.data=0x0000;

	//ina273->Vbus={0x5,2U,0x0};

	ina273->Vbus.Reg_addrs=0x5;
	ina273->Vbus.size=0x2;
	ina273->Vbus.data=0x0;

	//ina273->dtemp={0x6,2U,0x0};

	ina273->dtemp.Reg_addrs=0x6;
	ina273->dtemp.size=0x2;
	ina273->dtemp.INA_Dietemp_union.data=0x0;

	//ina273->ina_current={0x7,2U,0x0};

	ina273->ina_current.Reg_addrs=0x7;
	ina273->ina_current.size=0x2;
	ina273->ina_current.data=0x0;


	write_ina273(ina273->Inacfg.Reg_addrs,ina273->Inacfg.INA_Config_union.data);
	write_ina273(ina273->adccfg.Reg_addrs,ina273->adccfg.INA_AdcConfig_union.data);
	write_ina273(ina273->sntcal.Reg_addrs, ina273->sntcal.INA_Shuntcal_union.data);
	write_ina273(ina273->sov.Reg_addrs, ina273->sov.data);
	write_ina273(ina273->suv.Reg_addrs,ina273->suv.data);
	write_ina273(ina273->suv.Reg_addrs, ina273->suv.data);
	write_ina273(ina273->bov.Reg_addrs,ina273->bov.INA_Bus_OV_union.data);
	write_ina273(ina273->buv.Reg_addrs,ina273->buv.INA_Power_union.data);

	int data[12];

	data[0]=read_ina273(ina273->Inacfg.Reg_addrs);
	data[1]=read_ina273(ina273->adccfg.Reg_addrs);
	data[2]=read_ina273(ina273->sntcal.Reg_addrs);
	data[3]=read_ina273(ina273->bov.Reg_addrs);
	data[4]=read_ina273(ina273->buv.Reg_addrs);
	data[5]=read_ina273(ina273->sov.Reg_addrs);
	data[6]=read_ina273(ina273->suv.Reg_addrs);
	data[7]=read_ina273(ina273->PwrLimit.Reg_addrs);
	data[8]=read_ina273(ina273->Tlimit.Reg_addrs);
	data[9]=read_ina273(ina273->Mfr_id.Reg_addrs);
	data[10]=read_ina273(ina273->ina_current.Reg_addrs);
	data[11]=read_ina273(ina273->dtemp.Reg_addrs);

	 funcmap();
}

float tempcurrent;



void INA237_Current(INA_Registers_Typdef *ina273)
{
// store the current in sign
	int16_t current;

	current=read_ina273((uint8_t)0x07);//-offset_current;
//	if(current>=0x8000)
//	{
//		current=~(current)+1;
//	}
//	DataFlashValues.Calibfactors.Calib_Discharge.offset=0;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7=10000u;
//	DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8=10000u;


	osMutexAcquire(can_mutexHandle, 10);

	Raw_Current = (CURRENT_CAL*(float)current);

	//Raw_Current = tempcurrent;
	ina273->ina_current.data = Raw_Current - DataFlashValues.Calibfactors.Calib_Discharge.offset;
	//ina273->ina_current.data =tempcurrent;
	if(systemState.CurrentState!=state_CALIBRATION)
	{

				if((ina273->ina_current.data>=1.6000f)&&(ina273->ina_current.data<3.2000f))
		        {
					ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2/10000.0f);
		        }
				else if((ina273->ina_current.data>=3.2000f)&&(ina273->ina_current.data<7.2000f))
				 {
				     ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3/10000.0f);
				 }
				else if((ina273->ina_current.data>=7.2000f))
				{
				    ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4/10000.0f);
				}
		       else if((ina273->ina_current.data>=-1.6000)&&(ina273->ina_current.data<1.6000f))
		        {
		             ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1/10000.0f);
		        }
		       else if((ina273->ina_current.data<-1.6000f)&&(ina273->ina_current.data>-3.2000f))
		        {
		             ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2/10000.0f);
		        }
		       else if((ina273->ina_current.data<=-3.2000f)&&(ina273->ina_current.data>-7.2000f))
		        {
		             ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3/10000.0f);
		        }
		        else if((ina273->ina_current.data<=-7.2000f)&&(ina273->ina_current.data>-15))
		        {
		            ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4/10000.0f);
		        }

		        else if((ina273->ina_current.data<=-15)&&(ina273->ina_current.data>-60))
		        {
		            ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5/10000.0f);
		        }
		       else if((ina273->ina_current.data<=-60)&&(ina273->ina_current.data>-115))
		           {
		            ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6/10000.0f);
		           }
		       else if((ina273->ina_current.data<=-115)&&(ina273->ina_current.data>-165))
		           {
		            ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7/10000.0f);
		           }
		       else if((ina273->ina_current.data<=-165)&&(ina273->ina_current.data>-220))
		          {
		           ina273->ina_current.data=ina273->ina_current.data*((float)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8/10000.0f);
		          }

//	rtCell_current = (ina273->ina_current.data);
	}
	osMutexRelease(can_mutexHandle);
}

void INA237_Voltage(INA_Registers_Typdef *ina273)
{
	uint16_t voltage;
	voltage=read_ina273(ina273->Vbus.Reg_addrs);

	if(voltage>=0x8000)
	{
		voltage=~(voltage)+1;
	}

	osMutexAcquire(can_mutexHandle, 10);
	ina273->Vbus.data = VBUS_CAL*(voltage);
	osMutexRelease(can_mutexHandle);

}

void INA237_Power(INA_Registers_Typdef *a)
{


}
void INA237_Temp(INA_Registers_Typdef *a)
{
	uint16_t tmp;
	tmp=read_ina273(a->dtemp.Reg_addrs)>>4;

	if(tmp>=0x800)
	{
		tmp=~(tmp)+1;
	}
	a->dtemp.INA_Dietemp_union.data=TEMP_CAL*(tmp);

}
void INA237_Shunt(INA_Registers_Typdef *a)
{
	uint16_t tmp;
	tmp=read_ina273(a->vshunt.Reg_addrs);

	if(tmp>=0x800)
	{
		tmp=~(tmp)+1;
	}
	a->vshunt.data=(double)VSHUNT_CAL*(tmp);

}

/*
 * current sensor API mapping
 */
void (*i2c_wrt8)(uint8_t Data, uint8_t Size);
void (*i2c_wrt)(uint8_t *Data, uint8_t Size);
void (*i2c_rd)(uint8_t *pData, uint8_t Size);
void funcmap()
{
	i2c_wrt8=ina_i2c_write8;
	i2c_wrt=ina_i2c_write;
	i2c_rd=ina_i2c_read;
}
