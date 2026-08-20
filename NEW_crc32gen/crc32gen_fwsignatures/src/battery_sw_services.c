#include "battery_sw_services.h"
#include "can_service.h"
#include "mc_mgt.h"
uint8_t discharge_state,charge_state;

uint8_t running_battery=0;
uint8_t port_battery_connection_status=1;
uint8_t Qdock_port_timeout=0;
extern uint8_t BMSF_Charging_en_status,BMSF_Discharging_en_Status;
extern uint8_t BMSP_Charging_en_status,BMSP_Discharging_en_Status;
extern uint8_t SOC;
BP_transition_info BP_transition_info_V;

 uint8_t transition_FB_PB_status,transition_PB_FB_status;
extern message_10 message_10_V;
uint8_t FB_soc=0,PB_soc=0;

uint16_t Feedback_ADC_Dock=10;//make this global later dock Is off then it reads 5V

uint8_t switch_FBP_to_PBP(void)
{	
	uint8_t transition_FBP_to_PBPstatus=0;
	
	//if((BMSF_Charging_en_status==1)&&(BMSF_Discharging_en_Status==1)&&(BMSP_Charging_en_status==0)&&(BMSP_Discharging_en_Status==0))
	//{
		//if(Feedback_ADC_Dock>=0)
		//{
			
			if(BP_transition_info_V.BP_transition.start__stop_transition_FB_PB==0)
			{
				BP_transition_info_V.BP_transition.DSG_FB = 1;
				BP_transition_info_V.BP_transition.CHG_FB =1;
				BP_transition_info_V.BP_transition.DSG_PB=0;
				BP_transition_info_V.BP_transition.CHG_PB =0;
				BP_transition_info_V.BP_transition.start__stop_transition_FB_PB=1;//send Over CAN
				BP_transition_info_V.BP_transition.start__stop_transition_PB_FB=0;
				BP_transition_info_V.BP_transition.Dock_port=0;
				
			}
			

			//Write_GPIO(8,11,1);
			//Feedback_ADC_Dock=0;//remove this later
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PB
		//}
		if(Feedback_ADC_Dock==0)//Feedback on ADC (if ON 0V off 5V BCM will read this data)
		{
			BP_transition_info_V.BP_transition.CHG_FB=0;//send Over CAN
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PB
		}
	
		if(BMSF_Charging_en_status==0)//revd oer CAN//if(BMSF_Charging_en_status==1)
		{
			BP_transition_info_V.BP_transition.DSG_PB=1;//send Over CAN
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PB
		}
		if(BMSP_Discharging_en_Status==1)//revd oer CAN
		{
			BP_transition_info_V.BP_transition.DSG_FB=0;//send Over CAN
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PB
		}
		if(BMSF_Discharging_en_Status==0)//revd oer CAN
		{
			BP_transition_info_V.BP_transition.CHG_PB=1;//send Over CAN
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PBs
		}
		if(BMSP_Charging_en_status==1)//revd oer CAN
		{
			BP_transition_info_V.BP_transition.start__stop_transition_FB_PB=0;//send Over CAN
			//CAN_SendMessage(BP_transition_info_V.transition_data,0XFFF4,1);//transition FB_PBs
			transition_FBP_to_PBPstatus=1;
			running_battery=1;
		}
		
		//test
		if(BP_transition_info_V.BP_transition.start__stop_transition_FB_PB==1)
		{
			Feedback_ADC_Dock=0;
		}
		
		
	//}
	CAN_SendMessage(BP_transition_info_V.Transition_Data,0XFFF4,1);////transition FB_PB
	return transition_FBP_to_PBPstatus;
}


uint8_t switch_PBP_to_FBP(void)
{
	uint8_t transition_PBP_to_FBPstatus=0;
	uint16_t Feedback_ADC_Dock=0;//make this global later
	//if((BMSF_Charging_en_status==0)&&(BMSF_Discharging_en_Status==0)&&(BMSP_Charging_en_status==1)&&(BMSP_Discharging_en_Status==1))
	//{
		if(BP_transition_info_V.BP_transition.start__stop_transition_FB_PB==0)//send Over CAN
		{
				BP_transition_info_V.BP_transition.DSG_FB = 0;
				BP_transition_info_V.BP_transition.CHG_FB =0;
				BP_transition_info_V.BP_transition.DSG_PB=1;
				BP_transition_info_V.BP_transition.CHG_PB =1;
				BP_transition_info_V.BP_transition.start__stop_transition_FB_PB=1;//send Over CAN
				BP_transition_info_V.BP_transition.start__stop_transition_PB_FB=0;
				BP_transition_info_V.BP_transition.Dock_port=0;
		}
		else
		{
			BP_transition_info_V.BP_transition.CHG_PB=0;//send Over CAN
		}
		
		if(BMSP_Charging_en_status==0)//revd oer CAN
		{
			BP_transition_info_V.BP_transition.DSG_FB=1;//send Over CAN
		}
		if(BMSF_Discharging_en_Status==1)
		{
			BP_transition_info_V.BP_transition.DSG_PB=0;//send Over CAN
		}
		if(BMSP_Discharging_en_Status==0)
		{
			BP_transition_info_V.BP_transition.CHG_FB=1;
		}
		if(BMSF_Charging_en_status==1)//revd oer CAN
		{
			//Write_GPIO(8,11,0);
			Feedback_ADC_Dock=4050;//remove this later
		}
		if(Feedback_ADC_Dock>=4000)
		{
			BP_transition_info_V.BP_transition.start__stop_transition_FB_PB=0;
			transition_PBP_to_FBPstatus=1;
			running_battery=1;
		}
	//}
	CAN_SendMessage(BP_transition_info_V.Transition_Data,0XFFF4,1);
	return transition_PBP_to_FBPstatus;
	
}
void no_transition(void)
{
	//TBD Send over CAN
	
	
}

void battery_pack_transition(void)
{
	
	if((BMSF_Discharging_en_Status==1)&&(BMSP_Discharging_en_Status==0))//if((BMSF_Charging_en_status==0)&&(BMSF_Discharging_en_Status==0)&&(BMSP_Charging_en_status==1)&&(BMSP_Discharging_en_Status==1))
	{
		switch_FBP_to_PBP();
	}
	else if((BMSF_Discharging_en_Status==0)&&(BMSP_Discharging_en_Status==1))
	{
		switch_PBP_to_FBP();
	}
	else
	{
		//no_transition();
		;
	}
	
	
}


void check_PBP_presence(void)
{
	if(port_battery_connection_status==1)
	{
		battery_pack_transition();
	}
	else if(SOC>20)//here SOC_FB 20 can be changed later
	{
		//discharge_from_FB();
	}
	else
	{
		//no_discharge();
	}
	
}

void check_for_SOC(void)
{
	
	if(port_battery_connection_status==1)
	{
		if((FB_soc>=5)&&(FB_soc<=20))
		{
			// change mode to eco 
			message_10_V.st_var_message_10.BCM_ModeCommand=ECO;
	
		}
		else if((FB_soc<5)&&(PB_soc>=5&&PB_soc<=100))
		{
			// change mode to eco and then switch the Bp
			message_10_V.st_var_message_10.BCM_ModeCommand=ECO;
			//if(transition_FB_PB_status==0)
			{
				transition_FB_PB_status=switch_FBP_to_PBP();
			}
			
		}
		else if((PB_soc<5)&&(FB_soc<5))
		{
			//ig=0
			message_10_V.st_var_message_10.Ignition_Command=0;
			// or put to crawl mode
			//Indicate on HMI to charge PB & fB
			
		}
//		else if(FB_soc>=75)
//		{
//			switch_PBP_to_FBP();
//		}
		else
		{
			;
		}
		
		
	}
	else
	{
		if(FB_soc<5)
		{
			//Ig=0;
			message_10_V.st_var_message_10.Ignition_Command=0;
			// or put to crawl mode
			//Indicate on HMI to charge fB
		}
		else if((FB_soc>=5)&&(FB_soc<=20))
		{
			// change mode to eco 
			message_10_V.st_var_message_10.BCM_ModeCommand=ECO;
		}
		else
		{
			;
		}
		
	}
	
}