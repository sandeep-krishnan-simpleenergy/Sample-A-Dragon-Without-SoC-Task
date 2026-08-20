	/*
	 * diagnostics.c
	 *
	 *  Created on: Nov 18, 2022
	 *      Author: electricals
	 */
	#include "diagnostic.h"
	#include "state_machine.h"
	#include "temp.h"
#include "FETcontrol.h"
	extern uint32_t adc_value[12];

	#define NTC_OPCKT_ADCVALUE 3900U
	#define NTC_CLCKT_ADCVALUE  100U
	uint8_t maxtmp_ntc_idex,mintmp_ntc_idex;
//	st_Diagnostic_faultflag Diagnostic_faultflag;
//	float sumofcellvolt;
	uint16_t  ReadJunctionVoltage;
	uint16_t  ReadBusVoltage;
	uint16_t BattVoltage;
	volatile uint8_t gNTCopen_u8  = 0U;
	volatile uint8_t gNTCshort_u8 = 0U;
	uint8_t g_NTC_Short_recovery_mask_U8 = 0x00U;
	uint8_t g_NTC_Open_recovery_mask_U8 = 0x00U;



	void AFE_NTC_open_circuit_check()
	{
		uint8_t l_NTC_Index_u8 = 0U;


		for(l_NTC_Index_u8 = 5; l_NTC_Index_u8 < 7; l_NTC_Index_u8++)
			{

			if ( g_NTC_Temp_Celsius_fa[l_NTC_Index_u8] <= AFE_NTC_OPEN_TEMPVALUE )
				{
					Diagnostic_faultflag.ntc_open_ckt = 1;

					gNTCopen_u8 |= (1<< (l_NTC_Index_u8));

					g_NTC_Open_recovery_mask_U8 |= (1U << l_NTC_Index_u8);
				}
			}

		for(l_NTC_Index_u8 = 5; l_NTC_Index_u8 < 7; l_NTC_Index_u8++)
		{
			if((Diagnostic_faultflag.ntc_open_ckt == 1U) && (g_NTC_Temp_Celsius_fa[l_NTC_Index_u8] > AFE_NTC_OPEN_TEMPVALUE))
			{
				g_NTC_Open_recovery_mask_U8 &= ~(1U << l_NTC_Index_u8);
				gNTCopen_u8 &= ~(1<< (l_NTC_Index_u8 ));

			}
		}

		if(g_NTC_Open_recovery_mask_U8 == 0x00U)
		{
			Diagnostic_faultflag.ntc_open_ckt = 0U;
		}

	}

	void AFE_NTC_short_circuit_check()
	{
		uint8_t l_NTC_Index_u8 = 0U;


		for(l_NTC_Index_u8 = 5; l_NTC_Index_u8 < 7; l_NTC_Index_u8++)
			{

				if(g_NTC_Temp_Celsius_fa[l_NTC_Index_u8] > AFE_NTC_SHORT_TEMPVALUE)
				{
					Diagnostic_faultflag.ntc_closed_ckt = 1;

					gNTCshort_u8 |= (1<< (l_NTC_Index_u8 ));

					g_NTC_Short_recovery_mask_U8 |= (1U << l_NTC_Index_u8);
				}
			}

		for(l_NTC_Index_u8 = 5; l_NTC_Index_u8 < 7; l_NTC_Index_u8++)
		{
			if((Diagnostic_faultflag.ntc_closed_ckt == 1U) && (g_NTC_Temp_Celsius_fa[l_NTC_Index_u8] < AFE_NTC_SHORT_TEMPVALUE))
			{
				g_NTC_Short_recovery_mask_U8 &= ~(1U << l_NTC_Index_u8);
				gNTCshort_u8 &= ~(1<< (l_NTC_Index_u8));

			}
		}

		if(g_NTC_Short_recovery_mask_U8 == 0x00U)
		{
			Diagnostic_faultflag.ntc_closed_ckt = 0U;
		}

	}

	void NTC_open_circuit_check(void)
	{
		uint8_t l_NTC_Index_u8 = 0U;

		for(l_NTC_Index_u8 = 7; l_NTC_Index_u8 < 12; l_NTC_Index_u8++)
		{

			if(adc_value[l_NTC_Index_u8] > NTC_OPEN_CKT_ADCVALUE)
			{
				Diagnostic_faultflag.ntc_open_ckt = 1;

				gNTCopen_u8 |= (1<< (l_NTC_Index_u8 - MCU_NTC_OFFSET));

				g_NTC_Open_recovery_mask_U8 |= (1U << l_NTC_Index_u8 - MCU_NTC_OFFSET);
			}
		}

		for(l_NTC_Index_u8 = 7; l_NTC_Index_u8 < 12; l_NTC_Index_u8++)
		{
			if((Diagnostic_faultflag.ntc_open_ckt == 1U) && (adc_value[l_NTC_Index_u8] < NTC_OPEN_CKT_ADCVALUE))
			{
				g_NTC_Open_recovery_mask_U8 &= ~(1U << l_NTC_Index_u8- MCU_NTC_OFFSET);
				gNTCopen_u8 &= ~(1<< (l_NTC_Index_u8 - MCU_NTC_OFFSET));

			}
		}

		// Clear fault flag if all sensors recovered
		if(g_NTC_Open_recovery_mask_U8 == 0x00U)
		{
			Diagnostic_faultflag.ntc_open_ckt = 0U;
		}
	}

	void NTC_Short_circuit_check(void)
	{
		uint8_t l_NTC_Index_u8 = 0U;


		for(l_NTC_Index_u8 = 7; l_NTC_Index_u8 < 12; l_NTC_Index_u8++)
		{
			if(adc_value[l_NTC_Index_u8] < NTC_SHORT_CKT_ADCVALUE)
			{
				Diagnostic_faultflag.ntc_closed_ckt = 1;

				gNTCshort_u8 |= (1<< (l_NTC_Index_u8 - MCU_NTC_OFFSET));
				g_NTC_Short_recovery_mask_U8 |= (1U << l_NTC_Index_u8- MCU_NTC_OFFSET);
			}
		}

		for(l_NTC_Index_u8 = 7; l_NTC_Index_u8 < 12; l_NTC_Index_u8++)
		{
			if ((Diagnostic_faultflag.ntc_closed_ckt == 1U) && (adc_value[l_NTC_Index_u8] > NTC_SHORT_CKT_ADCVALUE))
			{
				g_NTC_Short_recovery_mask_U8 &= ~(1U << l_NTC_Index_u8- MCU_NTC_OFFSET);
				gNTCshort_u8 &= ~(1<< (l_NTC_Index_u8 - MCU_NTC_OFFSET));
			}
		}

		if(g_NTC_Short_recovery_mask_U8 == 0x00U)
			{
				Diagnostic_faultflag.ntc_closed_ckt = 0U;
			}
	}

	/*
								   |---------------------------------------------------------------------------|
							__________	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 	 |
								____	                /				/																		     |
													  /				  /											                                     |
								 |---------------|           |---|            |---------------------------------------- |
														 |--|>|---|   |--|<|---|
														DSG             CHG
	 */
	void DSGFET_open_circuit_check(void)
	{
		// when fets are on this function needs to be called
		uint8_t battery_voltage;
		battery_voltage=sumofcellvolt;

		DSG_FET(1);

		//read the junction voltage
		if(read_junction_voltage()>=30U){        // jucntion voltage present

			Diagnostic_faultflag.DSGFET_openckt=1;
		}
		else if(read_junction_voltage()<=10){  // jucntion voltge not present

			Diagnostic_faultflag.DSGFET_openckt=0;
		}
		else{

		}

	}

	void DSGFET_closed_circuit_check(void)
	{
		//when fets are off this function needs to be called
		// read the junction voltag
		if(read_junction_voltage()>=30){    // juction volgage

			Diagnostic_faultflag.DSGFET_closedckt=0;
		}
		else if(read_junction_voltage()<=10){  //juntion voltage not present

			Diagnostic_faultflag.DSGFET_closedckt=1;
		}
		else{

		}
	}


	void CHGFET_closed_circuit_check(void)
	{
		uint8_t packvoltage;
		packvoltage=BMSOpVoltage;

		// make only dsg fets on
		DSG_FET(1);
		CHG_FET(0);
		if(packvoltage<=10){
			//pack voltage not present
			Diagnostic_faultflag.CHGFET_closedckt=1;
		}
		else	{
			// pack voltage present
			Diagnostic_faultflag.CHGFET_closedckt=0;
		}
	}

	void CHGFET_open_circuit_check(void)
	{

		uint8_t packvoltage;
		packvoltage=BMSOpVoltage;

		// need to be check only when both fets are make both fets on
//		DSG_FET(1);
//		CHG_FET(1);

		if(packvoltage>=35){    // pack voltage present

			Diagnostic_faultflag.CHGFET_openckt=1;
		}
		else if(packvoltage<=10){  //pack voltage not present

			Diagnostic_faultflag.CHGFET_openckt=0;
		}
		else{

		}
	}

	void Precharge_Timeout(void)
	{



	}
	// need to be called after cell volt is measured
	void VsenseDisconnection()
	{
		uint8_t tmp=0,i;
		update_cell_voltage();
		for(i=0;i<14;i++){
			if((cell_volt[i]<=2 )&& (BattVoltage==sumofcellvolt)){
				tmp=1;
			}
			else{
				tmp =0;
			}

			Diagnostic_faultflag.VoltDisconnectionFault =Diagnostic_faultflag.VoltDisconnectionFault+tmp;
		}


	}
