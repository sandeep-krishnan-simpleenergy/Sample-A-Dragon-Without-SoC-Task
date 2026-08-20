#ifndef CHARGER_H_
#define	CHARGER_H_


#define charger_key_timeOut 60

#include "main.h"



/*
 * bms demand message
 */
#define MAX_CHG_CURRENT   0x2710                         //10.000A
#define MAX_CHG_CURRENT_DDSG 0x0BB8                        //3.000A
#define MAX_CHG_VOLTAGE   0xE2F4                            //58.100V
#define CHARGERCONNECTIONTIMEOUT 4
#define CHGTIMEOUT 0


typedef union
{
	struct Charger_BMS_Signal
	{
		uint8_t Charging_voltage_MSB;
		uint8_t Charging_voltage_LSB;
		uint8_t Charging_Current_MSB;
		uint8_t Charging_Current_LSB;
		uint8_t teperature;
		uint8_t faultStatus ;

	}st_var_Charger_BMS_Signal;
	unsigned char arrayCharger_BMS_Signal[8];


}message_Charger_BMS_Signal;

typedef union
{
	struct BMS_Charger_Signal
	{
		uint8_t Charging_voltage_MSB;
		uint8_t Charging_voltage_LSB;
		uint8_t Charging_Current_MSB;
		uint8_t Charging_Current_LSB;
		uint8_t control;
		uint8_t SOC;


	}st_var_BMS_Charger_Signal;
	unsigned char array_BMS_Charger_Signal[8];
	uint64_t Data_BMS_Charger_Signal;

}message_BMS_Charger_Signal;


typedef struct PBPCharingStatus
{
	uint8_t ChargerPlugged;                          //when charger is just plugged
	uint8_t ChargerHandshakeResponseReceived;                        //when charger is started pumping current
	uint8_t ChargerHandshakecplt;                        //when charger is started pumping current
	uint8_t ChargerWorkingStatus;                        // if charger is stopped
	uint8_t ChargerConnectionFault;                      // fault in charger
    uint8_t ChargerOvervoltCuttoff;                      // @ 4.15 charger is turnoff

}PBPCharingStatus ;


void ChargerPluggedDetected(void);
void charger_application(void);
void BMS_Charger_HandshakeRequest(void);
void ChargerResponseMsgTimeoutDetection();
void BMS_Charger_Demand_Message();
void ChargerStatusMsgTimoutDetection();
void start_charging(void);
void Charger_Derate_task();
void Charger_cutoff_check(void);
void stop_charging(void);






#endif
