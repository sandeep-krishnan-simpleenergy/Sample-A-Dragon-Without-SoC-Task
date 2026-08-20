
/*
 * can_bus.c
 *
 *  Created on: Jul 20, 2022
 *      Author: Subhash Bansal
 */


/*
 * can_bus.c
 *
 *  Created on: May 27, 2022
 *      Author: electricals
 */

#include "main.h"
#include "can_bus.h"
#include "companion.h"
#include "temp.h"
#include "current.h"
#include "cmsis_os.h"
#include "bms_protection.h"
#include "fault_manager.h"
#include "config.h"
#include "SOC_EKF.h"
#include "comm_manager.h"
#include "state_machine.h"
#include "soc_est.h"
#include "smbus.h"
#include "home_charger.h"
#include "diagnostic.h"
#include "flash_manager.h"
#include "user_config.h"
#include "FETcontrol.h"
#include "math.h"
#include "masterConfig.h"
extern uint8_t Fota_flag;

extern FDCAN_HandleTypeDef hfdcan1;
#define FlashAddress 0x08030000  //*Not So Simple*//
#define TEMP_CALIBRATION 0.86

#define CANIDBATSW 0xFFF4
#define CANIDCHARGER 0xC6AF449
#define CANIDBCM_SHUTDOWN 0x823FFF4


/**********************CAN ID**************************/

//Transmission

//Transmission



//Reception
#define CANID_BCM_SHUTDOWN_35 0X823FFF4
#define CANID_BCM_SWITCHING_12 0X80CFEF4
#define CANID_BCM_STATUS_24 0XC18FFF4

//Charger transmission
#define CANID_BMS_CHARGER_REQUEST 0xC6949F4
#define CANID_BMS_CHARGER_DEMAND 0xC6149F4

//Charger reception
#define CANID_CHARGER_RESPONSE 0xC6AF449
#define CANID_CHARGER_STATUS 0xC65F449


#define BYTE_MASK_U8   (0xFFU)

/************************************************/


/* Define Threshold for Sudden Spike Detection */
#define MAX_TEMP_CHANGE 10.0f
#define AFE_TEMP_SHORT_LIMIT 130U
#define AFE_TEMP_OPEN_LIMIT -20U


/* Variables for Previous Temperature Tracking */
static float prev_fbtemp2 = 25.0f;
static float prev_fbtemp3 = 25.0f;

/* Variables for Open/Short Circuit Persistence Detection */
static uint8_t open_circuit_counter_fbtemp2 = 0;
static uint8_t short_circuit_counter_fbtemp2 = 0;
static uint8_t open_circuit_counter_fbtemp3 = 0;
static uint8_t short_circuit_counter_fbtemp3 = 0;
#define FAULT_PERSISTENCE_COUNT 3  // Require 3 consecutive readings for fault detection

/**********************************************/



float test_soc;
//float sumofcellvolt;
Typdef_fbms_msg26 msg26;

typedef_fbms_msg28 msg28;
typedef_fbms_msgSOC msgSOC;
typedef_fbms_msg30 msg30;
uint8_T rtState;
typedef_msg111 msg111;
typedef_msg112 msg112;
typedef_msg113 msg113;
typedef_msg114 msg114;
typedef_msg115 msg115;
typedef_msg120 msg120;
typedef_msg24 bcm_rx;
typedef_hmitobms hmirx;
FDCAN_RxHeaderTypeDef rxheader;
FDCAN_TxHeaderTypeDef TxHeader;
FDCAN_ErrorCountersTypeDef * ErrorCnt;
extern INA_Registers_Typdef ina;
extern uint32_t smbusfaultcnt;
extern uint8_t PBPChargerDetected;

extern PBPCharingStatus ChargerStatus ;
typedef_AFE_temp afe_temp;
uint8_t dsg_fetstatus,chg_fetstatus;
union union_protocol_status union_protostatus;
message_BMS_Charger_Signal message_BMS_Charger_Signal_V;

//float sumofcellvolt;
float ChgCurrent;
uint8_t  versionno[ ]=MASTER_CONFIGURATION_VERSION_NUM_0;
uint8_t  versionno1[ ]=MASTER_CONFIGURATION_VERSION_NUM_1;

uint8_t rxdata[8];
//uint8_t Hw_version[8];
extern uint8_t Hw_id,Rv_id;
volatile uint8_t SmbusErrorFlag;
uint8_t DockConnector_status;
extern Kwh_Info_UnType Kwh_Info_Un;
uint16_t BCommLostCnt;
uint16_t BCommLostCnt1;
uint16_t BCommLostCnt2;
uint16_t BCMCanLostFlag;
uint16_t BCommLostCnt3;
uint16_t ChargerCommCnt;
uint16_t ChargerResponseCnt;
uint16_t ChargingMAXCurrent;
uint32_t StatusReg,CountersReg;
uint32_t value1,value2,value3;
FDCAN_ErrorCountersTypeDef * ErrorCnt;
static volatile uint8_t CanTxCpltFlag;
//uint8_t mac_data[8];
//uint8_t Voltage[3];
uint8_t Errordata[8];
//uint8_t FlashWriteCpltFlag;
uint32_t debug_fdcan_errorcounter=0,debug_fdcan_errorcounter1=0;
extern osThreadId_t canHandle;
union union_protocol_status union_protostatus;
st_Diagnostic_faultflag Diagnostic_faultflag;
uint32_t can_notifyflag=0;

uint32_t debug_can_counter=0;
extern float MaxCellTemp;
extern int16_t motor_speed;
//uint16_t batt_voltage;
volatile uint32_t PackVotgmv = 0;

void can_mcu_init()
{
	//HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,0); // std pin

	FDCAN_FilterTypeDef fil1;
	fil1.FilterConfig=FDCAN_FILTER_TO_RXFIFO1; // where to store
	
	fil1.FilterID1=MASTER_CONFIGURATION_CAN_FILTER_ID1;
	fil1.FilterID2=MASTER_CONFIGURATION_CAN_FILTER_ID2;
	
	fil1.FilterIndex = 0;
	fil1.FilterType = FDCAN_FILTER_DUAL ;        //
	fil1.IdType = FDCAN_STANDARD_ID;

	HAL_FDCAN_ConfigFilter(&hfdcan1, &fil1);
	HAL_FDCAN_ActivateNotification(&hfdcan1,FDCAN_IT_RX_FIFO0_NEW_MESSAGE|FDCAN_IT_RX_FIFO1_NEW_MESSAGE|FDCAN_IT_RX_FIFO1_NEW_MESSAGE|FDCAN_FLAG_ERROR_WARNING|FDCAN_IT_TX_COMPLETE|FDCAN_IT_TX_FIFO_EMPTY|FDCAN_IT_RX_FIFO1_NEW_MESSAGE|FDCAN_IT_BUS_OFF|FDCAN_IT_ERROR_PASSIVE,FDCAN_TX_BUFFER0|FDCAN_TX_BUFFER1|FDCAN_TX_BUFFER2);  //activate can interrupt

	if(HAL_FDCAN_Start(&hfdcan1)!=HAL_OK)                                    // can start
	{
		//Error_Handler();
	}

	TxHeader.Identifier = 0xF1;
	TxHeader.IdType = FDCAN_EXTENDED_ID;
	TxHeader.TxFrameType = FDCAN_DATA_FRAME;
	TxHeader.DataLength = FDCAN_DLC_BYTES_8;
	TxHeader.ErrorStateIndicator = FDCAN_ESI_PASSIVE;
	TxHeader.BitRateSwitch = FDCAN_BRS_OFF;
	TxHeader.FDFormat = FDCAN_CLASSIC_CAN;
	TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
	TxHeader.MessageMarker = 0;
}



void HAL_FDCAN_TxBufferCompleteCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t BufferIndexes)
{


	BaseType_t *can_pxh=0;
	vTaskNotifyGiveFromISR(canHandle, can_pxh);
	portYIELD_FROM_ISR(can_pxh);

	debug_can_counter++;
	if(debug_can_counter>=0xffffffff)
	{
		debug_can_counter=0;
	}

}


void HAL_FDCAN_ErrorCallback(FDCAN_HandleTypeDef *hfdcan)
{

#if CAN_RECOVERY
	if(hfdcan->ErrorCode==HAL_FDCAN_ERROR_NOT_READY )
	{
		debug_fdcan_errorcounter++;

		if(debug_fdcan_errorcounter>=5)
		{
			MX_FDCAN1_Init();
			can_mcu_init();
			debug_fdcan_errorcounter=0;
		}
	}
#endif
}

uint8_t BusOffRecoveryStatus;

uint8_t BusOffTimeoutError;
#define NOT_RECOVERED 0
#define RECOVERED 1
#define MAX_ERROR_TIMEOUT 20

void HAL_FDCAN_ErrorStatusCallback(FDCAN_HandleTypeDef *hfdcan, uint32_t ErrorStatusITs)
{
	uint32_t ticktime=HAL_GetTick();

	while((hfdcan->Instance->PSR & FDCAN_PSR_BO)!= RESET)
	{
		CLEAR_BIT(hfdcan->Instance->CCCR, FDCAN_CCCR_INIT);
		if((HAL_GetTick()-ticktime)>MAX_ERROR_TIMEOUT)
		{
			BusOffTimeoutError=1;
			BusOffRecoveryStatus=NOT_RECOVERED;
			return;
		}
		else
		{
			BusOffTimeoutError=0;
			BusOffRecoveryStatus=RECOVERED;
		}
	}

	debug_fdcan_errorcounter1++;
	if(debug_fdcan_errorcounter1>=0xffffffff)
	{
		debug_fdcan_errorcounter1=0xffffffff;
	}
}



void can_update_buffer()
{
	//250 ms
	msg26.b.fully_discharged = union_battery_status.high.full_discharged;
	msg26.b.fully_charged = union_battery_status.high.full_charged;
	msg26.b.charging_act_dact=chg_fetstatus;
	msg26.b.discharging_act_dact=dsg_fetstatus;
	msg26.b.regout_status = 0;//REGOUTSTATUS;
	msg26.b.dock_connection=DockConnector_status;

	// need to be updataed from key monitoring
	msg26.b.cell_overvoltage_fault=BMSFaultandAlertFlags.DischargingFaultFlags.CellOverVolt || BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt;
	msg26.b.cell_undervoltage_fault=BMSFaultandAlertFlags.DischargingFaultFlags.CellUnderVolt;
	msg26.b.over_current_during_discharge_fault=BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L1|BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L2|BMSFaultandAlertFlags.DischargingFaultFlags.Overcurrent.Overcurrent_Fault_L3;
	msg26.b.over_current_during_charge_fault=BMSFaultandAlertFlags.ChargingFaultFlags.Overcurrent_chg;
	msg26.b.batt_over_temperature_fault=(BMSFaultandAlertFlags.DischargingFaultFlags.PackOverTemp);
	msg26.b.batt_under_temperature_fault=(BMSFaultandAlertFlags.DischargingFaultFlags.PackUnderTemp);
	msg26.b.pack_overvoltage_alert=BMSFaultandAlertFlags.ChargingAlertFlags.PackOverVolt  || BMSFaultandAlertFlags.DischargingAlertFlags.PackOverVolt;


	// need to be updataed from key monitoring
	msg26.b.cell_overvoltage_alert=BMSFaultandAlertFlags.DischargingAlertFlags.CellOverVolt || BMSFaultandAlertFlags.ChargingAlertFlags.CellOverVolt;

	//union_safety_status.struct_safety_status.Short_Circuit_Discharge;    // PUT SCP FLAG HERE//
	msg26.b.batt_under_temperature_alert=(BMSFaultandAlertFlags.DischargingAlertFlags.PackUnderTemp);
	msg26.b.pack_overvoltage_fault=BMSFaultandAlertFlags.ChargingFaultFlags.PackOverVolt || BMSFaultandAlertFlags.DischargingFaultFlags.PackOverVolt ;
	msg26.b.cell_undervoltage_alert=BMSFaultandAlertFlags.DischargingAlertFlags.CellUnderVolt;
	msg26.b.over_current_during_charge_alert= BMSFaultandAlertFlags.ChargingAlertFlags.Overcurrent_chg;
	msg26.b.over_current_during_discharge_alert= BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L1 ||
			BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L2|| BMSFaultandAlertFlags.DischargingAlertFlags.Overcurrent.Overcurrent_Alert_L3;
	msg26.b.shortcircuit_during_discharge_alert = 0 ;
	msg26.b.batt_over_temperature_alert = BMSFaultandAlertFlags.DischargingAlertFlags.PackOverTemp;
	msg26.b.batt_overtemp_chg_alert =  BMSFaultandAlertFlags.ChargingAlertFlags.PackOverTemp;
	msg26.b.SC_latch_fault =BMSFaultandAlertFlags.shortcircuit_detected;
	msg26.b.DSGFET_short= Diagnostic_faultflag.DSGFET_closedckt;
	msg26.b.DSGFET_open = Diagnostic_faultflag.DSGFET_openckt;
	msg26.b.CHGFET_open =  Diagnostic_faultflag.CHGFET_openckt;
	msg26.b.CHGFET_short =  Diagnostic_faultflag.CHGFET_closedckt;
	msg26.b.NTC_open = Diagnostic_faultflag.ntc_open_ckt;
	msg26.b.NTC_short= Diagnostic_faultflag.ntc_closed_ckt;
	msg26.b.batt_undertemp_chg_fault = BMSFaultandAlertFlags.ChargingFaultFlags.PackUnderTemp;
	msg26.b.batt_overtemp_chg_fault = BMSFaultandAlertFlags.ChargingFaultFlags.PackOverTemp;
	msg26.b.batt_undertemp_chg_alert = BMSFaultandAlertFlags.ChargingAlertFlags.PackUnderTemp;
	msg26.b.CELL_open= Diagnostic_faultflag.VoltDisconnectionFault;
	msg26.b.CELL_short =  Diagnostic_faultflag.VoltDisconnectionFault;
	msg26.b.shunt_status = 0;//ChargerStatus.ChargerConnectionFault;
	msg26.b.Thermal_overrun=BMSFaultandAlertFlags.thermalrunaway ;
	msg26.b.FET_overtmp_alert=BMSFaultandAlertFlags.DischargingAlertFlags.FETOverTemp;
	msg26.b.FET_overtmp_fault =BMSFaultandAlertFlags.DischargingFaultFlags.FETOverTemp;
	msg26.b.AFE_failed=0;//union_safety_status.struct_safety_status.AFE_Alert;
	msg26.b.EEPROM_failed = ADC_VALUES_ERROR;
	//msg26.b.Comp_failed=0;
	msg26.b.Regen_flag=gl_regen_flag_bl;
	msg26.b.currentsense_failed=0;
	msg26.b.I2c_failed=gl_adc_dma_reinitialized_bl;
	msg26.b.SMBus_failed=SmbusErrorFlag;
	msg26.b.Busbar_disconnection =0;
	msg26.b.precharge_timeout=PchgStatus.PchgTimeout;
	msg26.b.precharge_shortcircuit= PchgStatus.PchgSC;
	msg26.b.Precharge_one = pchgProcessStarted;
    msg26.b.Precharge_two = pchg2ProcessStarted;
	msg26.b.shortcircuit_during_discharge_fault=BMSFaultandAlertFlags.shortcircuit_detected;
//	msg26.b.bmsstate; will be update directly from state

	//500ms

//	msg28.b.USOC_u8=rtCell_socD_uint8;
	msg28.b.stateofhealth=100;
	msg28.b.currentlsb =((int16_t)(ina.ina_current.data*100) >> 8);
	msg28.b.currentmsb =  ((int16_t)(ina.ina_current.data*100)) ;
	ChgCurrent=ina.ina_current.data;
	/*msg28.b.voltagemsb=Voltage[1];
	msg28.b.voltagelsb=Voltage[0];*/
	msg28.b.voltagemsb = (uint8_t)(gBattVoltage_u16 >> 8U);
	msg28.b.voltagelsb = (uint8_t)(gBattVoltage_u16 & BYTE_MASK_U8);

//    msgSOC.b.ASOC_u16=(uint16_t)(rtCell_soc_r_uint8*100u);
//    msgSOC.b.USOC_u16=(uint16_t)(rtCell_socD_uint8*100u);

//	msg28.b.ASOC_u8=rtCell_soc_r_uint8;
	// 1000ms
	GetMaxCellTemp();

//	rtT_cell = MaxCellTemp;
//	rtState =  msg26.b.bmsstate;

	msg30.b.noofcycle_lsb=DataFlashValues.CycleCount;
	// Convert MaxCellTemp to int16_t with proper bounds checking and rounding
// Temperature range: -40°C to +100°C (CAN values: -4000 to +10000)
int32_t temp_scaled = (int32_t)(MaxCellTemp * 100.0f + 0.5f);  // Round to nearest integer

// Clamp to int16_t range to prevent overflow
if (temp_scaled < -32768) {
    msg30.b.Max_Cell_Temp = -32768;  // Minimum int16_t value
} else if (temp_scaled > 32767) {
    msg30.b.Max_Cell_Temp = 32767;   // Maximum int16_t value
} else {
    msg30.b.Max_Cell_Temp = (int16_t)temp_scaled;
}
	msg30.b.charging_current=0xE5B0;//((ChargingCurrent[1]<<8)+ChargingCurrent[0])*1000;  //imp find charging currrnt0
	msg30.b.chargingvoltagemsb=0x3A98;






	//500ms

		  	msg112.cell_volt1 = gFilteredCellVoltage_u16a[1];
		    msg112.cell_volt2 = gFilteredCellVoltage_u16a[2];
		    msg112.cell_volt3 = gFilteredCellVoltage_u16a[3];
		    msg112.cell_volt4 = gFilteredCellVoltage_u16a[4];

		    msg113.cell_volt5 = gFilteredCellVoltage_u16a[5];
		    msg113.cell_volt6 = gFilteredCellVoltage_u16a[6];
		    msg113.cell_volt7 = gFilteredCellVoltage_u16a[7];
		    msg113.cell_volt8 = gFilteredCellVoltage_u16a[8];

		    msg114.cell_volt9 = gFilteredCellVoltage_u16a[9];
		    msg114.cell_volt10 = gFilteredCellVoltage_u16a[10];
		    msg114.cell_volt11 = gFilteredCellVoltage_u16a[11];
		    msg114.cell_volt12 = gFilteredCellVoltage_u16a[12];

		    msg115.cell_volt13 = gFilteredCellVoltage_u16a[13];
		    msg115.cell_volt14 = gFilteredCellVoltage_u16a[14];

//	{
//	msg112.cell_volt1=10*((Cell_Voltage1[1]<<8)+Cell_Voltage1[0]);
//	msg112.cell_volt2=10*((Cell_Voltage2[1]<<8)+Cell_Voltage2[0]);
//	msg112.cell_volt3=10*((Cell_Voltage3[1]<<8)+Cell_Voltage3[0]);
//	msg112.cell_volt4=10*((Cell_Voltage4[1]<<8)+Cell_Voltage4[0]);
//	msg113.cell_volt5=10*((Cell_Voltage5[1]<<8)+Cell_Voltage5[0]);
//	msg113.cell_volt6=10*((Cell_Voltage6[1]<<8)+Cell_Voltage6[0]);
//	msg113.cell_volt7=10*((Cell_Voltage7[1]<<8)+Cell_Voltage7[0]);
//	msg113.cell_volt8=10*((Cell_Voltage8[1]<<8)+Cell_Voltage8[0]);
//	msg114.cell_volt9=10*((Cell_Voltage9[1]<<8)+Cell_Voltage9[0]);
//	msg114.cell_volt10=10*((Cell_Voltage10[1]<<8)+Cell_Voltage10[0]);
//	msg114.cell_volt11=10*((Cell_Voltage11[1]<<8)+Cell_Voltage11[0]);
//	msg114.cell_volt12=10*((Cell_Voltage12[1]<<8)+Cell_Voltage12[0]);
//	msg115.cell_volt13=10*((Cell_Voltage13[1]<<8)+Cell_Voltage13[0]);
//	msg115.cell_volt14=10*((Cell_Voltage14[1]<<8)+Cell_Voltage14[0]);
	msg115.cellbal1=0;
	msg115.cellbal2=0;
	msg115.cellbalancing=union_operation_status.struct_operation_status.Cell_Balancing;

	// 500ms

if(DAstatus2[8] == 180)
{
	//afe_temp.fbtemp1=(int8_t)((((DAstatus2[8]<<8)+DAstatus2[7])-2731.5)*0.1);
test_soc = 100;
	}
	else if (ShutdownAFEFlag != 1)
	{

		update_afe_temperature();
	}


	msg111.b.dsg_fet_temp=(int16_t)discharge_fet_temperature*100;
	msg111.b.chg_fet_temp=(int16_t)charge_fet_temperature*100;
	// shutdown status
	union_protostatus.Arr_protocol_status=READ_REG(hfdcan1.Instance->PSR);
	 ReadHW_version();   //#newhw



}



/*Call this function every 1 second if charger not connected*/
void BMS_Charger_HandshakeRequest(void)
{

	uint8_t charger_handshake_Data=0x1;

	TxHeader.DataLength=FDCAN_DLC_BYTES_1;
	TxHeader.Identifier= CANID_BMS_CHARGER_REQUEST;
	can_Addmessage(&charger_handshake_Data);
	can_notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(CANBUS_DELAY));
	if(can_notifyflag==1)
	{
		debug_fdcan_errorcounter=0;
	}
}



//@ 1000ms
void BMS_Charger_Demand_Message()
{


	TxHeader.DataLength=FDCAN_DLC_BYTES_8;
	TxHeader.Identifier= CANID_BMS_CHARGER_DEMAND;


	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.Charging_Current_LSB=(uint8_t)(ChargingMAXCurrent & 0x00FF);//(uint8_t )(MAX_CHG_CURRENT & 0x00FF);
	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.Charging_Current_MSB=(uint8_t)(ChargingMAXCurrent >> 8); //(uint8_t )(MAX_CHG_CURRENT>>8);
	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.Charging_voltage_LSB=(uint8_t )(MAX_CHG_VOLTAGE & 0x00FF);
	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.Charging_voltage_MSB=(uint8_t )(MAX_CHG_VOLTAGE>>8);
	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.SOC=msg28.b.ASOC_u8;


	can_Addmessage(message_BMS_Charger_Signal_V.array_BMS_Charger_Signal);
	can_notifyflag=ulTaskNotifyTake(pdFALSE, pdMS_TO_TICKS(CANBUS_DELAY));
	if(can_notifyflag==1)
	{
		debug_fdcan_errorcounter=0;
	}
}

uint8_t full_flag1=0;
uint8_t rxdata1[8];
FDCAN_RxHeaderTypeDef rxheader2;
void HAL_FDCAN_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs)
{

	// can receive data
	if(HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO1, &rxheader2, rxdata1)!=HAL_OK)
	{
	}

	if(rxheader2.Identifier==RX_PHY_ID)
	{
		Fota_flag=1;
		TP_DriverWriteDataInTP(rxheader2.Identifier, (rxheader2.DataLength ),rxdata1);
	}

}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{

	if(HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &rxheader, rxdata)!=HAL_OK)
	{

	}



	if(rxheader.Identifier==CANID_BCM_STATUS_24){

		    bcm_rx.portable_battery_enable = rxdata[0];
			bcm_rx.vehicle_state           = rxdata[1];
			bcm_rx.BCM_fault_1             = rxdata[2];
			bcm_rx.Charger_docked          = ((rxdata[3]>>1)&1);
			bcm_rx.Charger_fault           = rxdata[4];
			bcm_rx.connected_charger       = rxdata[5];
			bcm_rx.charging_on_progress	   = rxdata[6];

		BCommLostCnt2=0;
		BCMCanLostFlag = 0U;

	}

	/**************************************inactive battery status*********************************************/
	if(rxheader.Identifier == MASTER_CONFIGURATION_INACTIVE_BATTERY_CANID){


		         AltBattMsg26.bms_safety_status[0]=rxdata[0];
				AltBattMsg26.bms_safety_status[1]=rxdata[1];
				AltBattMsg26.bms_safety_status[2]=rxdata[2];
				AltBattMsg26.bms_safety_status[3]=rxdata[3];
				AltBattMsg26.bms_safety_status[4]=rxdata[4];
				AltBattMsg26.bms_safety_status[5]=rxdata[5];
				AltBattMsg26.bms_safety_status[6]=rxdata[6];
				AltBattMsg26.bms_safety_status[7]=rxdata[7];

				BCommLostCnt =0;

		}

	/**************************************inactive battery status*********************************************/


	/********************************SHUTDOWN CMD RECEPTION START***************************/

	if(rxheader.Identifier== CANID_BCM_SHUTDOWN_35){

		BCM_ShutCmd=rxdata[1]; // toggling the bits

	}
	/********************************SHUTDOWN CMD RECEPTION ENDS***************************/

	/********************************BATTERY SWITCHING STARTS***************************/
#if BATSW
	if(rxheader.Identifier== CANID_BCM_SWITCHING_12){

		BPtransition.transition[0]=rxdata[0]; // toggling the bits
		BPtransition.transition[1]=rxdata[1];
		BCommLostCnt1 =0;

	}
	/********************************BATTERY SWITCHING ENDS***************************/
#endif
	/********************************CHARGER STATUS RECEPTION ***************************/


	if(rxheader.Identifier==CANID_CHARGER_STATUS){

		ChargerCommCnt=0;                                 // can comm counter init to zero

		if(DockConnector_status == 1)                     // checking dock status and charger status to detect connection
		{
			 ChargerPluggedDetected();                 //set the charger gun detection flag high
		}
	}

	/********************************CHARGER STATUS  RECEPTION ENDS***************************/
	/********************************CHARGER RESPONSE RECEPTION ***************************/
	 if(rxheader.Identifier== CANID_CHARGER_RESPONSE)
	{
		ChargerStatus.ChargerHandshakeResponseReceived =1;
		ChargerStatus.ChargerConnectionFault = 0;
		ChargerResponseCnt=0;

	 }
	 /********************************CHARGER RESPONSE RECEPTION ENDS ***************************/


	/********************************SIMPLE Ends******************************************************/
	if(hfdcan->Instance->RXF0S & FDCAN_RXF0S_RF0L){

		//full_flag =1;
	}
	if(hfdcan->Instance->RXF1S&FDCAN_RXF1S_RF1L)
	{
		full_flag1 =1;
	}



	 if(rxheader.Identifier== 0xC17E6F4)
		{

            bcm_rx.bootstatus= ((rxdata[2]>>4)& (0x1));
		 }
}


/****************************************** UDS Simple Starts*****************************************/
void SendMsgMainFun(void)
{
	uint8_t aucMsgBuf[8u] = {0};
	uint32_t msgId = 0u;
	uint32_t msgLength = 0u;

	/*get message from TP*/
	if(1 == TP_DriverReadDataFromTP(8u,&aucMsgBuf[0u],&msgId, &msgLength))
	{
		FDCAN_TxHeaderTypeDef TxHeader_UDS;

		TxHeader_UDS.DataLength=FDCAN_DLC_BYTES_8;
		TxHeader_UDS.IdType = FDCAN_STANDARD_ID;
		TxHeader_UDS.Identifier=TX_ID;
		TxHeader_UDS.MessageMarker =0;
		if(HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader_UDS, aucMsgBuf)!=HAL_OK)
			{
			}
	//	can_Addmessage(aucMsgBuf);
		TxHeader_UDS.IdType = FDCAN_EXTENDED_ID;
		TP_DoTxMsgSuccesfulCallback();
	}
}
/****************************************** UDS Simple Starts*****************************************/
void update_afe_temperature()
{


    float new_fbtemp2 = ((((DAstatus2[10] << 8) + DAstatus2[9]) - 2731.5f) * 0.1f);
    float new_fbtemp3 = ((((DAstatus2[12] << 8) + DAstatus2[11]) - 2731.5f) * 0.1f);

    // Apply filtering for normal operation
           if (fabs(new_fbtemp2 - prev_fbtemp2) > MAX_TEMP_CHANGE && (gAFENTCspike_u8a[0] < NTCSPIKECOUNT))
           {
               // Large change detected - use previous value if spike detected
               afe_temp.fbtemp2 = prev_fbtemp2;
               gAFENTCspike_u8a[0]++;

           }
           else
           {
               // Valid reading - use new value and update previous
               afe_temp.fbtemp2 = new_fbtemp2;
               prev_fbtemp2 = new_fbtemp2;
               gAFENTCspike_u8a[0]=0;
           }


       // Apply same logic for fbtemp3




           // Apply filtering for normal operation
           if (fabs(new_fbtemp3 - prev_fbtemp3) > MAX_TEMP_CHANGE && (gAFENTCspike_u8a[1] < NTCSPIKECOUNT))
           {
               // Large change detected - use previous value if spike detected
               afe_temp.fbtemp3 = prev_fbtemp3;
               gAFENTCspike_u8a[1]++;

           }
           else
           {
               // Valid reading - use new value and update previous
               afe_temp.fbtemp3 = new_fbtemp3;
               prev_fbtemp3 = new_fbtemp3;
               gAFENTCspike_u8a[1]=0;
           }




}
