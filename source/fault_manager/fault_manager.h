/*
 * fault_handler.h
 *
*/

#ifndef FAULT_HANDLER_H_
#define FAULT_HANDLER_H_

#include "main.h"

#define TIMOUT 50

#define FAULT_CODE_001 0u
#define FAULT_CODE_002 1U
#define FAULT_CODE_003 2U
#define FAULT_CODE_004 3U
#define FAULT_CODE_005 4U
#define FAULT_CODE_006 5U
#define FAULT_CODE_007 6U
#define FAULT_CODE_008 7U
#define FAULT_CODE_009 8U
#define FAULT_CODE_010 9U
#define FAULT_CODE_011 10U

#define FAULT_LOG_QUEUE_SIZE 80

typedef enum{
	stateFault_IDLE,
	stateFault_READ,
	stateFault_WRITE
}faultState_t;

//#pragma pack(1)
typedef struct{
	uint8_t min;
	uint8_t hr;
	uint8_t date;
	uint8_t month;
	uint8_t year;
}stFaulttimeStamp_t;

//#pragma pack(1)
typedef struct{
	uint16_t error_code;
	uint8_t err_occurrance ;
	uint16_t err_counter ;
	stFaulttimeStamp_t stFaulttimeStamp;
}stFaultErrCode_t;

//#pragma pack(1)
typedef struct{
	uint16_t error_code;
	stFaulttimeStamp_t stFaulttimeStamp;
}stFaultRecCode_t;

/*typedef union {
	 //9 BYTES
	uint8_t FaultBuffer[4];
	uint64_t flashFaultBuffer;  //8 BYTE
}unFaultErrCode_t;
*/

void TimeoutTimer(uint32_t prev);
extern stFaultErrCode_t stFaultCode;
//extern stFaultRecCode_t stFaultRecCode_t;


#endif /* FAULT_HANDLER_FAULT_HANDLER_H_ */


