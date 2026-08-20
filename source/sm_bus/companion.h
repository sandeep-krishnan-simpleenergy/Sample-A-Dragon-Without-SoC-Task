/*
 * companion.h
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */

#ifndef SM_BUS_COMPANION_H_
#define SM_BUS_COMPANION_H_



#define NUM_CELLS (15U)  // Spike threshold in mV (adjust as needed)

#define CELL_SPIKE_THRESHOLD (500U)
#define BAT_SPIKE_THRESHOLD  (30U)
#define MAX_SPIKE_COUNT (1U)

#define SPIKE_COUNTER            (5U)
#define MAX_CELL_SPIKE_THRESHOLD (500U) /* 50mV @ 0.1mV resolution */


extern volatile uint8_t raw_cell_voltages[NUM_CELLS][2];


extern volatile uint16_t gFilteredCellVoltage_u16a[NUM_CELLS];
extern uint16_t  filtered_bat_voltage_U16;
extern uint8_t gStableCellVoltage_u8 ;

extern volatile uint8_t		Temperature[3];
extern volatile uint8_t		Voltage[3];
extern volatile uint8_t		Current[3];
extern  uint8_t		AverageCurrent[3];
extern  uint8_t		MaxError[3] ;
extern  uint8_t		RelativeStateOfCharge[3];
extern  uint8_t		AbsoluteStateOfCharge[3];
extern  uint8_t		RemainingCapacity[3];
extern  uint8_t		FullChargeCapacity[3];
extern  uint8_t		RunTimeToEmpty[3];
extern  uint8_t		AverageTimeToEmpty[3];
extern  uint8_t		AverageTimeToFull[3];
extern  uint8_t		ChargingCurrent[3];
extern  uint8_t		ChargingVoltage[3] ;
extern  uint8_t		BatteryStatus[3];
extern  uint8_t		CycleCount[3];
extern  uint8_t		StateOfHealth[3] ;

/*extern  uint8_t     Cell_Voltage1[3];
extern  uint8_t     Cell_Voltage2[3];
extern  uint8_t     Cell_Voltage3[3];
extern  uint8_t     Cell_Voltage4[3];
extern  uint8_t     Cell_Voltage5[3];
extern  uint8_t     Cell_Voltage6[3];
extern  uint8_t     Cell_Voltage7[3];
extern  uint8_t     Cell_Voltage8[3];
extern  uint8_t     Cell_Voltage9[3];
extern  uint8_t     Cell_Voltage10[3];
extern  uint8_t     Cell_Voltage11[3];
extern  uint8_t     Cell_Voltage12[3];
extern  uint8_t     Cell_Voltage13[3];
extern  uint8_t     Cell_Voltage14[3];*/

//extern uint8_t  charge_fet_temperature;
//extern uint8_t  dicharge_fet_temperature;
//extern uint8_t  cell_temp_1;
//extern uint8_t  cell_temp_1;
//extern uint8_t  cell_temp_1;
//extern uint8_t  cell_temp_1;

extern union union_battery_status union_battery_status ;
extern union union_safety_status union_safety_status;
extern union union_safety_alert union_safety_alert;
extern union union_operation_status union_operation_status;
extern union union_charging_status union_charging_status;
extern union union_gauging_status union_gauging_status;
extern union union_manufacturing_status  union_manufacturing_status ;

extern uint8_t	SafetyAlert[8];
extern uint8_t	SafetyStatus[8] ;
extern uint8_t	PFAlert[8] ;
extern uint8_t	PFStatus[8];
extern uint8_t	OperationStatus[8];
extern uint8_t	ChargingStatus[8];
extern uint8_t	GaugingStatus[8];
extern uint8_t	ManufacturingStatus[8];
extern uint8_t	AFEStatus[8];
extern volatile uint8_t  DAstatus2[19];


extern volatile uint8_t count;
/*
 * error smbus
 *
 */


/*enum
{
SMBus_failed =0,
CAN_failed,
slave_ack_failed,
bms_ok,

}err;*/



/*
 * smbus status
 */
 typedef struct status_t
{
	uint8_t var;
	 uint8_t state;
	uint8_t len;
	volatile uint8_t battery_swap:1;
	volatile uint8_t fetcmd:1;
	volatile uint8_t flag;
	uint8_t Error;


}status;





/*
 *
 */
 typedef struct sbscmd_t
{
	uint8_t cmd;
	uint8_t len; //length of the data
	uint8_t *data;
	struct sbscmd_t *next;
}sbscmd;
/*
 *
 */

typedef struct maccmd_t
{
	uint8_t cmd[4];
	uint8_t len;  //length of the data
	uint8_t *data;
	struct  maccmd_t *next;
}maccmd;
/*
 *
 */
 union union_battery_status
{
	struct struct_battery_status
	{
	// battery status
volatile	uint8_t Error_Code :4;
volatile		uint8_t full_discharged :1  ;
volatile		uint8_t full_charged : 1  ;
volatile		uint8_t discharging :1;
volatile		uint8_t Initialization :1;
volatile		uint8_t Remaining_time_Alarm :1;
volatile		uint8_t Reseved9 :1;
volatile		uint8_t Terminate_Discharge_Alarm:1;
volatile		uint8_t Overtemperature_Alarm :1;
volatile		uint8_t Reserved11 :1;
volatile		uint8_t Teminate_Charge_Alarm :1;
volatile		uint8_t Overcharged_Alarm :1;

	}high;
volatile		uint16_t battery_status_data;
};


union union_safety_status
{
	struct struct_safety_status
	{
		// safety status
		volatile			uint8_t Cell_Undervoltage : 1;
		volatile			uint8_t Cell_Overvoltage :1;
		volatile			uint8_t Overcurrent_Charge:1;
		volatile			uint8_t Overcurrent_Discharge:1;
		volatile			uint8_t OverloadDischarge :1;
		volatile			uint8_t Overload_Discharge_Latch :1;
		volatile			uint8_t Short_Circuit_Discharge:1 ;
		volatile			uint8_t Short_Circuit_Discharge_latch :1;
		volatile			uint8_t Overtemperature_Charge:1;
		volatile			uint8_t Overtemperature_Discharge :1;
		volatile			uint8_t Undertemperature_Charge :1;
		volatile			uint8_t Undertemperature_Discharge :1;
		volatile			uint8_t AFE_Alert :1;
		volatile			uint8_t Overtemperature_Fault :1;
		volatile			uint8_t Overcurrent_dicharge_Latch :1;
		volatile			uint8_t rsvd:1;
		volatile			uint8_t Precharge_Timeout :1;
		volatile			uint8_t resevd:1;
		volatile			uint8_t Charge_timeout : 1;
		volatile			uint8_t reserved7 :1;
		volatile			uint8_t Overcharge :1;
		volatile			uint16_t reserved8 :1;

	}struct_safety_status;
	volatile		uint32_t safety_status_data;
};

union union_safety_alert
{
	struct struct_safety_alert
	{
		// safety alert
		volatile			uint8_t Cell_Undervoltage : 1;
		volatile			uint8_t Cell_Overvoltage :1;
		volatile			uint8_t Overcurrent_Charge:1;
		volatile			uint8_t Overcurrent_Discharge:1;
		volatile			uint8_t OverloadDischarge :1;
		volatile			uint8_t Overload_Discharge_Latch :1;
		volatile			uint8_t Short_Circuit_Discharge:1 ;
		volatile		uint8_t Short_Circuit_Discharge_latch :1;
		volatile		uint8_t Overtemperature_Charge:1;
		volatile			uint8_t Overtemperature_Discharge :1;
		volatile			uint8_t Undertemperature_Charge :1;
		volatile			uint8_t Undertemperature_Discharge :1;
		volatile		uint8_t AFE_Alert :1;
		volatile		uint8_t Overtemperature_Fault :1;
		volatile		uint8_t Overcurrent_dicharge_Latch :1;
		volatile		uint8_t rsvd:1;
		volatile		uint8_t Precharge_Timeout :1;
		volatile			uint8_t resevd:1;
		volatile			uint8_t Charge_timeout : 1;
		volatile			uint8_t Overcharge :1;
		volatile			uint16_t reserved8 :1;

	}struct_safety_alert;

	volatile		uint32_t safety_alert_data;
};


union union_operation_status
{
	struct struct_operation_status
	{
		// operational status
volatile uint8_t System_Present  :1;
volatile uint8_t CHG_FET_Status :1 ;
volatile			uint8_t DSG_FET_Status :1;
volatile			uint8_t PCHG_FET_Status :1;
volatile			uint8_t HostFETControl :1;
volatile			uint8_t Safe_Pin :1;
volatile			uint8_t reserve :2;
volatile			uint8_t Security_Mode :2;
volatile			uint8_t Shutdown_via_low_pack_mode :1;
volatile			uint8_t Safety_mode :1;
volatile			uint8_t Permanent_failure :1;
volatile			uint8_t Discharging_Disable :1;
volatile			uint8_t Charging_Disable :1;
volatile			uint8_t SleepMode_cond_met :1;
volatile			uint8_t Shutdown_via_cmd :1;
volatile			uint8_t LED_Disp :1;
volatile			uint8_t Authentication :1;
volatile			uint8_t reserved:1;
volatile			uint8_t Callibration:1 ;
volatile			uint8_t Cal_OFFSET:1;
volatile			uint8_t XL :1;   //400 khz;
volatile			uint8_t SleepMode :1;
volatile			uint8_t INIT:1;
volatile			uint8_t reserved1:1;
volatile			uint8_t ADC_sleep:1;
volatile			uint8_t CC_sleep:1;
volatile			uint8_t Cell_Balancing :1;
volatile			uint8_t reserved2:2;
volatile			uint8_t KEYIN :1;

	}struct_operation_status;

	volatile		uint32_t operation_status_data;
};

union union_charging_status
{
	struct struct_charging_status
	{
		// charging status
		volatile	        uint8_t Undertemperature_Region:1;
		volatile	        uint8_t Low_Temperature_Region:1;
		volatile			uint8_t Standard_Temperature_Region:1;
		volatile			uint8_t High_Temperature_Region:1;
		volatile			uint8_t Overtemperature_Region:1;
		volatile			uint8_t reserve:3;
		volatile			uint8_t PCHG_mode:1;
		volatile			uint8_t FASTCHG_mode :1;
		volatile			uint8_t reserve3:2;
		volatile			uint8_t Charge_Inhibit:1;
		volatile		uint8_t Charge_Suspend:1;
		volatile		uint8_t reserved4 :1;
		volatile		uint8_t CHG_Termination :1;
	}struct_charging_status;

	volatile		uint16_t charging_status_data;

};


union union_gauging_status
{
	struct struct_gauging_status
	{
		//Gauging status

		volatile		uint8_t fully_discharged :1;
		volatile			uint8_t fully_charged :1;
		volatile			uint8_t terminate_discharge :1;
		volatile			uint8_t terminate_charge :1;
		volatile			uint8_t BAL_OK :1;  //possible or not
		volatile			uint8_t EDV0 :1;
		volatile			uint8_t Charging_off :1;
		volatile			uint8_t Condition_Flag :1;
		volatile			uint8_t Rest :1;
		volatile		uint8_t reserved4 :1;
		volatile			uint8_t FullChargeupdated:1;
		volatile			uint8_t reserved5 :2;
		volatile			uint8_t EDV1:1;
		volatile			uint8_t EDV2 :1;
		volatile			uint8_t DSG_learning :1;

	}struct_gauging_status;

	volatile		uint16_t gauging_status_data;

};



// Manufacturing status

union union_manufacturing_status
{
	struct struct_manufacturing_status
	{
		volatile			uint8_t PCHG_TEST :1;
		volatile			uint8_t CHG_TEST :1;
		volatile			uint8_t DSG_TEST :1;
		volatile			uint8_t reserved :1;
		volatile			uint8_t ALL_FET_Action :1;
		volatile			uint8_t LF_EN :1;
		volatile			uint8_t PF_EN :1;
		volatile			uint8_t Black_Box_recorder :1;
		volatile			uint8_t Safe_action :1;
		volatile			uint8_t Led_en:1;
		volatile			uint8_t reserved6 :2;
		volatile			uint8_t AFE_DD_test :1;
		volatile			uint8_t CB_TEST :1;
		volatile			uint8_t LT_TEST :1;
		volatile			uint8_t CAL_EN :1;
	}struct_manufacturing_status;

	volatile		uint16_t manufacturing_status_data;
};


/*
 * function pointers declaration
 */



  typedef   HAL_StatusTypeDef (*read_mac)(maccmd *);
  typedef   HAL_StatusTypeDef (*write_mac)(maccmd *);
  typedef	HAL_StatusTypeDef (*read_sbs)(sbscmd *);
  typedef	HAL_StatusTypeDef (*write_sbs)(sbscmd *);
  typedef	HAL_StatusTypeDef (*mac_cmd)(void);
  typedef  void (*adc1_getvalue)(uint32_t *);
  typedef   void (*adc2_getvalue)(uint32_t *);


typedef struct functionpointers
{
	read_mac _read_mac;
	write_mac _write_mac;
	read_sbs _read_sbs;
	write_sbs _write_sbs;
	mac_cmd _mac_cmd;
	//adc1_getvalue _adc1_getvalue;
	//adc2_getvalue _adc2_getvalue;


}ops;

void fet_toggle();
HAL_StatusTypeDef write_block(maccmd *);
HAL_StatusTypeDef read_word(sbscmd *temp);
void sbs_cmd();
HAL_StatusTypeDef read_block_cmd();
void mac_read_status();
HAL_StatusTypeDef read_block(maccmd *tmp );
HAL_StatusTypeDef read_cmd(sbscmd *temp);
void reg_init();


void fixedtoportable();
void  write_can();
void shut_down_mcu();
void shut_down_bms();
int wait_for_slave(I2C_HandleTypeDef *, int  );
void GetMacValues();
void GetSbsValues();
void union_mac_data();
void CellMedianFilter_Init(void);
void FilterCellVoltage(uint8_t (*aRawCellVoltages_u8p)[2],uint8_t aNumOfCells_u8);



#endif /* SM_BUS_COMPANION_H_ */
