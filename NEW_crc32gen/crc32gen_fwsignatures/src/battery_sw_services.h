#ifndef BATTERY_SW_SERVICES_H_
#define	BATTERY_SW_SERVICES_H_

#include "r_cg_macrodriver.h"



typedef union 
{
	 struct Transition
	 {
		uint8_t start__stop_transition_FB_PB:1;
		uint8_t start__stop_transition_PB_FB:1;
		uint8_t CHG_FB:1;
		uint8_t CHG_PB:1;
		uint8_t DSG_FB:1;
		uint8_t DSG_PB:1;
		uint8_t Dock_port:1;
	
}BP_transition;
	unsigned char transition_data[8];
	uint64_t Transition_Data;
}BP_transition_info;



#endif