/*
 * companion.c
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */


/*
 * companion.c
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */


#include "main.h"
#include "companion.h"
#include "../sm_bus/smbus.h"
#include "stdlib.h"
#include "state_machine.h"
#include "api_medianFilter.h"


volatile uint8_t raw_cell_voltages[NUM_CELLS][2]= {0U};


volatile uint8_t raw_bat_voltage_U8[3]={0U};

uint16_t filtered_bat_voltage_U16=0U;

//volatile uint8_t mask_count_cell[NUM_CELLS] = {0U};
//volatile uint16_t prev_median_cell_U16[NUM_CELLS] = {0U};

static uint16_t prev_bat_volt_U16 = 0U;
static uint8_t spike_counter_bat = 0U;



volatile uint16_t gFilteredCellVoltage_u16a[NUM_CELLS];

static uint16_t gPrevSpikeFilteredVolt_u16a[NUM_CELLS]={0};
//static uint8_t  gFilterInitialized_u8a[NUM_CELLS]={0};

static uint8_t  gSpikeCounter_u8a[NUM_CELLS]={0};
s_medianFilterHandle gMedianCellVoltage_s[NUM_CELLS]={0};
uint8_t gStableCellVoltage_u8 = 0;




 uint8_t	SafetyAlert[8];
 uint8_t	SafetyStatus[8];
 uint8_t	PFAlert[8] ;
 uint8_t	PFStatus[8];
 uint8_t	OperationStatus[8];
 uint8_t	ChargingStatus[8];
 uint8_t	GaugingStatus[8];
 uint8_t	ManufacturingStatus[8];
 uint8_t	AFEStatus[8];

 volatile uint8_t DAstatus2[19];
 volatile uint8_t Temperature[3];
 // uint8_t _Voltage[3];
volatile uint8_t		Current[3];
 uint8_t		AverageCurrent[3];
 uint8_t		MaxError[3] ;
 uint8_t		RelativeStateOfCharge[3];
 uint8_t		AbsoluteStateOfCharge[3];
 uint8_t		RemainingCapacity[3];
 uint8_t		FullChargeCapacity[3];
 uint8_t		RunTimeToEmpty[3];
 uint8_t		AverageTimeToEmpty[3];
 uint8_t		AverageTimeToFull[3];
 uint8_t		ChargingCurrent[3];
 uint8_t		ChargingVoltage[3] ;
 uint8_t		BatteryStatus[3];
 uint8_t		CycleCount[3];
 uint8_t		StateOfHealth[3] ;

 /*uint8_t     Cell_Voltage1[3];
 uint8_t     Cell_Voltage2[3];
 uint8_t     Cell_Voltage3[3];
 uint8_t     Cell_Voltage4[3];
 uint8_t     Cell_Voltage5[3];
 uint8_t     Cell_Voltage6[3];
 uint8_t     Cell_Voltage7[3];
 uint8_t     Cell_Voltage8[3];
 uint8_t     Cell_Voltage9[3];
 uint8_t     Cell_Voltage10[3];
 uint8_t     Cell_Voltage11[3];
 uint8_t     Cell_Voltage12[3];
 uint8_t     Cell_Voltage13[3];
 uint8_t     Cell_Voltage14[3];*/

union union_battery_status union_battery_status ;
  union union_safety_status union_safety_status;
  union union_safety_alert union_safety_alert;
  union union_operation_status union_operation_status;
  union union_charging_status union_charging_status;
  union union_gauging_status union_gauging_status;
  union union_manufacturing_status  union_manufacturing_status ;


void union_mac_data()
{
	union_battery_status.battery_status_data=*((uint16_t *)BatteryStatus);  //cool typecasting
	union_charging_status.charging_status_data=(uint16_t)((ChargingStatus[3]<<8)+(ChargingStatus[4]));
	union_gauging_status.gauging_status_data=(uint16_t)((GaugingStatus[3]<<7)+(GaugingStatus[4])) ;
	union_manufacturing_status.manufacturing_status_data=(uint16_t)((ManufacturingStatus[4]<<7)+(ManufacturingStatus[3]));
	union_operation_status.operation_status_data=(uint32_t)((OperationStatus[6]<<24)+(OperationStatus[5]<<16)+(OperationStatus[4]<<8)+OperationStatus[3]);
	union_safety_status.safety_status_data=(uint32_t)((SafetyStatus[6]<<23)+(SafetyStatus[5]<<15)+(SafetyStatus[4]<<7)+SafetyStatus[3]);
	union_safety_alert.safety_alert_data=(uint32_t)((SafetyAlert[6]<<23)+(SafetyAlert[5]<<15)+(SafetyAlert[4]<<7)+SafetyAlert[3]);
}


void GetMacValues()
{

//	MyMacReadStatus(0x50, SafetyAlert);
	MyMacReadStatus(0x51, SafetyStatus);
//	MyMacReadStatus(0x53, PFStatus);
	MyMacReadStatus(0x54, OperationStatus);
//	MyMacReadStatus(0x55, ChargingStatus);
//	MyMacReadStatus(0x56, GaugingStatus);
//	MyMacReadStatus(0x57, ManufacturingStatus);
	MyMacReadStatus(0x72, DAstatus2);
}


void GetSbsValues()

{


//  MySbsReadStatus(0x8,  Temperature);
	//MySbsReadStatus(0x9,  Voltage);
	MySbsReadStatus(0x9, raw_bat_voltage_U8);


	processBatVoltages(raw_bat_voltage_U8, &filtered_bat_voltage_U16);

	MySbsReadStatus(0x0A, Current);
//	MySbsReadStatus(0x0D, RelativeStateOfCharge);
//	MySbsReadStatus(0x0F, RemainingCapacity);
//	MySbsReadStatus(0x10, FullChargeCapacity);
//	MySbsReadStatus(0x12, AverageTimeToEmpty);
//	MySbsReadStatus(0x13, AverageTimeToFull);
//	MySbsReadStatus(0x14, ChargingCurrent);
//	MySbsReadStatus(0x15, ChargingVoltage);
//	MySbsReadStatus(0x16, BatteryStatus);

//325ms
//	MySbsReadStatus(0x32, Cell_Voltage14);
//	MySbsReadStatus(0x33, Cell_Voltage13);
//	MySbsReadStatus(0x34, Cell_Voltage12);
//	MySbsReadStatus(0x35, Cell_Voltage11);
//	MySbsReadStatus(0x36, Cell_Voltage10);
//	MySbsReadStatus(0x37, Cell_Voltage9);
//	MySbsReadStatus(0x38, Cell_Voltage8);
//	MySbsReadStatus(0x39, Cell_Voltage7);
//	MySbsReadStatus(0x3A, Cell_Voltage6);
//	MySbsReadStatus(0x3B, Cell_Voltage5);
//	MySbsReadStatus(0x3C, Cell_Voltage4);
//	MySbsReadStatus(0x3D, Cell_Voltage3);
//	MySbsReadStatus(0x3E, Cell_Voltage2);
//	MySbsReadStatus(0x3F, Cell_Voltage1);
//
		MySbsReadStatus(0x3F, raw_cell_voltages[1]);   // Cell 1
	    MySbsReadStatus(0x3E, raw_cell_voltages[2]);   // Cell 2
	    MySbsReadStatus(0x3D, raw_cell_voltages[3]);   // Cell 3
	    MySbsReadStatus(0x3C, raw_cell_voltages[4]);   // Cell 4
	    MySbsReadStatus(0x3B, raw_cell_voltages[5]);   // Cell 5
	    MySbsReadStatus(0x3A, raw_cell_voltages[6]);   // Cell 6
	    MySbsReadStatus(0x39, raw_cell_voltages[7]);   // Cell 7
	    MySbsReadStatus(0x38, raw_cell_voltages[8]);   // Cell 8
	    MySbsReadStatus(0x37, raw_cell_voltages[9]);   // Cell 9
	    MySbsReadStatus(0x36, raw_cell_voltages[10]);   // Cell 10
	    MySbsReadStatus(0x35, raw_cell_voltages[11]);  // Cell 11
	    MySbsReadStatus(0x34, raw_cell_voltages[12]);  // Cell 12
	    MySbsReadStatus(0x33, raw_cell_voltages[13]);  // Cell 13
	    MySbsReadStatus(0x32, raw_cell_voltages[14]);  // Cell 14

    //   processCellVoltages(raw_cell_voltages, filtered_cell_voltages_U16);
    FilterCellVoltage(raw_cell_voltages,NUM_CELLS);

      if(systemState.CurrentState != state_POWERON_SELFTEST && prechg_complete== PCHG_INIT_FLAG )
      {
    	  gStableCellVoltage_u8 = 1;
      }
}

void CellMedianFilter_Init(void)
{
    for(uint8_t cell = 1U; cell < NUM_CELLS; cell++)
    {
        (void)medianFilterInit_e(&gMedianCellVoltage_s[cell],
                                 MEDIAN_FILTER_MAX_WINDOW,   /* must be odd */
                                 E_MEDIAN_FILTER_UINT32);
    }
}


  void FilterCellVoltage(uint8_t (*aRawCellVoltages_u8p)[2],uint8_t aNumOfCells_u8)
  {
      uint32_t lCellVoltage_u32;
      uint16_t lCellVoltage_u16;
      int32_t  lDeviation_s32;
      u_medianValue lPutValue_u;
      u_medianValue lGetValue_u;


      for(uint8_t cell = 1U; cell < aNumOfCells_u8; cell++)
       {
          /*--------------------------------------------------
           * Convert raw bytes to voltage
           *--------------------------------------------------*/
          lCellVoltage_u32 =
              ((uint16_t)aRawCellVoltages_u8p[cell][0]) |
              ((uint16_t)aRawCellVoltages_u8p[cell][1] << 8U);

          /* Convert to 0.1mV resolution */
          lCellVoltage_u32 *= 10U;

          /* Saturation protection */
          if(lCellVoltage_u32 > UINT16_MAX)
          {
            lCellVoltage_u32 = UINT16_MAX;
          }

          lCellVoltage_u16 = (uint16_t)lCellVoltage_u32;

          /*--------------------------------------------------
           * Spike Filter
           *--------------------------------------------------*/
          if(gPrevSpikeFilteredVolt_u16a[cell]== 0U)
          {
        	  gPrevSpikeFilteredVolt_u16a[cell] = lCellVoltage_u16;
          }
          else
          {
              lDeviation_s32 =
                  (int32_t)lCellVoltage_u16 -
                  (int32_t)gPrevSpikeFilteredVolt_u16a[cell];

              if(abs(lDeviation_s32) > MAX_CELL_SPIKE_THRESHOLD)
              {
                  gSpikeCounter_u8a[cell]++;

                  if(gSpikeCounter_u8a[cell] > SPIKE_COUNTER)
                  {
                	  gPrevSpikeFilteredVolt_u16a[cell] =
                          lCellVoltage_u16;

                      gSpikeCounter_u8a[cell] = 0U;
                  }
                  else
                  {
                
                  }
              }
              else
              {
            	  gPrevSpikeFilteredVolt_u16a[cell] =
                      lCellVoltage_u16;
                  gSpikeCounter_u8a[cell] = 0U;
              }
          }

          /*--------------------------------------------------
           * Median Filter Buffer Update
           *--------------------------------------------------*/

          lPutValue_u.u32=gPrevSpikeFilteredVolt_u16a[cell];

          if(medianFilterPutAndGetMedian_e(&gMedianCellVoltage_s[cell],lPutValue_u,&lGetValue_u) != E_MEDIAN_FILTER_OK)
          {
              /* Handle error */
              lGetValue_u.u32 = gPrevSpikeFilteredVolt_u16a[cell];  /* Fallback to previous value */
          }

          gFilteredCellVoltage_u16a[cell]=lGetValue_u.u32;
        }
  }

void processBatVoltages(uint8_t raw_bat_voltage_U8[2], uint16_t *filtered_bat_voltage_U16)
{

    uint16_t l_current_bat_volt_U16 = 0U;
    int32_t  l_batdelta_S32         = 0;

    l_current_bat_volt_U16 = ((raw_bat_voltage_U8[1] << 8) | raw_bat_voltage_U8[0]);

    l_batdelta_S32 = (int32_t)l_current_bat_volt_U16 - (int32_t)prev_bat_volt_U16;

    if (prev_bat_volt_U16 == 0U)
    {
        prev_bat_volt_U16 = l_current_bat_volt_U16;
        spike_counter_bat = 0U;
    }
    else if (l_batdelta_S32 > BAT_SPIKE_THRESHOLD || l_batdelta_S32 < -((int32_t)BAT_SPIKE_THRESHOLD))
    {
        spike_counter_bat++;
        if( spike_counter_bat>MAX_SPIKE_COUNT)
          {
        	prev_bat_volt_U16= l_current_bat_volt_U16;
          }

    }
    else
    {
        spike_counter_bat = 0U;
        prev_bat_volt_U16 = l_current_bat_volt_U16;
    }

    if (prev_bat_volt_U16 == l_current_bat_volt_U16)
    {
        *filtered_bat_voltage_U16 = l_current_bat_volt_U16;
    }
    else
    {
        *filtered_bat_voltage_U16 = prev_bat_volt_U16;
    }
}





















