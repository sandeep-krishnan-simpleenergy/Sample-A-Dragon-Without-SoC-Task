#include "home_charger.h"
#include "bms_protection.h"
#include "state_machine.h"
#include "SOC_EKF.h"
#include "can_bus.h"

#define OVERCHARGE_LIMIT 4.15f                                                  //over charge cell voltage limit
#define OVERCHARGE_REC_PACK_LIMIT 56.5f         								// recovery limit for top up charging
#define OVERCHARGE_REC_CELL_LIMIT 4.1f          								// recovery limit for top up charging




                             							// measured current
extern uint16_t ChargingMAXCurrent;           							        // Derated current
            							// Dock status
extern message_BMS_Charger_Signal message_BMS_Charger_Signal_V; 			// charger control command
extern uint8_t ChgDemandMSGFlag;                  							// Demand flag to send demand can msg from can task
extern uint16_t ChargerCommCnt;                  							// counter
extern uint16_t ChargerResponseCnt;             							// counter
extern float MaxCellTemp;
PBPCharingStatus ChargerStatus ;                 							// charger flags
message_Charger_BMS_Signal message_Charger_BMS_Signal_V;

extern Typdef_fbms_msg26 msg26;

void Charger_Derate_task()
{

	if(Cell_USOC_uint8_SOC_EKF<1U)
	{
		ChargingMAXCurrent =MAX_CHG_CURRENT_DDSG;
	}
	else if(MaxCellTemp>=40)
	{

		if(MaxCellTemp>=40 && MaxCellTemp<41 )
		{
			ChargingMAXCurrent = 0x1F40;           //8A
		}

		else if(MaxCellTemp>=41 && MaxCellTemp<42 )
		{
			ChargingMAXCurrent = 0x1170;
		}
		else if(MaxCellTemp>=42 && MaxCellTemp<43 )
		{
			ChargingMAXCurrent = 0x0FA0;
		}
		else if(MaxCellTemp>=43 && MaxCellTemp<44 )
		{
			ChargingMAXCurrent = 0x07D0;
		}
		else if(MaxCellTemp>=44)
		{
			ChargingMAXCurrent = 0U;
		}

	}
	else
	{
		ChargingMAXCurrent =MAX_CHG_CURRENT;
	}
}

void ChargerPluggedDetected(void)
{

	if( ChargerStatus.ChargerPlugged == 0)                                           //if charger is not plugged
	{

		ChargerStatus.ChargerPlugged = 1;                                       //set charger plugged flag
		ChargerStatus.ChargerConnectionFault =0 ;                                // initialize charger fault status
	}
}




void Charger_cutoff_check(void)                            // Charger related safety check
{

	static uint8_t OverChargeCheckCnt=0;                   //counter
	static uint8_t OverChargeRecCnt=0;                     // recovery counter
	float Max_Cell_Voltage=0;                              // measured max cell voltage
	float BattVoltage=0;                                   // measured battery voltage

	osMutexAcquire(can_mutexHandle, 10);                  //mutex acquire to ensure mutual exclusion of share resources
	//using same mutex which is used though out this task
	ChgCurrent = ina.ina_current.data;                    //current value update
	Max_Cell_Voltage = MaxCellVolt();                     //cell voltage update
	BattVoltage = sumofcellvolt;                          //battery voltage update
	osMutexRelease(can_mutexHandle);                      // mutex release

	if(( Max_Cell_Voltage>=OVERCHARGE_LIMIT)&& (ChgCurrent<=0.3f) && (ChgCurrent>=0.0f))
	{
		OverChargeCheckCnt++;
		if(OverChargeCheckCnt>30){
			stop_charging();
			ChargerStatus.ChargerOvervoltCuttoff = 1;       //set over charge flag if 0>current<3 and cell voltage 4.15

			OverChargeCheckCnt =0;
		}
	}
	else
	{
		OverChargeCheckCnt = 0;

		if((ChargerStatus.ChargerConnectionFault == 0) && (ChargerStatus.ChargerOvervoltCuttoff == 0)) /*if charger is not fully charge and if there is no communication lost then start charing */
		{
			message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.control=0;        //set charger control command
		}
	}

	if(ChargerStatus.ChargerOvervoltCuttoff == 1)            /* Top up charging algorithm  with 2 sec of consistancy check*/
	{
		if((Max_Cell_Voltage<OVERCHARGE_REC_CELL_LIMIT) && (BattVoltage<OVERCHARGE_REC_PACK_LIMIT))
		{
			OverChargeRecCnt++;
			if(OverChargeRecCnt>30){
				OverChargeRecCnt = 0;
				ChargerStatus.ChargerOvervoltCuttoff = 0;
			}
		}
		else{
			OverChargeRecCnt = 0;
		}
	}

}



void stop_charging(void)
{
	message_BMS_Charger_Signal_V.st_var_BMS_Charger_Signal.control=1;          /*set the flag to turn of te */
	ChargerStatus.ChargerConnectionFault =0;
	ChargerStatus.ChargerPlugged = 0;
	ChargerStatus.ChargerHandshakeResponseReceived =0;
	ChargerStatus.ChargerHandshakecplt =0;
	ChargerStatus.ChargerWorkingStatus =0;
//	memset(&ChargerStatus,0,sizeof(ChargerStatus));
	msg26.b.I2c_failed=1;
}


void start_charging(void)
{

	/*Actually no need to check the charger fault state, Bms will continue to send demand msg irrespective of charger state*/

	if(message_Charger_BMS_Signal_V.st_var_Charger_BMS_Signal.faultStatus == 0){
		ChargerStatus.ChargerHandshakecplt = 1;                                  //Based on this flag demand message transmission starts from Can task

	}
}


void charger_application(void)
{

	ChargerStatusMsgTimoutDetection();

	if(ChargerStatus.ChargerHandshakeResponseReceived == 0 )
	{
		ChargerResponseMsgTimeoutDetection();
		BMS_Charger_HandshakeRequest();
	}
	else
	{
		Charger_cutoff_check();
		Charger_Derate_task();
		if(	ChargerStatus.ChargerOvervoltCuttoff == 0 && BMSFaultandAlertFlags.ChargingFaultFlags.CellOverVolt == 0){

			start_charging();
		}
	}
}


void ChargerStatusMsgTimoutDetection()
{

	if(ChargerCommCnt>CHARGERCONNECTIONTIMEOUT){        // if charger message is not detection for 5 times consecutively

		stop_charging();                                    // then stop charging
		if(DockConnector_status)
		{
			ChargerStatus.ChargerConnectionFault =1;
		}
		ChargerCommCnt =0;
	}
	else
	{
		++ChargerCommCnt;
	}

}

void ChargerResponseMsgTimeoutDetection()
{

	if(ChargerResponseCnt>CHARGERCONNECTIONTIMEOUT){

		ChargerStatus.ChargerPlugged = 0;
		ChargerStatus.ChargerHandshakeResponseReceived =0;
		ChargerStatus.ChargerConnectionFault =1;
		ChargerResponseCnt=0;
	}
	else
	{
		++ChargerResponseCnt;
	}

}
