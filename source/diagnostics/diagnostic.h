/*
 * diagnostic.h
 *
 *  Created on: Nov 18, 2022
 *      Author: electricals
 */

#ifndef DIAGNOSTICS_DIAGNOSTIC_H_
#define DIAGNOSTICS_DIAGNOSTIC_H_
#include "main.h"

#define AFE_NTC_OPEN_TEMPVALUE   -61.0f
#define AFE_NTC_SHORT_TEMPVALUE  165.0f
#define MCU_NTC_OFFSET           7
#define AFE_NTC_OFFSET           5
#define NTC_OPEN_CKT_ADCVALUE    4000U
#define NTC_SHORT_CKT_ADCVALUE   300U

 typedef struct {
	uint8_t ntc_open_ckt:1;
	uint8_t ntc_closed_ckt:1;
	uint8_t DSGFET_openckt:1;
	uint8_t CHGFET_openckt:1;
	uint8_t DSGFET_closedckt:1;
	uint8_t CHGFET_closedckt:1;
	uint8_t VoltDisconnectionFault;
	uint8_t BusBar_Diconnection;


 }st_Diagnostic_faultflag;

extern  st_Diagnostic_faultflag Diagnostic_faultflag;
extern volatile uint8_t gNTCopen_u8 ;
extern volatile uint8_t gNTCshort_u8 ;

extern void DSGFET_open_circuit_check(void);
extern void DSGFET_closed_circuit_check(void);
extern void CHGFET_open_circuit_check(void);
extern void CHGFET_open_circuit_check(void);
extern void CHGFET_closed_circuit_check(void);
extern void Precharge_Timeout(void);
extern void VsenseDisconnection(void);
void AFE_NTC_open_circuit_check();
void AFE_NTC_short_circuit_check();
void NTC_open_circuit_check(void);
void NTC_Short_circuit_check(void);

#endif /* DIAGNOSTICS_DIAGNOSTIC_H_ */
