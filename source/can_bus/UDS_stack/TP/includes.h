#ifndef __INCLUDES_H__
#define __INCLUDES_H__

/*common_types.h define uint32/sint32...*/
//#include "cstdint"
//#include "cpu.h"

#include "common_types.h"
//#include "toolchain.h"
//#include "autolibc.h"
#include "stdint.h"
/*user_config.h is used define macro for application.*/
#include "user_config.h"

/****************************Bootloader version***************************/
#define BOOTLOADER_VERSION "V1.0"
/********************************************************************/

/****************************ASSERT and DEBUG IO/TIMER*******************/
#if defined (EN_ASSERT) || defined (EN_DEBUG_TIMER) || defined (EN_DEBUG_PRINT)
//#include "bootloader_debug.h"
#endif

#ifdef EN_ASSERT
#define ASSERT(xValue)\
do{\
	if(xValue)\
	{\
		while(1){}\
	}\
}while(0)

#define ASSERT_Printf(pString, xValue)\
do{\
	if(FALSE != xValue)\
	{\
		DebugPrintf(pString);\
	}\
}while(0)

#define ASSERT_DebugPrintf(pString, xValue)\
do{\
	if(FALSE != xValue)\
	{\
		DebugPrintf((pString));\
		while(1u){}\
	}\
}while(0)
#else
#define ASSERT(xValue)
#define ASSERT_Printf(pString, xValue)
#define ASSERT_DebugPrintf(pString, xValue)
#endif
/************************************************************/

/************************Debug config**************************/
#ifdef EN_DEBUG_FLS_MODULE
#define FLSDebugPrintf printf //DebugPrintf
#else
#define FLSDebugPrintf(fmt, args...)
#endif

#ifdef EN_UDS_DEBUG
#define UDSDebugPrintf DebugPrintf
#else
#define UDSDebugPrintf(fmt, args...)
#endif

#ifdef EN_TP_DEBUG
#define TPDebugPrintf printf //DebugPrintf
#else
#define TPDebugPrintf(fmt, args...)
#endif

#ifdef EN_APP_DEBUG
#define APPDebugPrintf printf//DebugPrintf
#else
#define APPDebugPrintf(fmt, args...)
#endif

#ifdef EN_DEBUG_FIFO
#define FIFODebugPrintf DebugPrintf
#else
#define FIFODebugPrintf(fmt, args...)
#endif


/***********************************************************/

/******************TP enable and define message ID****************/

/*TP enable check*/
#if (defined EN_CAN_TP) 
#if (defined EN_LIN_TP) || (defined EN_ETHERNET_TP) || (defined EN_OTHERS_TP)
#error "Please check multi TP was enabled!"
#endif

#elif defined EN_LIN_TP
#if (defined EN_CAN_TP) ||  (defined EN_ETHERNET_TP) || (defined EN_OTHERS_TP)
#error "Please check multi TP was enabled!"
#endif

#elif defined  EN_ETHERNET_TP
#if (defined EN_CAN_TP) || (defined EN_LIN_TP) || (defined EN_OTHERS_TP)
#error "Please check multi TP was enabled!"
#endif

#elif defined EN_OTHERS_TP
#if (defined EN_CAN_TP) || (defined EN_LIN_TP) || (defined EN_ETHERNET_TP)
#error "Please check multi TP was enabled!"
#endif

#else
#error "Please enable one TP (EN_CAN_TP/EN_LIN_TP/EN_ETHERNET_TP/EN_OTHERS_TP)"
#endif

typedef uint32_t uint32;
typedef uint16_t uint16;
typedef uint8_t uint8;
/***********************************************************/

#endif /*__INCLUDES_H__*/

/************************End file********************************/

