/*
 * can_bus.h
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */

#ifndef CAN_CAN_BUS_H_
#define CAN_CAN_BUS_H_


#include "can_bus_cfg.h"
#include "user_config.h"
#include "main.h"
#include "companion.h"
#include "soc_est.h"
#include "state_machine.h"
#include "FETcontrol.h"
#define fbms
#define bcm_canid 0xF4
#define mc_canid 0xF3
#define pbms_canid 0xF2  // or f4 when removed from battery
#define fbms_canid 0xF1
#define dashboard 0xE6


//FDCAN_FilterTypeDef fil;  // l552re
extern FDCAN_TxHeaderTypeDef TxHeader;
//FDCAN_RxHeaderTypeDef rxheader;

/*
 * bms status signal
 */

extern FDCAN_TxHeaderTypeDef TxHeader;
extern FDCAN_RxHeaderTypeDef rxheader;

extern volatile uint8_t AltBattCanRxFlag;
extern uint16_t BCommLostCnt;
extern uint16_t BCommLostCnt1;
extern uint16_t BCommLostCnt2;
extern uint16_t BCMCanLostFlag;
//motor status read can id : 0xC01FFF3

//0-eco 1-ride 2-dash 3-sonic 4-park 5-reverse
extern uint8_t motor_mode_status ;
extern volatile uint8_t SmbusErrorFlag;
extern float ChgCurrent;
extern uint8_t DockConnector_status;
extern uint8_t dsg_fetstatus,chg_fetstatus;
extern uint8_t BCM_ShutCmd;
extern uint16_t batt_voltage;
extern uint8_t  versionno[];
extern uint8_t  versionno1[];

#if 0
typedef struct msg_26
{
	union {
		struct bms_status
		{
			uint8_t fully_charged:1;
			uint8_t fully_discharged:1;
			uint8_t charging_act_dact:1;
			uint8_t discharging_act_dact:1;
			uint8_t safety_mode:1;
			uint8_t current_battery_pack:1;  // 0-fbms 1-pbms
			uint8_t hpm_act_dact:1;  // 1- disabled 0-enabled
			uint8_t key_status :1;   // 0-key_off 1-key_off

		}b;
		uint8_t bms_status_arr;

	}union_bms_status;

	union
	{
		struct bms_safety_status1
		{
			uint8_t cell_undervoltage_fault:1;
			uint8_t cell_overvoltage_fault:1;
			uint8_t over_current_during_charge_fault:1;
			uint8_t over_current_during_discharge_fault:1;
			uint8_t overload_during_discharge_fault:1;
			uint8_t shortcircuit_during_discharge_fault:1;
			uint8_t temperature_fault:1;
			uint8_t Over_charge_fault:1;

		}b;
		uint32_t bms_safety_status1_arr;
	}union_bms_safety_status1;

	union
	{
		struct bms_safety_status2
		{
			uint8_t cell_undervoltage_alert:1;
			uint8_t cell_overvoltage_alert:1;
			uint8_t over_current_during_charge_alert:1;
			uint8_t over_current_during_discharge_alert:1;
			uint8_t overload_during_discharge_alert:1;
			uint8_t shortcircuit_during_discharge_alert:1;
			uint8_t temperature_alert:1;
			uint8_t Over_charge_alert:1;
		}b;
		uint8_t bms_safety_status2_arr;
	}union_bms_safety_status2;


	union
	{
		struct bms_safety_status3
		{
			uint8_t afe_failure:1;
			uint8_t charge_fet_failure:1;
			uint8_t discharge_fet_failure:1;
			uint8_t Voltage_imbalance_at_idle:1;
			uint8_t open_thermistor_fail:1;
			uint8_t safety_cell_overvoltage_failure:1;
			uint8_t safety_cell_overcurrent_in_charge :1;
			uint8_t safety_cell_overcurrent_in_discharge :1;
		}b;
		uint8_t  bms_safety_status3_arr;

	}union_bms_safety_status3;

	union
	{
		struct bms_safety_status4
		{
			uint8_t safety_cell_undervoltage_failure:1;
			uint8_t afe_alert:1;
			uint8_t reserve:1;
			uint8_t permanent_failure_mode:1;
			uint8_t eeprom_failure:1;
			uint8_t RTC_fail:1;
			uint8_t Companion_Ic_fail:1;
			uint8_t software_failature:1;
		}b;
		uint8_t  bms_safety_status4_arr;

	}union_bms_safety_status4;

	union
		{
			struct bms_safety_status5
			{
				uint8_t reserve:7;
				uint8_t ChargingUnderDischargeState:1;

			}b;
			uint8_t  bms_safety_status5_arr;

		}union_bms_safety_status5;



}Typdef_fbms_msg26;

/*
 * measurement values
 *
 */

typedef struct msg28
{
uint8_t stateofcharge;
uint8_t stateofpower;
uint8_t stateofhealth;
uint8_t voltage_lsb;
uint8_t voltage_msb;
int16_t current;
uint8_t absolute_soc;
}typedef_fbms_msg28;


typedef struct msg30
{
	int16_t Max_Cell_Temp;
	uint8_t chargingvoltagemsb;
		uint8_t chargingvoltlsb;
	int16_t charging_current;

	uint8_t noofcycles_msb;
	uint8_t noofcycle_lsb;
}typedef_fbms_msg30;

/*
 * time for schedulaed wakeup  bms to hmi
 */

typedef struct msg33
{
	uint8_t day;
	uint8_t month;
    uint8_t year;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;


}typedef_msg33;

//typedef struct msg

/*
 * HMI TO FBMS
 */

typedef struct hmi
{
	uint8_t shutdown;
	uint8_t day;
	uint8_t month;
	uint8_t year;
	uint8_t hour;
	uint8_t minute;
	uint8_t second;

}typedef_hmitobms;





/*
 * FBMS TO PBMS
 */

typedef struct fbms_pbms
{
	uint8_t toggletopbms;  //1-toggle 0-no action
	uint8_t toggling_code;


}typedef_fbms_pbms;

/*
 * PBMS TO FBMS
 */

typedef struct pbms_fbms
{
	uint8_t toggletopbms;  //1-toggle 0-no action
	uint8_t toggling_code;


}typedef_pbms_fbms;



/*
 * FBMS TO HM1 P-4 0X1070E6F1 500
 */

typedef struct msg112
{
	uint16_t cell_volt1;
	uint16_t cell_volt2;
	uint16_t cell_volt3;
	uint16_t cell_volt4;
}typedef_msg112;

typedef struct msg113
{
	uint16_t cell_volt5;
	uint16_t cell_volt6;
	uint16_t cell_volt7;
	uint16_t cell_volt8;

}typedef_msg113;

typedef struct msg114
{
	uint16_t cell_volt9;
	uint16_t cell_volt10;
	uint16_t cell_volt11;
	uint16_t cell_volt12;
}typedef_msg114;

typedef struct msg115
{
	uint16_t cell_volt13;
	uint16_t cell_volt14;

}typedef_msg115;

/*
 * fbms to hmi
 *
 */

  typedef struct msg120
  {

	  int8_t fbtemp1;
	  int8_t fbtemp2;
	  int8_t fbtemp3;
	  int8_t fbtemp4;
	  int8_t fbtemp5;
	  int8_t fbtemp6;
	  int8_t fbtemp7;
	  int8_t sharon;



  } typedef_msg120;

  /*
   * fbms to all shutdown status x0837ff1  p-2
   */

  typedef struct msg55
  {
  	uint8_t shutdown_status;
  	uint8_t day;
  	uint8_t month;
  	uint8_t year;
  	uint8_t hour;
  	uint8_t minute;
  	uint8_t second;

  }typedef_msg55;
/*
 * transmint contr0l signal form bms to bcm
 */


  union union_tx_ctrl_sig

  {
	  struct tx_ctrl
	  {
		  uint8_t vehicle_unlock:1;
		  uint8_t vehicle_lock:1;
		  uint8_t Toggle_bat_to_Portable:1;
	  }b;
	  uint8_t var_tx_ctrl;
  }union_tx_ctrl_sig;


 /*
 *  receive control signal from bcm to bms
 */

  union
  {
	  struct rx_ctrl
	  {
		  uint8_t DSG_enable:1;
		  uint8_t CHG_enable:1;
		  uint8_t DSG_disable:1;
		  uint8_t CHG_disable:1;
		  uint8_t Toggle_batt_to_fixed:1;

	  }b;
	  uint8_t var_rx_ctrl;
  }union_rx_ctrl_sig;


//bcm to broadcast msg 24
/*
 * vehicle state
 *  //1 – Locked
	  //2 – Operational
	  //3 – Fault
	  //4 - Theft
	  //5 - Charging
	  //6 - Shutdown
	   *
	   * charger connected
	   * 0-nothing connected
	   * 1-home charging
	   * 2-public charging
 */
  typedef struct msg24
  { //xC18FFF4
	  uint8_t portable_battery_enable;
	  uint8_t vehicle_state;
	  uint8_t BCM_fault_1;
	  uint8_t BCM_fault_2;
	  uint8_t Charger_fault;
	  uint8_t connected_charger;


  }typedef_msg24;


  union union_protocol_status
  {
	  struct protocal_status
	  {
		  uint8_t  LastErrorCode:3;

		  uint8_t Activity :1;
		  uint8_t ErrorPassive:1 ;
		  uint8_t  Warning:1 ;
		  uint8_t  BusOff:1 ;
		  uint8_t  DataLastErrorCode:2;
		  uint8_t  RxESIflag:1 ;
		  uint8_t  RxBRSflag:1 ;
		  uint8_t RxFDFflag:1 ;
		  uint8_t ProtocolException:1;
		  uint8_t TDCvalue :1;
		  uint8_t res:1;

	  }protocol_status;
	  uint32_t Arr_protocol_status;
  };

 typedef union {
  		struct SOC_data
  		{
  		int16_t	ah;
  		uint16_t Dchg_KWh;
  		uint16_t Chg_KWh;


  		}b;
  		uint8_t  data[8];

  	}union_soc_data_typdef;

#endif

  	typedef struct msg_26
  	{
  		union {
  			struct bms_status
  			{
  				uint8_t fully_charged:1;
  				uint8_t fully_discharged:1;
  				uint8_t charging_act_dact:1;
  				uint8_t discharging_act_dact:1;
  				uint8_t regout_status:1;
  				uint8_t dock_connection:1;  // 0-fbms 1-pbms
  				uint8_t res:1;  // 1- disabled 0-enabled
  				uint8_t key_status :1;   // 0-key_off 1-key_off

  				uint8_t cell_undervoltage_fault:1;
  				uint8_t cell_overvoltage_fault:1;
  				uint8_t over_current_during_charge_fault:1;
  				uint8_t over_current_during_discharge_fault:1;
  				uint8_t shortcircuit_during_discharge_fault:1;
  				uint8_t batt_under_temperature_fault:1;
  				uint8_t batt_over_temperature_fault:1;
  				uint8_t pack_overvoltage_fault:1;


  				    uint8_t cell_undervoltage_alert:1;
  	  				uint8_t cell_overvoltage_alert:1;
  	  				uint8_t over_current_during_charge_alert:1;
  	  				uint8_t over_current_during_discharge_alert:1;
  	  				uint8_t shortcircuit_during_discharge_alert:1;
  	  				uint8_t batt_under_temperature_alert:1;
  	  				uint8_t batt_over_temperature_alert:1;
  	  				uint8_t pack_overvoltage_alert:1;


  				uint8_t batt_undertemp_chg_fault:1;
  				uint8_t batt_overtemp_chg_fault:1;
  				uint8_t DSGFET_short:1;
  				uint8_t DSGFET_open:1;
  				uint8_t CHGFET_short:1;
  				uint8_t CHGFET_open:1;
  				uint8_t NTC_open:1;
  				uint8_t NTC_short:1;


  				uint8_t batt_undertemp_chg_alert:1;
  				uint8_t batt_overtemp_chg_alert:1;
  				uint8_t CELL_open:1;
  				uint8_t CELL_short:1;
  				uint8_t shunt_status:1;
  				uint8_t Thermal_overrun:1;
  				uint8_t SC_latch_fault:1;
  				uint8_t FET_overtmp_alert:1;


               uint8_t AFE_failed:1;
               uint8_t EEPROM_failed:1;
  				//uint8_t Comp_failed:1;
               uint8_t Regen_flag:1;
  				uint8_t currentsense_failed :1;
  				uint8_t I2c_failed :1;
  				uint8_t SMBus_failed :1;
  				uint8_t Busbar_disconnection :1;
  				uint8_t FET_overtmp_fault:1;


  				uint8_t precharge_timeout:1;
  				uint8_t precharge_shortcircuit:1;
  				uint8_t Precharge_one :1;
  				uint8_t Precharge_two :1;
  				uint8_t Reserve26_1:4;


  				uint8_t bmsstate;
  				}b;
  				uint8_t  bms_safety_status[8];
  		};
  	}Typdef_fbms_msg26;

  	/*
  	 * measurement values
  	 *
  	 */

  	typedef union msg28
  	{
struct{
  	uint8_t ASOC_u8;
  	uint8_t USOC_u8;
  	uint8_t stateofhealth;
  	volatile uint8_t voltagelsb;
  	volatile uint8_t voltagemsb;

  	uint8_t currentmsb;
  	uint8_t currentlsb;
  	uint8_t res;
}b;
uint8_t msg28arr[8];
  	}typedef_fbms_msg28;
typedef union msgSOC
{
	struct
	{
		volatile uint16_t ASOC_u16;
		volatile uint16_t USOC_u16;
			volatile uint16_t  Battery_Voltage;
	}b;
	uint8_t data[8];
}typedef_fbms_msgSOC;


  	typedef union msg30
  	{
  		struct{
  		int16_t Max_Cell_Temp;
  		uint16_t noofcycle_lsb;
  		uint16_t chargingvoltagemsb;
  		int16_t charging_current;
  		}b;
  		uint8_t arr[8];
  	}typedef_fbms_msg30;

  	/*
  	 * time for schedulaed wakeup  bms to hmi
  	 */

  	typedef struct msg33
  	{
  		uint8_t day;
  		uint8_t month;
  	    uint8_t year;
  	    uint8_t hour;
  	    uint8_t minute;
  	    uint8_t second;


  	}typedef_msg33;

  	//typedef struct msg

  	/*
  	 * HMI TO FBMS
  	 */

  	typedef struct hmi
  	{
  		uint8_t shutdown;
  		uint8_t day;
  		uint8_t month;
  		uint8_t year;
  		uint8_t hour;
  		uint8_t minute;
  		uint8_t second;

  	}typedef_hmitobms;





  	/*
  	 * FBMS TO PBMS
  	 */

  	typedef struct fbms_pbms
  	{
  		uint8_t toggletopbms;  //1-toggle 0-no action
  		uint8_t toggling_code;


  	}typedef_fbms_pbms;

  	/*
  	 * PBMS TO FBMS
  	 */

  	typedef struct pbms_fbms
  	{
  		uint8_t toggletopbms;  //1-toggle 0-no action
  		uint8_t toggling_code;


  	}typedef_pbms_fbms;



  	/*
  	 * FBMS TO HM1 P-4 0X1070E6F1 500
  	 */

  	typedef struct msg112
  	{
  		volatile uint16_t cell_volt1;
  		volatile uint16_t cell_volt2;
  		volatile uint16_t cell_volt3;
  		volatile uint16_t cell_volt4;

  	}typedef_msg112;

  	typedef struct msg113
  	{
  		volatile uint16_t cell_volt5;
  		volatile uint16_t cell_volt6;
  		volatile uint16_t cell_volt7;
  		volatile uint16_t cell_volt8;

  	}typedef_msg113;

  	typedef struct msg114
  	{

  		volatile uint16_t cell_volt10;
  		volatile uint16_t cell_volt11;
  		volatile uint16_t cell_volt12;
  		volatile uint16_t cell_volt9;
  	}typedef_msg114;

  	typedef struct msg115
  	{
  		volatile uint16_t cell_volt13;
  		volatile uint16_t cell_volt14;
  		uint8_t cellbal1;
  		uint8_t cellbal2:6;
        uint8_t cellbalancing:1;

  	}typedef_msg115;

  	/*
  	 * fbms to hmi
  	 *
  	 */

  	  typedef struct msg120
  	  {

  		volatile  int8_t fbtemp1;
  		volatile  int8_t fbtemp2;
  		volatile  int8_t fbtemp3;
  		volatile  int8_t fbtemp4;
  		volatile  int8_t fbtemp5;
  		volatile  int8_t fbtemp6;
  		volatile  int8_t fbtemp7;
  		  int8_t sharon;



  	  } typedef_msg120;

  	  typedef union msg111{

  		  struct{
  		  int16_t dsg_fet_temp;
  		  int16_t chg_fet_temp;
  		  uint32_t res;
  		  }b;
		  uint8_t arr[8];
  	  }typedef_msg111;

  	  /*
  	   * fbms to all shutdown status x0837ff1  p-2
  	   */

  	  typedef struct msg55
  	  {
  	  	uint8_t shutdown_status;
  	  	uint8_t day;
  	  	uint8_t month;
  	  	uint8_t year;
  	  	uint8_t hour;
  	  	uint8_t minute;
  	  	uint8_t second;

  	  }typedef_msg55;
  	/*
  	 * transmint contr0l signal form bms to bcm
  	 */





  	 /*
  	 *  receive control signal from bcm to bms
  	 */




  	//bcm to broadcast msg 24
  	/*
  	 * vehicle state
  	 *  //1 – Locked
  		  //2 – Operational
  		  //3 – Fault
  		  //4 - Theft
  		  //5 - Charging
  		  //6 - Shutdown
  		   *
  		   * charger connected
  		   * 0-nothing connected
  		   * 1-home charging
  		   * 2-public charging
  	 */
  	  typedef struct msg24
  	  { //xC18FFF4
  		  uint8_t portable_battery_enable;
		  uint8_t vehicle_state;
		  uint8_t BCM_fault_1;
		  uint8_t Charger_docked;
		  uint8_t Charger_fault;
		  uint8_t connected_charger;
		  uint8_t bootstatus;
		  uint8_t charging_on_progress:1;


  	  }typedef_msg24;


  	  union union_protocol_status
  	  {
  		  struct protocal_status
  		  {
  			  uint8_t  LastErrorCode:3;

  			  uint8_t Activity :1;
  			  uint8_t ErrorPassive:1 ;
  			  uint8_t  Warning:1 ;
  			  uint8_t  BusOff:1 ;
  			  uint8_t  DataLastErrorCode:2;
  			  uint8_t  RxESIflag:1 ;
  			  uint8_t  RxBRSflag:1 ;
  			  uint8_t RxFDFflag:1 ;
  			  uint8_t ProtocolException:1;
  			  uint8_t TDCvalue :1;
  			  uint8_t res:1;

  		  }protocol_status;
  		  uint32_t Arr_protocol_status;
  	  };

  	 typedef union {
  	  		struct SOC_data
  	  		{

  	  		uint16_t Dchg_KWh;
  	  	  	uint16_t Chg_KWh;
  	  	volatile uint16_t packVoltage;
  	  	    uint16_t ah;
  	  		}b;
  	  		uint8_t  data[8];

  	  	}union_soc_data_typdef;



  	typedef union
  	{
  	     struct Transition
  	     {
  	        uint8_t start__stop_transition_FB_PB:1;
  	      uint8_t RES:1;
  	        uint8_t CHG_FB:1;
  	        uint8_t CHG_PB:1;
  	        uint8_t DSG_FB:1;
  	        uint8_t DSG_PB:1;
  	        uint8_t Dock_port:1;

  	}BP_transition;
  	    unsigned char transition[2];
  	}BP_transition_info;




  extern uint8_t shudown_bcm;  //0x823FFF4 shutdown allow are not
  extern volatile uint32_t PackVotgmv;
  extern uint32_t debug_fdcan_errorcounter;
//  extern Typdef_fbms_msg26 bms;
//  extern typedef_fbms_msg28 var_msg28;
//  extern typedef_fbms_msg30 var_msg30;
  extern typedef_hmitobms hmirx;
//  extern typedef_fbms_msg28 msg28;
  //extern typedef_fbms_msg33 var_msg_33;
  extern typedef_msg24 bcm_rx;
  extern Typdef_fbms_msg26 msg26;
  extern typedef_fbms_msg28 msg28;
  extern typedef_fbms_msgSOC msgSOC;
  extern typedef_fbms_msg30 msg30;
  extern typedef_msg111 msg111;
  extern typedef_msg112 msg112;
  extern typedef_msg113 msg113;
  extern typedef_msg114 msg114;
  extern typedef_msg115 msg115;
  extern typedef_msg120 msg120;
  extern typedef_msg24 bcm_rx;
  extern Typdef_fbms_msg26 AltBattMsg26;
  extern BP_transition_info BPtransition;
  void can_update_buffer();
  void can_tranfer();
  void can_receive();
  void can_mcu_init();
  void can_tx500();
  void can_tx1000();
  void can_tx500ms();
  void can_tranfer();
  void DiagnosticData1();
  uint8_t  function(float voltage);
  void update_afe_temperature();

  /****************************************** UDS Simple Starts*****************************************/
  extern void SendMsgMainFun(void);
  /****************************************** UDS Simple Ends*****************************************/
#endif/* CAN_BUS_CAN_BUS_H_ */


