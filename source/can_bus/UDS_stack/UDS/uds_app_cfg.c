#include "main.h"
#include "cmsis_os.h"
#include "uds_app_cfg.h"
#include "TP.h"
#include "can_tp.h"
#include "current.h"
#include "companion.h"
#include "flash_manager.h"
#include "uds_security.h"
#include "current.h"
#include "state_machine.h"
#include "masterConfig.h"
//#include "W25Qx.h"
/*
#include "fcl_cfg.h"
#include "r_sb_boot_config.h"
 */
extern uint8_t Fota_flag;
extern uint8_t NRC_flag;
extern INA_Registers_Typdef ina;

extern uint64_t Error_current_pt1;
extern uint64_t Error_current_pt2;
extern uint64_t Error_current_pt3;
extern uint64_t Error_current_pt4;
extern uint64_t Error_current_pt5;
extern uint64_t Error_current_pt6;
extern uint64_t Error_current_pt7;
extern uint64_t Error_current_pt8;

extern float offset_current;

extern _Bool cal_flag;




uint64_t Error_voltage_pt1;
uint64_t current_value;
uint8_t latchdelay;
uint32_t TempOffset_Current;
#if 0
#include "fls_app.h"
#include "boot.h"
#include "watchdog_hal.h"
#include "uds_alg_hal.h"
#endif
uint64_t FW_signature1=0x0111022233034404;
typedef struct
{
	uint32 StartAddr;         /*data start address*/
	uint32 DataLen;           /*data len*/
} tDowloadDataInfo;

/*define security access info*/
typedef struct
{
	uint8 SubfunctionNumber;    /*subfunction number*/
	uint8 RequestSession;       /*request session*/
	uint8 RequestIDMode;        /*request id mode*/
	uint8 RequestSecurityLevel; /*request security level*/
	void (*pfRoutine)(void);    /*routine*/
} tSecurityAccessInfo;

/*define write data subfunction*/
typedef struct
{
	uint8 Subfunction;      /*subfunction*/
	uint8 RequestSession;   /*request session*/
	uint8 RequestIdMode;    /*request id mode*/
	uint8 RequestLevel;     /*request level*/
	void (*pfRoutine)(void);/*routine*/
} tWriteDataByIdentifierInfo;

typedef enum
{
	ERASE_MEMORY_ROUTINE_CONTROL,       			/*check erase memory routine control*/
	CHECK_SUM_ROUTINE_CONTROL,       			   /*check sum routine control*/
	CHECK_DEPENDENCY_ROUTINE_CONTROL, 			  /*check dependency routine control*/
	RESET_FAULTLATCH,		/*check reset fault latch*/
	CHANGE_CANTP_BS_FC,		 /*FOTA POC*/
	AFECALIBRATION_START,
	AFECALIBRATION_STOP/*AFE CALIBRATION*/
} tCheckRoutineCtlInfo;

#define DOWLOAD_DATA_ADDR_LEN (4u)      /*dowload data addr len*/
#define DOWLOAD_DATA_LEN (4u)           /*dowload data len*/

/*support function/physical ID request*/
#define ERRO_REQUEST_ID (0u)             /*received ID failled*/
#define SUPPORT_PHYSICAL_ADDR (1u << 0u) /*support physical ID request */
#define SUPPORT_FUNCTION_ADDR (1u << 1u)  /*support function ID request*/

/***** Simple Energy *****/
/**FOTA*/
uint64_t gu_version;

 uint8_t CURRENT_FW_APP_VERSION[16]=MASTER_CONFIGURATION_VERSION;//"BMSF0111";

uint8_t CURRENT_HW_VERSION[2];

uint32 ReceivedCrc = 0u;
uint32 Bin_file_size = 0u;
/****Simple Energy*****/

#define CRC_SEED                 0xFFFFFFFF
#define BUILD_TIME_CRC_LOCATION  0x8077FFC      //CHANGED512
#define FLASH_SIZE_1              BUILD_TIME_CRC_LOCATION

/*********************************************************/
/***********************UDS App Const configuration Information************************/
typedef struct
{
	uint8 CalledPeriod;         /*called uds period*/
	/*security request count. If over this security request count, locked server some time.*/
	uint8 SecurityRequestCnt;
	tUdsTime xLockTime;         /*lock time*/
	tUdsTime xS3Server;         /*s3 server time. */
} tUdsTimeInfo;

/* UDS time control information config table*/
const static tUdsTimeInfo gs_stUdsAppCfg =
{
		1u,
		3u,
		10000u,
		5000u
};

/*uds app time to count*/
#define UdsAppTimeToCount(xTime) ((xTime) / gs_stUdsAppCfg.CalledPeriod)

/*get UDS s3 watermark timer. return s3 * S3_TIMER_WATERMARK_PERCENT / 100*/
uint32 UDS_GetUDSS3WatermarkTimerMs(void)
{
	const uint32 watermarkTimerMs = (gs_stUdsAppCfg.xS3Server * S3_TIMER_WATERMARK_PERCENT) / 100u;

	return (uint32)watermarkTimerMs;
}

#ifdef EN_DELAY_TIME
typedef struct
{
	boolean isReceiveUDSMsg;
	uint32 jumpToAPPDelayTime;
} tJumpAppDelayTimeInfo;

static tJumpAppDelayTimeInfo gs_stJumpAPPDelayTimeInfo = {FALSE, 0u};
#endif

/*********************************************************/
/***********************UDS Information************************/

/**********************UDS Information Static function************************/
static tUdsTime GetUdsS3ServerTime(void);

static void SubUdsS3ServerTime(tUdsTime i_SubTime);

static tUdsTime GetUdsSecurityReqLockTime(void);

static void SubUdsSecurityReqLockTime(tUdsTime i_SubTime);

//Simple Energy
void Read_Boot_flag();
void Change_Boot_flag();
void Flash_write_Data(uint32_t Flash_write_Start_Address, uint8_t *uData_msg,uint32_t uData_len);
uint32_t Flash_write_Start_Address;
/***/


/***********************UDS Information Static Global value************************/
/* UDS support Session mode?��RequestId and Security level config */
tUdsInfo gs_stUdsInfo =
{
		DEFALUT_SESSION,
		ERRO_REQUEST_ID,
		NONE_SECURITY,
		0u,
		0u,
};

static tUdsTime GetUdsS3ServerTime(void)
{
	return (gs_stUdsInfo.xUdsS3ServerTime);
}

static void SubUdsS3ServerTime(tUdsTime i_SubTime)
{
	gs_stUdsInfo.xUdsS3ServerTime -= i_SubTime;
}

static tUdsTime GetUdsSecurityReqLockTime(void)
{
	return (gs_stUdsInfo.xSecurityReqLockTime);
}

static void SubUdsSecurityReqLockTime(tUdsTime i_SubTime)
{
	gs_stUdsInfo.xSecurityReqLockTime -= i_SubTime;
}

/*Is security request lock timeout?*/
static uint8 IsSecurityRequestLockTimeout(void)
{
	uint8 status = 0u;

	if(gs_stUdsInfo.xSecurityReqLockTime)
	{
		status = TRUE;
	}
	else
	{
		status = FALSE;
	}

	return status;
}

/***********************UDS Information Global function************************/
/*set current request id  SUPPORT_PHYSICAL_ADDR/SUPPORT_FUNCTION_ADDR */
#define SetRequestIdType(xRequestIDType) (gs_stUdsInfo.RequsetIdMode = (xRequestIDType))

/*restart s3server time*/
void RestartS3Server(void)
{
	gs_stUdsInfo.xUdsS3ServerTime = UdsAppTimeToCount(gs_stUdsAppCfg.xS3Server);
}

/*set currrent session mode. DEFAULT_SESSION/PROGRAM_SESSION/EXTEND_SESSION */
void SetCurrentSession(const uint8 i_SerSessionMode)
{
	gs_stUdsInfo.CurSessionMode = i_SerSessionMode;
}

/*********************************************************/
/**********************UDS service configuration and function************************/

/**********************UDS service correlation subfunction define************************/
/*app memcopy*/
static void AppMemcopy(const void *i_pvSource, const uint8 i_CopyLen, void *o_pvDest);

/*app memset*/
static void AppMemset(const uint8 i_SetValue, const uint16 i_Len, void *m_pvSource);


/*FOTA*/
static uint8 IsChangeBS_FCRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg);

static void RDBID(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);
/***/

/*check routine control right?*/
static uint8 IsCheckRoutineControlRight(const tCheckRoutineCtlInfo i_eCheckRoutineCtlId,
		const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is erase memory routine control?*/
static uint8 IsEraseMemoryRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is check sum routine control?*/
static uint8 IsCheckSumRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is check programming dependency?*/
static uint8 IsCheckProgrammingDependency(const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is check reset latch flag*/
static uint8 IsCheckResetLatch(const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is check afe calibration */
#if AFE_ROUTINECONTROL
static uint8_t IsCheckAFECalibrationStart(const tUdsAppMsgInfo *m_pstPDUMsg);
static uint8_t IsCheckAFECalibrationStop(const tUdsAppMsgInfo *m_pstPDUMsg);
#endif
/*Is write fingerprint right?*/
static uint8 IsWriteFingerprintRight(const tUdsAppMsgInfo *m_pstPDUMsg);

/*Is download data address valid?*/
static uint8 IsDownloadDataAddrValid(const uint32 i_DataAddr);

/*Is dowload data len valid?*/
static uint8 IsDownloadDataLenValid(const uint32 i_DataLen);

/*Is dowload data len valid?*/
static uint8 IsDownloadDataLenValid(const uint32 i_DataLen);

/*check random is right?*/
static uint8 IsReceivedKeyRight(const uint8 *i_pReceivedKey,
		const uint8 *i_pTxSeed,
		const uint8 KeyLen);

/*do check sum. If check sum right return TRUE, else return FALSE.*/
static void DoCheckSum(uint8 i_TxStatus);

/*do erase flash*/
static void DoEraseFlash(uint8 i_TxStatus);

/*do check programming dependency*/
static uint8 DoCheckProgrammingDependency(void);

/*do response checksum*/
static void DoResponseChecksum(uint8 i_Status);

/*do erase flash response*/
static void DoEraseFlashResponse(uint8 i_Status);

/* When do uds service need more time, need call the funciton */
static void RequestMoreTime(const uint8 UDSServiceID, void (*pcallback)(uint8));

/* Latch Reset*/
static void DoResetFaultLatch(uint8 Txstatus);

/* AFE Calibration*/
#if AFE_ROUTINECONTROL
static void DoAFECalibrationStart(uint8 Txstatus);
static void DoAFECalibrationStop(uint8 Txstatus);
#endif
/*do reset mcu*/
static void DoResetMCU(uint8 i_Txstatus);

/******************************UDS service main function define***************************************/

static void DoAFECALIB(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);
/*dig session*/
static void DigSession(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*control DTC setting*/
static void ControlDTCSetting(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*communication control*/
static void CommunicationControl(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*security access*/
static void SecurityAccess(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*write data by identifier*/
static void WriteDataByIdentifier(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*request download*/
//static void RequestDownload(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*transfer data*/
static void TransferData(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*request transfer exit*/
static void RequestTransferExit(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*routine control*/
static void RoutineControl(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*reset ECU*/
static void ResetECU(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/* calibration*/

static void Calibration(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/*Tester present service*/
static void TesterPresent(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg);

/***********************UDS service Static Global value************************/
/*dig serverice config table*/
const static tUDSService gs_astUDSService[] =
{
		/*diagnose mode control*/
		{
				0x10u,
				DEFALUT_SESSION | PROGRAM_SESSION | EXTEND_SESSION|CALIBRATION_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				DigSession
		},

		/*communication control*/
		{
				0x28u,
				DEFALUT_SESSION | PROGRAM_SESSION | EXTEND_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				CommunicationControl
		},

		/*control DTC setting*/
		{
				0x85u,
				DEFALUT_SESSION | PROGRAM_SESSION | EXTEND_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				ControlDTCSetting
		},

		/*security access*/
		{
				0x27u,
				PROGRAM_SESSION|CALIBRATION_SESSION|EXTEND_SESSION,
				SUPPORT_PHYSICAL_ADDR,
				NONE_SECURITY,
				SecurityAccess
		},

		/*write data by identifier*/
		{
				0x2Eu,
				PROGRAM_SESSION|CALIBRATION_SESSION,
				SUPPORT_PHYSICAL_ADDR,
				SECURITY_LEVEL_1,
				WriteDataByIdentifier
		},

		/*	request download data //sIMPLE ENERGY
	{
	    0x34u,
	    PROGRAM_SESSION,
	    SUPPORT_PHYSICAL_ADDR,
	    SECURITY_LEVEL_1,
	    RequestDownload
	},*/

		//transter data//sIMPLE ENERGY
		{
				0x36u,
				PROGRAM_SESSION,
				SUPPORT_PHYSICAL_ADDR,
				SECURITY_LEVEL_1,
				TransferData
		},

		/*request exit transfer data*/
		{
				0x37u,
				DEFALUT_SESSION,
				SUPPORT_PHYSICAL_ADDR,
				NONE_SECURITY,
				RequestTransferExit
		},

		/*routine control*/
		{
				0x31u,
				PROGRAM_SESSION,
				SUPPORT_PHYSICAL_ADDR,
				SECURITY_LEVEL_1,
				RoutineControl
		},

		/* FOTA Read*/
		{
				0x22u,
				DEFALUT_SESSION | PROGRAM_SESSION | EXTEND_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				RDBID
		},

		/*reset ECU*/
		{
				0x11u,
				DEFALUT_SESSION |PROGRAM_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				ResetECU
		},

		/*diagnose mode control*/
		{
				0x3Eu,
				DEFALUT_SESSION | PROGRAM_SESSION | EXTEND_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				TesterPresent
		},


		{
				0x24u,    /*read scaling data by identifier*/
				CALIBRATION_SESSION,
				SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
				NONE_SECURITY,
				Calibration
		},


	{
		 0x3Du,     //*read scaling data by identifier*/
		 DEFALUT_SESSION,
		 SUPPORT_PHYSICAL_ADDR | SUPPORT_FUNCTION_ADDR,
		 NONE_SECURITY,
		 DoAFECALIB
	}





};

/*uds servie sub function config table*/

/*FOTA*/
/*Change Block size of CANTP*/
const static uint8 gs_aChange_Bs_FCId[] = {0x31u, 0x03u};


/*erase memory routine cotnrol ID*/
const static uint8 gs_aEraseMemoryRoutineControlId[] = {0x31u, 0x01u, 0xFFu, 0x00u};

/*check sum routine control ID*/
const static uint8 gs_aCheckSumRoutineControlId[] = {0x31u, 0x01u,0xF0,0X00};

/*check programming dependency*/
const static uint8 gs_aCheckProgrammingDependencyId[] = {0x31u, 0x04u};

/*check Reset latch dependency*/
const static uint8 gs_aResetFaultLatchId[] = {0x31u, 0x00u,0x10,0x00};

/*afe calibration routine control*/

#if AFE_ROUTINECONTROL
const static uint8_t gs_aAFECalibrationStart[]= {0x31,0x01,0x05,0x00};
const static uint8_t gs_aAFECalibrationStop[]= {0x31,0x02,0x05,0x00};
#endif
/*write fingerprint id*/
const static uint8 gs_aWriteFingerprintId[] = {0x2Eu, 0xF1u, 0x5Au};

/**********************UDS service correlation main function realizing************************/


static void DoAFECALIB(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Ret = TRUE;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);
	uint8 RequestSubfunction = 0u;

	RequestSubfunction =  m_pstPDUMsg->aDataBuf[1u];
	/*set send postive message*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
		m_pstPDUMsg->xDataLen = 2u;

	switch(RequestSubfunction)
		{
		case 0x01u :

			DoAFECalibrationStart(1);
			break;

		case 0x02u :
			DoAFECalibrationStop(1);
			break;


		default :
			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
			break;
		}
}
/*dig session*/
static void DigSession(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction = 0u;

	printf("DigSession\r\n");

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RequestSubfunction =  m_pstPDUMsg->aDataBuf[1u];

	/*set send postive message*/
	m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
	m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
	m_pstPDUMsg->xDataLen = 6u;

	/*sub function*/
	switch(RequestSubfunction)
	{
	case 0x01u :  /*default mode*/
	case 0x81u :
		SetCurrentSession(DEFALUT_SESSION);

		if(0x81u == RequestSubfunction)
		{
			m_pstPDUMsg->xDataLen = 0u;
		}

		break;

	case 0x02u :  /*program mode*/
	case 0x82u :
		SetCurrentSession(PROGRAM_SESSION);

		if(0x82u == RequestSubfunction)
		{
			m_pstPDUMsg->xDataLen = 0u;
		}

		/*restart s3server time*/
		RestartS3Server();

		break;

	case 0x03u :  /*extend mode*/
	case 0x83u :
		SetCurrentSession(EXTEND_SESSION);

		if(0x83u == RequestSubfunction)
		{
			m_pstPDUMsg->xDataLen = 0u;
		}

		/*restart s3server time*/
		RestartS3Server();
		break;

	case 0x04u :  /*extend mode*/
	case 0x84u :
		SetCurrentSession(CALIBRATION_SESSION);

		if(0x84u == RequestSubfunction)
		{
			m_pstPDUMsg->xDataLen = 0u;
		}

		/*restart s3server time*/
		RestartS3Server();
		break;

	default :
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
		break;
	}
}


//FOTA
static void RDBID(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{/**/
	/*uint64_t version;
	uint64_t *pointer;*/
	/**/
	uint8_t j=0;
	uint8 Ret = TRUE;

	uint8 RequestSubfunction1 = 0u;

	uint8 RequestSubfunction2 = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);

	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	if(TRUE == Ret)

	{

		//Flash_SetNextDownloadStep(FL_CHECKSUM_STEP);
		RequestSubfunction1=m_pstPDUMsg->aDataBuf[1u];
		RequestSubfunction2=m_pstPDUMsg->aDataBuf[2u];
		/*tranmitted postive message.*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction1;
		m_pstPDUMsg->aDataBuf[2u] = RequestSubfunction2;

		m_pstPDUMsg->xDataLen = 3u;

		if(RequestSubfunction1==0xF1)

		{

			switch(RequestSubfunction2)

			{

			case 0x95u :/*Firmware version*/

				m_pstPDUMsg->xDataLen = 19u;

				for(j=0;j<16;j++)
				{
					m_pstPDUMsg->aDataBuf[j+3u] = CURRENT_FW_APP_VERSION[j];
				}

				break;



			case 0x8C :/*Serial number*/

				m_pstPDUMsg->xDataLen = 19u;

				for(int i=0;i<16;i++)

				{

					m_pstPDUMsg->aDataBuf[i+3]=DataFlashValues.SerialNumber[i];

				}

				break;

			case 0x91:

				m_pstPDUMsg->xDataLen = 5u;

				for(j=0;j<2;j++)
				{
					m_pstPDUMsg->aDataBuf[j+3u] = CURRENT_HW_VERSION[j];
				}

				break;

			default :

				SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);

				break;

			}

		}



		else if(RequestSubfunction1==0xFD)

		{

			uint32_t  DataFlashValuesTmp;
			switch(RequestSubfunction2)

			{

			case 0x00u :/*Boot version */

				Read_Boot_flag();

				m_pstPDUMsg->xDataLen = 4u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)gu_version;
				break;
#if 0
			case 0x70u :/*0.8A */

							//Read_Boot_flag();

							m_pstPDUMsg->xDataLen = 6u;
							DataFlashValuesTmp=(uint32_t )DataFlashValues.Calibfactors.Calib_Discharge.offset*1000;
							m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValuesTmp;
							m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValuesTmp>>8);
							m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValuesTmp>>16);
							break;

			case 0x02u :/*0.8A */

						//Read_Boot_flag();

						m_pstPDUMsg->xDataLen = 6u;

						m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1;
						m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1>>8);
						m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1>>16);
						break;

			case 0x03u :/*2.4A */

						m_pstPDUMsg->xDataLen = 6u;

						m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2;
						m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2>>8);
						m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2>>16);


									break;
			case 0x04u :/*4.6A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3>>16);

			case 0x05u :/*10A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4>>16);

				break;
			case 0x06u :/*40A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5>>16);

				break;

			case 0x07u :/*100A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6>>16);

				break;
			case 0x08u :/*150A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7>>16);

				break;

			case 0x09u :/*200A */

				m_pstPDUMsg->xDataLen = 6u;

				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8;
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8>>8);
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8>>16);

				break;
#endif
			case 0x69u :/*Battery Used*/

				/*Battery Used status*/

				break;



			default :

				SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
				break;
			}
		}
		else
		{

			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);



		}

	}



	else

	{

		// Flash_InitDowloadInfo();

	}
}


/***/
static void Calibration(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	/**
			uint64_t version;
			uint64_t *pointer;
	 */
	uint8 Ret = TRUE;
	uint8 RequestSubfunction1 = 0u;
	uint8 RequestSubfunction2 = 0u;
	uint8 RequestSubfunction3 = 0u;
	uint8 RequestSubfunction4 = 0u;
	uint8 RequestSubfunction5 = 0u;
	uint8 RequestSubfunction6 = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	if(TRUE == Ret)

	{
		//Flash_SetNextDownloadStep(FL_CHECKSUM_STEP);
		RequestSubfunction1=m_pstPDUMsg->aDataBuf[1u];
		RequestSubfunction2=m_pstPDUMsg->aDataBuf[2u];
		RequestSubfunction3=m_pstPDUMsg->aDataBuf[3u];
		RequestSubfunction4=m_pstPDUMsg->aDataBuf[4u];
		RequestSubfunction5=m_pstPDUMsg->aDataBuf[5u];
		RequestSubfunction6=m_pstPDUMsg->aDataBuf[6u];
		//RequestSubfunction7=m_pstPDUMsg->aDataBuf[7u];

		/*transmitted positive message.*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction1;
		m_pstPDUMsg->aDataBuf[2u] = RequestSubfunction2;
		m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;	/*Float 1*/
		m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;	/*Float 2*/
		m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;	/*Float 3*/
		m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;	/*float 4*/

		//m_pstPDUMsg->xDataLen = 3u;

		if(RequestSubfunction1==0xFD)// 0xFD00 – 0xFEFF SystemSupplierSpecific
		{		//uint64_t current_value;
			switch(RequestSubfunction2)
			{
			case 0x01u :/*default mode*/

				cal_flag=1;
				if(ina.ina_current.data<0)
				{
					current_value=-((ina.ina_current.data)*10000.0f);
				}
				else
				{
					current_value=((ina.ina_current.data)*10000.0f);
					//current_value=Raw_Current;
				}
				m_pstPDUMsg->xDataLen = 7u;
				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)(current_value);//current value float 1...
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(current_value>>8);//current value float 2...
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(current_value>>16);//current value float 3...
				m_pstPDUMsg->aDataBuf[6u] = (uint8_t)(current_value>>24);//current value float 4...*/
				break;



			case 0x0Fu :  /*Current offset.*/

				offset_current=ina.ina_current.data;

				DataFlashValues.Calibfactors.Calib_Discharge.offset = Raw_Current;// ina.ina_current.data;
				//uint32_t TempOffset_Current;
				if(Raw_Current<0)
				{
					Raw_Current=-(Raw_Current);
					TempOffset_Current =  (uint32_t)(Raw_Current *10000.0f);
				}
				else
				{
					TempOffset_Current =  (uint32_t)(Raw_Current *10000.0f);
				}
				m_pstPDUMsg->xDataLen = 7u;
				m_pstPDUMsg->aDataBuf[3u] = (uint8_t)(TempOffset_Current);//current value float 1...
				m_pstPDUMsg->aDataBuf[4u] = (uint8_t)(TempOffset_Current>>8);//current value float 2...
				m_pstPDUMsg->aDataBuf[5u] = (uint8_t)(TempOffset_Current>>16);//current value float 3...
				m_pstPDUMsg->aDataBuf[6u] = (uint8_t)(TempOffset_Current>>24);//current value float 4...*/
				break;

			default :
				SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
				break;
			}

		}	//default :

		else
		{
			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
			//break;
		}
	}

	else
	{
		 //Flash_InitDowloadInfo();
	}
}
/***/


/*control DTC setting*/
static void ControlDTCSetting(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RequestSubfunction = m_pstPDUMsg->aDataBuf[1u];

	switch(RequestSubfunction)
	{
	case 0x01u :
	case 0x02u :
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
		m_pstPDUMsg->xDataLen = 2u;
		break;

	case 0x81u :
	case 0x82u :
		m_pstPDUMsg->xDataLen = 0u;
		break;

	default :
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
		break;
	}
}

/*communication control*/
static void CommunicationControl(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RequestSubfunction = m_pstPDUMsg->aDataBuf[1u];

	switch(RequestSubfunction)
	{
	case 0x0u :
	case 0x03u :
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
		m_pstPDUMsg->xDataLen = 2u;

		break;

	case 0x80u :
	case 0x83u :
		/*don't transmit uds message.*/
		m_pstPDUMsg->aDataBuf[0u] = 0u;
		m_pstPDUMsg->xDataLen = 0u;

		break;

	default :
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);

		break;
	}
}

static void SecurityAccess(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction = 0u;
	static uint8 s_aSeedBuf[AES_SEED_LEN] = {0u};
	boolean ret = FALSE;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	/*get subfunction*/
	RequestSubfunction = m_pstPDUMsg->aDataBuf[1u];

	switch(RequestSubfunction)
	{
	case 0x01u :
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;

		/*get random and put in m_pstPDUMsg->aDataBuf[2u] ~ 17u byte*/
		// ret = UDS_ALG_HAL_GetRandom(AES_SEED_LEN, s_aSeedBuf);



		ret = GetRandomSeed(AES_SEED_LEN,s_aSeedBuf);
		if(TRUE == ret)
		{
			AppMemcopy(s_aSeedBuf, AES_SEED_LEN, &m_pstPDUMsg->aDataBuf[2u]);
			m_pstPDUMsg->xDataLen = 2u + AES_SEED_LEN;
		}
		else
		{
			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, IK, m_pstPDUMsg);
		}

		break;

	case 0x02u :
		/*count random to key and check received key right?*/
		if(TRUE == IsReceivedKeyRight(&m_pstPDUMsg->aDataBuf[2u], s_aSeedBuf, AES_SEED_LEN))
		{
			m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;

			m_pstPDUMsg->xDataLen = 2u;

			AppMemset(0x1u, sizeof(s_aSeedBuf), s_aSeedBuf);

			SetSecurityLevel(SECURITY_LEVEL_1);
		}
		else
		{
			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, IK, m_pstPDUMsg);
		}

		break;

	default :

		break;
	}
}


void UpdateSerial(uint8_t *SerialNo)
{
	int i;
	for(i=0;i<16;i++)
	{
		DataFlashValues.SerialNumber[i] = SerialNo[i];
	}
	SaveData();


}

/*write data by identifier*/
static void WriteDataByIdentifier(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction1 = 0u;
	uint8 RequestSubfunction2 = 0u;
	uint8 RequestSubfunction3 = 0u;
	uint8 RequestSubfunction4 = 0u;
	uint8 RequestSubfunction5 = 0u;
	uint8 RequestSubfunction6 = 0u;






	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RequestSubfunction1 =  m_pstPDUMsg->aDataBuf[1u];
	RequestSubfunction2 =  m_pstPDUMsg->aDataBuf[2u];
	RequestSubfunction3 =  m_pstPDUMsg->aDataBuf[3u];
	RequestSubfunction4 =  m_pstPDUMsg->aDataBuf[4u];
	RequestSubfunction5 =  m_pstPDUMsg->aDataBuf[5u];
	RequestSubfunction6 =  m_pstPDUMsg->aDataBuf[6u];



	/*set send postive message*/
	m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
	m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction1;
	m_pstPDUMsg->aDataBuf[2u] = RequestSubfunction2;
	m_pstPDUMsg->xDataLen = 4u;

	/*sub function*/
	if((RequestSubfunction1==0XF1))
	{
		switch(RequestSubfunction2)
		{

		case 0x8C :  //0xF18C ECUSerialNumberDataIdentifier

			UpdateSerial(&m_pstPDUMsg->aDataBuf[3u]);

			/*COnfiguration*/
			break;

		default :

			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
			break;
		}
	}
	else if((RequestSubfunction1==0XFD)&&(gs_stUdsInfo.CurSessionMode!=CALIBRATION_SESSION))
	{
		switch(RequestSubfunction2)
		{
		case 0x00 :
			Change_Boot_flag();
			break;


		default :

			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
			break;
		}
	}

	else if((RequestSubfunction1==0XFD)&&(gs_stUdsInfo.CurSessionMode==CALIBRATION_SESSION))
	{

		switch(RequestSubfunction2)
		{

		case 0x02u ://error_current value point 1 @10A
			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor1 = ((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();
			break;


		case 0x03u : //error_current value point 2 @30A

			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor2 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);

			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();
			break;
		case 0x04u : //error_current value point 2 @100A

			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor3  =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);

			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();
			break;
		case 0x05u : //error_current value point 2 @150A

			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor4  =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();
			break;
		case 0x06u : //error_current value point 2 @200A

			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor5 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			//	DataFlashValues.Calibrationpoint5 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
			SaveData();
			cal_flag=0;
			//Save the calibration data;
			//	SaveData();

			break;

		case 0x07u : //error_current value point 1 @0.500A
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor6  =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();

			break;

		case 0x08u : //error_current value point 2 @01A
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor7 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
		//	SaveData();

			break;

		case 0x09u : //error_current value point 3 @2.5A
			DataFlashValues.Calibfactors.Calib_Discharge.Calibfactor8 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4...
			SaveData();
			break;

		case 0x0Au : //error_current value point 3 @ 11.4A

			//Read_Boot_flag();
			DataFlashValues.Calibfactors.Calib_Charge.Calibfactor4 =((uint32_t)(RequestSubfunction6<<24)|(uint32_t)(RequestSubfunction5<<16)|(uint32_t)(RequestSubfunction4<<8)|(uint32_t)RequestSubfunction3);
			m_pstPDUMsg->xDataLen = 7u;
			m_pstPDUMsg->aDataBuf[3u] = RequestSubfunction3;   //current value float 1...
			m_pstPDUMsg->aDataBuf[4u] = RequestSubfunction4;//current value float 2...
			m_pstPDUMsg->aDataBuf[5u] = RequestSubfunction5;//current value float 3...
			m_pstPDUMsg->aDataBuf[6u] = RequestSubfunction6;//current value float 4..
			SaveData();
			break;
		default :

			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
			break;
		}
	}

	else
	{
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
	}





	/*    Is write fingerprint id right?
    if(TRUE )//== IsWriteFingerprintRight(m_pstPDUMsg))
	//   if(TRUE == IsWriteFingerprintRight(m_pstPDUMsg))
    {
	do write fingerprint
	//Flash_SavePrintfigner(&m_pstPDUMsg->aDataBuf[3u], (m_pstPDUMsg->xDataLen - 3u));

	m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
	m_pstPDUMsg->aDataBuf[1u] = 0xF1u;
	m_pstPDUMsg->aDataBuf[2u] = 0x5Au;
	m_pstPDUMsg->xDataLen = 3u;
    }
    else
    {
	don't have this routine control ID
	SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
    }*/
}

/*download data info*/
static tDowloadDataInfo gs_stDowloadDataInfo = {0u, 0u};

/* received block number */
static uint8 gs_RxBlockNum = 0u;


uint8_t u8_flash_write_data [256] = {0};
uint32_t u32_internal_flash_write_address = 0;

uint16_t u16_block_num = 0;

/*request download*/ //SimpleEnergy
/*
static void RequestDownload(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
    uint8 Index = 0u;
    uint8 Ret = TRUE;

    ASSERT(NULL_PTR == m_pstPDUMsg);
    ASSERT(NULL_PTR == i_pstUDSServiceInfo);

    FLSDebugPrintf("Request_download_len:%d,Start_addr:%04X\r\n",gs_stDowloadDataInfo.DataLen,gs_stDowloadDataInfo.StartAddr);

    if(m_pstPDUMsg->xDataLen < (DOWLOAD_DATA_ADDR_LEN + DOWLOAD_DATA_LEN + 1u + 2u))
    {
	Ret = FALSE;

	SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, IMLOIF, m_pstPDUMsg);
    }

    if(TRUE == Ret)
    {
	get data addr
	gs_stDowloadDataInfo.StartAddr = 0u;
	for(Index = 0u; Index < DOWLOAD_DATA_ADDR_LEN; Index++)
	{
	    gs_stDowloadDataInfo.StartAddr <<= 8u;
	     3u = N_PCI(1) + SID34(1) + dataFormatldentifier(1)
	    gs_stDowloadDataInfo.StartAddr |= m_pstPDUMsg->aDataBuf[Index + 3u];
	}

	get data len
	gs_stDowloadDataInfo.DataLen = 0u;
	for(Index = 0u; Index < DOWLOAD_DATA_LEN; Index++)
	{
	    gs_stDowloadDataInfo.DataLen <<= 8u;
	    gs_stDowloadDataInfo.DataLen |= m_pstPDUMsg->aDataBuf[Index + 7u];
	}
    }

    Is download data  addr  and len valid?
    if(((TRUE != IsDownloadDataAddrValid(gs_stDowloadDataInfo.StartAddr)) ||
	    (TRUE != IsDownloadDataLenValid(gs_stDowloadDataInfo.DataLen))) && (TRUE == Ret))
    {
	SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, ROOR, m_pstPDUMsg);

	Ret = FALSE;
    }

    if(TRUE == Ret)
    {
	FLSDebugPrintf("Request_download_len:%d,Start_addr:%04X\r\n",gs_stDowloadDataInfo.DataLen,gs_stDowloadDataInfo.StartAddr);


#if (R_DOWNLOAD_IMAGE_STORAGE_TYPE == R_DOWNLOAD_IMAGE_TO_EXTERNAL_FLASH)
	initializing QPSI and reading chip ID
	if (init_QSPI () != 0)
	{
	    printf("\n\rQSPI initialization failed...\n\r");
	}
#elif (R_DOWNLOAD_IMAGE_STORAGE_TYPE == R_DOWNLOAD_IMAGE_TO_INTERNAL_FLASH)


	#if 0
	if(erase_internal_flash (R_SB_INTERNAL_FLASH_IMG_DWLD_BLOCK_NUM , R_SB_INTERNAL_FLASH_IMG_DWLD_BLOCK_COUNT) != 0)
	{
	    printf("\n\rErase_internal_flash failed...\n\r");
	}
	else
	{
	    printf("Internal_Flash_memory_erased:%d,%d\r\n",R_SB_INTERNAL_FLASH_IMG_DWLD_BLOCK_NUM,R_SB_INTERNAL_FLASH_IMG_DWLD_BLOCK_COUNT);
	}

	u32_internal_flash_write_address = R_SB_INTERNAL_FLASH_IMG_DWLD_ADDR;
	#endif


	if(erase_internal_flash (R_SB_INTERNAL_FLASH_ACTIVE_BLOCK_NUM , R_SB_INTERNAL_FLASH_ACTIVE_BLOCK_COUNT) != 0)
	{
	    printf("\n\rErase_internal_flash failed...\n\r");
	}
	else
	{
	    printf("Internal_Flash_memory_erased:%d,%d\r\n",R_SB_INTERNAL_FLASH_ACTIVE_BLOCK_NUM,R_SB_INTERNAL_FLASH_ACTIVE_BLOCK_COUNT);
	}

	u32_internal_flash_write_address = R_SB_INTERNAL_FLASH_ACTIVE_IMAGE_ADDR;
#endif



	set wait transfer data step(0x34 service)
	//Flash_SetNextDownloadStep(FL_TRANSFER_STEP);

	save received program addr and data len
	//Flash_SaveDownloadDataInfo(gs_stDowloadDataInfo.StartAddr, gs_stDowloadDataInfo.DataLen);

	fill postive message
	m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
	m_pstPDUMsg->aDataBuf[1u] = 0x10u;
	m_pstPDUMsg->aDataBuf[2u] = 0x80u;
	m_pstPDUMsg->xDataLen = 3u;

	set wait received block number
	gs_RxBlockNum = 1u;
    }
    else
    {
	//FLSDebugPrintf("\n 4\n");
	// Flash_InitDowloadInfo();

	set request transfer data step(0x34 service)
	//  Flash_SetNextDownloadStep(FL_REQUEST_STEP);
    }
}
 */


//uint8_t bin_file_data[50*1024]= {0};
//int bin_file_data_index = 0;

/*transfer data*///sIMPLE eNERGY

static void TransferData(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Ret = TRUE;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

#if 0
	request sequence erro
	if((FL_TRANSFER_STEP != Flash_GetCurDownloadStep()) && (TRUE == Ret))
	{
		Ret = FALSE;

		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RSE, m_pstPDUMsg);
	}
#endif

	if((gs_RxBlockNum != m_pstPDUMsg->aDataBuf[1u]) && (TRUE == Ret))
	{
		Ret = FALSE;
		FLSDebugPrintf("Mismatching_block_num\r\n");

		//received data is not wait block number
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RSE, m_pstPDUMsg);
	}

	gs_RxBlockNum++;

	// FLSDebugPrintf("36->len:%d,remaining_len:%d,start_addr:%04X:data_index:%d\r\n",m_pstPDUMsg->xDataLen,gs_stDowloadDataInfo.DataLen,gs_stDowloadDataInfo.StartAddr,0);

#if 0
	copy flash data in flash area
	if((TRUE != Flash_ProgramRegion(gs_stDowloadDataInfo.StartAddr,
			&m_pstPDUMsg->aDataBuf[2u],
			(m_pstPDUMsg->xDataLen - 2u))) && (TRUE == Ret))
	{
		Ret = FALSE;

		saved data and information failled!
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, CNC, m_pstPDUMsg);
	}
	else
	{
		gs_stDowloadDataInfo.StartAddr += (m_pstPDUMsg->xDataLen - 2u);
		gs_stDowloadDataInfo.DataLen -= (m_pstPDUMsg->xDataLen - 2u);
	}
#endif

	gs_stDowloadDataInfo.StartAddr += (m_pstPDUMsg->xDataLen - 2u);
	gs_stDowloadDataInfo.DataLen -= (m_pstPDUMsg->xDataLen - 2u);




#if (R_DOWNLOAD_IMAGE_STORAGE_TYPE == R_DOWNLOAD_IMAGE_TO_EXTERNAL_FLASH)
	//writing the data to QSPI
	download_app_image_to_external_flash ( &m_pstPDUMsg->aDataBuf[2u], u16_block_num, QSPI_READ_WRITE_LEN, ENCRYPTED_IMAGE);
#elif (R_DOWNLOAD_IMAGE_STORAGE_TYPE == R_DOWNLOAD_IMAGE_TO_INTERNAL_FLASH)
	//write_to_internal_flash
	// if( ((m_pstPDUMsg->xDataLen % 256) == 0)  || (gs_stDowloadDataInfo.DataLen == 0))
	/*   if( ((u16_block_num % 2) == 1)|| (gs_stDowloadDataInfo.DataLen == 0))
    {
	memcpy(&u8_flash_write_data[128], &m_pstPDUMsg->aDataBuf[2u], m_pstPDUMsg->xDataLen);

	//write_to_internal_flash (u32_internal_flash_write_address , &u8_flash_write_data[0], 256);

	printf("internal_flash_write_Success:%04X\r\n",u32_internal_flash_write_address,m_pstPDUMsg->xDataLen);
	memset(&u8_flash_write_data[0],0xff,256);
	u32_internal_flash_write_address += 256;
    }
    else
    {
	memcpy(&u8_flash_write_data[0], &m_pstPDUMsg->aDataBuf[2u], m_pstPDUMsg->xDataLen);


    }*/
	//SIMPLE ENERGY
	//uint64_t DATA_64=0;

	//DATA_64= spliiter(&m_pstPDUMsg->aDataBuf[2u], m_pstPDUMsg->xDataLen);
	Flash_write_Data(0x803E000+(256*u16_block_num), &m_pstPDUMsg->aDataBuf[2u], m_pstPDUMsg->xDataLen-2);     //CHANGED512
	//Flash_write_Data(0x8004000+(1016*u16_block_num), &m_pstPDUMsg->aDataBuf[2u], m_pstPDUMsg->xDataLen-2);

#endif

	u16_block_num ++;

	//memcpy(&bin_file_data[bin_file_data_index],&m_pstPDUMsg->aDataBuf[2u],m_pstPDUMsg->xDataLen);
	//bin_file_data_index += (m_pstPDUMsg->xDataLen - 2u);

	// received all data
	if((0u == gs_stDowloadDataInfo.DataLen) && (TRUE == Ret))
	{
		FLSDebugPrintf("received_all_data\r\n");
		gs_RxBlockNum = 0u;

		SetCurrentSession(DEFALUT_SESSION);

		//set wait exit transfer step(0x37 service)
		//Flash_SetNextDownloadStep(FL_EXIT_TRANSFER_STEP);
	}

	if(TRUE == Ret)
	{
		//tranmitted postive message.
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->xDataLen = 4u;
	}
	else
	{
		// Flash_InitDowloadInfo();

		//set request transfer data step(0x34 service)
		// Flash_SetNextDownloadStep(FL_REQUEST_STEP);

		gs_RxBlockNum = 0u;
	}
}


/*request transfer exit*/
static void RequestTransferExit(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Ret = TRUE;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

#if 0
	if(FL_EXIT_TRANSFER_STEP != Flash_GetCurDownloadStep())
	{
		Ret = FALSE;

		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RSE, m_pstPDUMsg);
	}
#endif

	if(TRUE == Ret)
	{
		//Flash_SetNextDownloadStep(FL_CHECKSUM_STEP);

		/*tranmitted postive message.*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->xDataLen = 1u;
	}
	else
	{
		// Flash_InitDowloadInfo();
	}
}
/*routine control*/
static void RoutineControl(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Ret = FALSE;


	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RestartS3Server();

	/*Is erase memory routine control?*/
	if(TRUE == IsEraseMemoryRoutineControl(m_pstPDUMsg))
	{
		/*request client timeout time*/
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RCRRP, m_pstPDUMsg);
		NRC_flag=1;  // nc
		m_pstPDUMsg->pfUDSTxMsgServiceCallBack = &DoEraseFlash;
	}

	else if (TRUE == IsChangeBS_FCRoutineControl(m_pstPDUMsg))
	{

		uint8_t RequestSubfunction;

		RequestSubfunction =  m_pstPDUMsg->aDataBuf[1u];
		g_stCANUdsNetLayerCfgInfo.xBlockSize=m_pstPDUMsg->aDataBuf[2u];

		/*set send postive message*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
		m_pstPDUMsg->aDataBuf[2u] = g_stCANUdsNetLayerCfgInfo.xBlockSize;
		m_pstPDUMsg->xDataLen = 3;

	}
	/*Is check sum routine control?*/
	else if(TRUE == IsCheckSumRoutineControl(m_pstPDUMsg))
	{ /*read the CRC stored In last of the Flash (100Kb)*/
		/*calculate the CRC by reading the flash 100kb-4 bytes*/
		/*If CRC doesn't match set UPDATE flag to 0*/
		/* Check for this Flag in write data by identifier services*/


		/*request client timeout time*/
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RCRRP, m_pstPDUMsg);

		m_pstPDUMsg->pfUDSTxMsgServiceCallBack = &DoCheckSum;
	}

	/*Is check programming dependency?*/
	else if(TRUE == IsCheckProgrammingDependency(m_pstPDUMsg))
	{
		/*write application information in flash.*/
		//(void)Flash_WriteFlashAppInfo();

		/*do check programming dependency*/
		Ret = DoCheckProgrammingDependency();
		if(TRUE == Ret)
		{
			m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
			m_pstPDUMsg->xDataLen = 4u;
		}

		else
		{
			/*don't have this routine control ID*/
			SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
		}
	}
	else if(TRUE == IsCheckResetLatch(m_pstPDUMsg))
	{

		/* Reset faut latch  */
		/*request client timeout time*/

		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->xDataLen = 4u;
		DoResetFaultLatch(1);

	}

#if AFE_ROUTINECONTROL


	else if(TRUE == IsCheckAFECalibrationStart(m_pstPDUMsg))
	{
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->xDataLen = 4u;
		DoAFECalibrationStart(0x01);
	}


	else if(TRUE == IsCheckAFECalibrationStop(m_pstPDUMsg))
		{
			m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
			m_pstPDUMsg->xDataLen = 4u;
			DoAFECalibrationStop(0x02);
		}
#endif

	else
	{
		/*don't have this routine control ID*/
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
	}
}


/*reset ECU*/
static void ResetECU(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	/*If program data in flash successfull, set Bootloader will jump to application flag*/
	//Flash_EraseFlashDriverInRAM();

	/*If invalid application software in flash, then this step set application jump to bootloader flag*/
	//SetDownloadAppSuccessful();
	//HAL_Delay(1000);

	HAL_NVIC_SystemReset();
	m_pstPDUMsg->pfUDSTxMsgServiceCallBack = &DoResetMCU;

	/*request client timeout time*/
	SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, RCRRP, m_pstPDUMsg);
}

/*Tester present service*/
static void TesterPresent(struct UDSServiceInfo* i_pstUDSServiceInfo, tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 RequestSubfunction = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);
	ASSERT(NULL_PTR == i_pstUDSServiceInfo);

	RequestSubfunction = m_pstPDUMsg->aDataBuf[1u];

	/*sub function*/
	switch(RequestSubfunction)
	{
	case 0x00u :  /*zero subFunction*/
		/*set send postive message*/
		m_pstPDUMsg->aDataBuf[0u] = i_pstUDSServiceInfo->SerNum + 0x40u;
		m_pstPDUMsg->aDataBuf[1u] = RequestSubfunction;
		m_pstPDUMsg->xDataLen = 2u;
		break;

	case 0x80u :  /*program mode*/
		m_pstPDUMsg->xDataLen = 0u;
		break;

	default :
		SetNegativeErroCode(i_pstUDSServiceInfo->SerNum, SFNS, m_pstPDUMsg);
		break;
	}
}

/*do reset Fault latch */
static void DoResetFaultLatch(uint8 Txstatus)
{

	//reset the fault latch using GPIO.
	RESETLATCH(0);

	++latchdelay;

	if(latchdelay>1){
		RESETLATCH(1);

		BMSFaultandAlertFlags.shortcircuit_detected =0;

	}


}

/*do afe calibration*/
#if AFE_ROUTINECONTROL
static void DoAFECalibrationStart(uint8 Txstatus)
{
  Change_State(state_AFECALIBRATION);
}

static void DoAFECalibrationStop(uint8 Txstatus)
{

if(systemState.CurrentState == state_AFECALIBRATION){

	Change_State(state_IDLE);
}
else{
	//issue nrc
	}
}
#endif
/*do reset mcu*/
static void DoResetMCU(uint8 Txstatus)
{
	//if(TX_MSG_SUCCESSFUL == Txstatus)
	{
		/*reset ECU*/
		//WATCHDOG_HAL_SystemRest();

		HAL_NVIC_SystemReset();
		while(1)
		{
			/*wait watch dog reset mcu*/
		}
	}
}

/**********************UDS service correlation other function realizing************************/
/* get uds service config information */
tUDSService* GetUDSServiceInfo(uint8 *m_pSupServItem)
{
	ASSERT(NULL_PTR == m_pSupServItem);

	*m_pSupServItem = sizeof(gs_astUDSService) / sizeof(gs_astUDSService[0u]);

	return (tUDSService*) &gs_astUDSService[0u];
}

/* If Rx UDS msg, set UDS layer received message TURE */
void SetIsRxUdsMsg(const uint8 i_SetValue)
{
#ifdef EN_DELAY_TIME
	if(i_SetValue)
	{
		gs_stJumpAPPDelayTimeInfo.isReceiveUDSMsg = TRUE;
	}
	else
	{
		gs_stJumpAPPDelayTimeInfo.isReceiveUDSMsg = FALSE;
	}
#endif
}

uint8 IsRxUdsMsg(void)
{
#ifdef EN_DELAY_TIME
	return gs_stJumpAPPDelayTimeInfo.isReceiveUDSMsg;
#else
	return TRUE;
#endif
}

/*set negative erro code*/
void SetNegativeErroCode(const uint8 i_UDSServiceNum,
		const uint8 i_ErroCode,
		tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	m_pstPDUMsg->aDataBuf[0u] = NEGTIVE_ID;
	m_pstPDUMsg->aDataBuf[1u] = i_UDSServiceNum;
	m_pstPDUMsg->aDataBuf[2u] = i_ErroCode;
	m_pstPDUMsg->xDataLen = 3u;
}

/*Is current session DEFAULT return TRUE, else return FALSE.*/
uint8 IsCurDefaultSession(void)
{
	uint8 isCurDefaultSessionStatus = FALSE;

	if(DEFALUT_SESSION == gs_stUdsInfo.CurSessionMode)
	{
		isCurDefaultSessionStatus = TRUE;
	}
	else
	{
		isCurDefaultSessionStatus = FALSE;
	}

	return isCurDefaultSessionStatus;
}

/*Is S3server timeout?*/
uint8 IsS3ServerTimeout(void)
{
	uint8 TimeoutStatus = FALSE;

	if(0u == gs_stUdsInfo.xUdsS3ServerTime)
	{
		TimeoutStatus = TRUE;
		//Fota_flag=0;
	}
	else
	{
		TimeoutStatus = FALSE;
	}

	return TimeoutStatus;
}

/*Is current session can request?*/
uint8 IsCurSeesionCanRequest(uint8 i_SerSessionMode)
{
	uint8 status = FALSE;

	if((i_SerSessionMode & gs_stUdsInfo.CurSessionMode) == gs_stUdsInfo.CurSessionMode)
	{
		status = TRUE;
	}
	else
	{
		status = FALSE;
	}

	return status;
}

/*save received request id. If receved physical/function/none phy and function ID set rceived physicali/function/erro ID.*/
void SaveRequestIdType(const uint32 i_SerRequestID)
{
	if(i_SerRequestID == TP_GetConfigRxMsgPHYID())
	{
		SetRequestIdType(SUPPORT_PHYSICAL_ADDR);
	}
	else if(i_SerRequestID == TP_GetConfigRxMsgFUNID())
	{
		SetRequestIdType(SUPPORT_FUNCTION_ADDR);
	}
	else
	{
		SetRequestIdType(ERRO_REQUEST_ID);
	}
}

/*Is current received id can request?*/
uint8 IsCurRxIdCanRequest(uint8 i_SerRequestIdMode)
{
	uint8 status = 0u;

	if((i_SerRequestIdMode & gs_stUdsInfo.RequsetIdMode) == gs_stUdsInfo.RequsetIdMode)
	{
		status = TRUE;
	}
	else
	{
		status = FALSE;
	}

	return status;
}

/*set security level*/
void SetSecurityLevel(const uint8 i_SerSecurityLevel)
{
	gs_stUdsInfo.SecurityLevel = i_SerSecurityLevel;
}

/*Is current security level can request?*/
uint8 IsCurSecurityLevelRequet(uint8 i_SerSecurityLevel)
{
	uint8 status = 0u;

	if( i_SerSecurityLevel == (i_SerSecurityLevel & gs_stUdsInfo.SecurityLevel))
	{
		status = TRUE;
	}
	else
	{
		status = FALSE;
	}

	return status;
}

/**********************UDS service correlation subfunction realizing************************/
/*app memcopy*/
static void AppMemcopy(const void *i_pvSource, const uint8 i_CopyLen, void *o_pvDest)
{
	ASSERT(NULL_PTR == i_pvSource);
	ASSERT(NULL_PTR == o_pvDest);

	fsl_memcpy(o_pvDest, i_pvSource, i_CopyLen);
}

/*app memset*/
static void AppMemset(const uint8 i_SetValue, const uint16 i_Len, void *m_pvSource)
{
	ASSERT(NULL_PTR == m_pvSource);

	fsl_memset(m_pvSource, i_SetValue, i_Len);
}

/*check random is right?*/
static uint8 IsReceivedKeyRight(const uint8 *i_pReceivedKey,
		const uint8 *i_pTxSeed,
		const uint8 KeyLen)
{
	uint8 index = 0u;
	uint8 aPlainText[AES_SEED_LEN] = {2,3,4,5};

	ASSERT(NULL_PTR == i_pReceivedKey);
	ASSERT(NULL_PTR == i_pTxSeed);

	// UDS_ALG_HAL_DecryptData(i_pReceivedKey, KeyLen, aPlainText);
	DecryptKey(i_pReceivedKey,KeyLen,aPlainText);

	index = 0u;
	while(index < AES_SEED_LEN)
	{
		if(aPlainText[index] != i_pTxSeed[index])
		{
			return FALSE;
		}

		index++;
	}

	return TRUE;
}

/*check routine control right?*/
static uint8 IsCheckRoutineControlRight(const tCheckRoutineCtlInfo i_eCheckRoutineCtlId,
		const tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Index = 0u;
	uint8 FindCnt = 0u;
	uint8 *pDestRoutineCltId = NULL_PTR;

	ASSERT(NULL_PTR == m_pstPDUMsg);

	switch(i_eCheckRoutineCtlId)
	{
	case ERASE_MEMORY_ROUTINE_CONTROL :
		pDestRoutineCltId = (uint8 *)&gs_aEraseMemoryRoutineControlId[0u];

		FindCnt = sizeof(gs_aEraseMemoryRoutineControlId);

		break;

	case CHECK_SUM_ROUTINE_CONTROL :
		pDestRoutineCltId = (uint8 *)&gs_aCheckSumRoutineControlId[0u];

		FindCnt = sizeof(gs_aCheckSumRoutineControlId);

		break;

	case CHECK_DEPENDENCY_ROUTINE_CONTROL :
		pDestRoutineCltId = (uint8 *)&gs_aCheckProgrammingDependencyId[0u];

		FindCnt = sizeof(gs_aCheckProgrammingDependencyId);

		break;

	case RESET_FAULTLATCH :
		pDestRoutineCltId = (uint8 *)&gs_aResetFaultLatchId[0u];

		FindCnt = sizeof(gs_aResetFaultLatchId);

		break;

	case CHANGE_CANTP_BS_FC :
		pDestRoutineCltId = (uint8 *)&gs_aChange_Bs_FCId[0u];

		FindCnt = sizeof(gs_aChange_Bs_FCId);

		break;

	case AFECALIBRATION_START :
		pDestRoutineCltId = (uint8 *)&gs_aAFECalibrationStart[0u];

				FindCnt = sizeof(gs_aAFECalibrationStart);

		break;
	case AFECALIBRATION_STOP :
			pDestRoutineCltId = (uint8 *)&gs_aAFECalibrationStop[0u];

					FindCnt = sizeof(gs_aAFECalibrationStop);

			break;
	default :

		return FALSE;

		/*This is not have break*/
	}

	if((NULL_PTR == pDestRoutineCltId) || (m_pstPDUMsg->xDataLen < FindCnt))
	{
		return FALSE;
	}

	while(Index < FindCnt)
	{
		if(m_pstPDUMsg->aDataBuf[Index] != pDestRoutineCltId[Index])
		{
			return FALSE;
		}

		Index++;
	}

	return TRUE;
}

/*Is erase memory routine control?*/
static uint8 IsEraseMemoryRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(ERASE_MEMORY_ROUTINE_CONTROL, m_pstPDUMsg);
}

/*Is check sum routine control?*/
static uint8 IsCheckSumRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(CHECK_SUM_ROUTINE_CONTROL, m_pstPDUMsg);
}

/*Is check programming dependency?*/
static uint8 IsCheckProgrammingDependency(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(CHECK_DEPENDENCY_ROUTINE_CONTROL, m_pstPDUMsg);
}

/*Is check programming dependency?*/
static uint8 IsCheckResetLatch(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(RESET_FAULTLATCH, m_pstPDUMsg);
}

#if AFE_ROUTINECONTROL
static uint8 IsCheckAFECalibrationStart(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(AFECALIBRATION_START, m_pstPDUMsg);
}
static uint8 IsCheckAFECalibrationStop(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(AFECALIBRATION_STOP, m_pstPDUMsg);
}
#endif
/*Is write fingerprint right?*/
static uint8 IsWriteFingerprintRight(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	uint8 Index = 0u;
	uint8 WriteFingerprintIdLen = 0u;

	ASSERT(NULL_PTR == m_pstPDUMsg);

	WriteFingerprintIdLen = sizeof(gs_aWriteFingerprintId);

	if(m_pstPDUMsg->xDataLen < WriteFingerprintIdLen)
	{
		return FALSE;
	}

	while(Index < WriteFingerprintIdLen)
	{
		if(m_pstPDUMsg->aDataBuf[Index] != gs_aWriteFingerprintId[Index])
		{
			return FALSE;
		}

		Index++;
	}

	return TRUE;
}

//Change Blok size of CAn tp//FOTA
static uint8 IsChangeBS_FCRoutineControl(const tUdsAppMsgInfo *m_pstPDUMsg)
{
	ASSERT(NULL_PTR == m_pstPDUMsg);

	return IsCheckRoutineControlRight(CHANGE_CANTP_BS_FC, m_pstPDUMsg);
}

/*Is download data address valid?*/
static uint8 IsDownloadDataAddrValid(const uint32 i_DataAddr)
{

	return TRUE;
}

/*Is dowload data len valid?*/
static uint8 IsDownloadDataLenValid(const uint32 i_DataLen)
{

	return TRUE;
}

typedef void (*tpfFlashOperateMoreTimecallback)(uint8);

/* For erasing or programming flash were timeout callback */
static tpfFlashOperateMoreTimecallback gs_pfFlashOperateMoreTimecallback = NULL_PTR;

static void RequestMoreTimeCallback(uint8 i_TxStatus)
{
	if(TX_MSG_SUCCESSFUL == i_TxStatus)
	{
		RestartS3Server();
	}

	if(NULL_PTR != gs_pfFlashOperateMoreTimecallback)
	{
		gs_pfFlashOperateMoreTimecallback(i_TxStatus);
		gs_pfFlashOperateMoreTimecallback = NULL_PTR;
	}
}

static void RequestMoreTime(const uint8 UDSServiceID, void (*pcallback)(uint8))
{
	tUdsAppMsgInfo stMsgBuf = {0};

	ASSERT(NULL_PTR == pcallback);

	stMsgBuf.xUdsId = TP_GetConfigTxMsgID();
	SetNegativeErroCode(UDSServiceID, RCRRP, &stMsgBuf);
	stMsgBuf.pfUDSTxMsgServiceCallBack = &RequestMoreTimeCallback;
	gs_pfFlashOperateMoreTimecallback = pcallback;

	(void)TP_WriteAFrameDataInTP(stMsgBuf.xUdsId, stMsgBuf.pfUDSTxMsgServiceCallBack,\
			stMsgBuf.xDataLen, stMsgBuf.aDataBuf);
}

/*do check sum. If check sum right return TRUE, else return FALSE.*/

/*uint32_t crcx=0xFFFFFFFF;
static void DoCheckSum(uint8 TxStatus)
{
	uint32_t Base_address_Flashwr,temp_add;
	uint8_t pBuffer=0;
	uint8_t pBuffer1[4];
	uint32_t *pointer=NULL_PTR;
	uint8_t try=0;

    if(TX_MSG_SUCCESSFUL == TxStatus)
    {
	need request client delay time for flash checking flash data
	//Flash_SetOperateFlashActiveJob(FLASH_CHECKING, &DoResponseChecksum, 0x31u, &RequestMoreTime);
    	if(gu_version==1)
    	{
    		Base_address_Flashwr=0x801E000;
    	}
    	else if(gu_version==2)
		{
    		Base_address_Flashwr=0x8004000;
		}
    	else{}

    	temp_add=Base_address_Flashwr;

    	while(temp_add <Base_address_Flashwr+4)// (Base_address_Flashwr+Bin_file_size))
    	{





    	      //HAL_CRC_Calculate(&hcrc,&pBuffer,1);

    	   for(try=0;try<4;try++)
    	    {
    	    	pointer =temp_add;
    	    	pBuffer=*pointer;
    	    	pBuffer1[3-try]=pBuffer;
    	    	temp_add=temp_add+1;
    	    }

    	    crc32(&pBuffer1);
    	}

    	// HAL_CRC_Calculate(&hcrc,&pBuffer1,1);
    	crcx = ~crcx;
    	DoResponseChecksum(1);
    }
}*/


static void DoCheckSum(uint8 TxStatus)
{

	Fota_flag=1;
	if(TX_MSG_SUCCESSFUL == TxStatus)
	{
		DoResponseChecksum(calc_sw_crc(0x803E000, 0x39FFC,BUILD_TIME_CRC_LOCATION));    //CHANGED512
	}
}
/*void crc32(uint8_t data[])
{
  long retval;
  //dword crc1;
  //byte data[4] = {0x20, 0x03, 0x00, 0x00};

  uint8_t ch;
  uint32_t i,j;
  uint32_t b;

    for(i=0;i<4;i++)
  {

        ch=data[i];
        for(j=0;j<8;j++)
    {
            b=(ch^crcx)&1;
            crcx>>=1;
            if(b) crcx=crcx^0xEDB88320;
            ch>>=1;
        }

    }
}*/
/*do response checksum*/
static void DoResponseChecksum(uint8 i_Status)
{
	uint8 Index = 0u;
	uint8 aResponseBuf[8u] = {0u};
	uint8 TxDataLen = 0u;
	tUdsId UdsTxId = 0u;

	TxDataLen = sizeof(gs_aCheckSumRoutineControlId) / sizeof(gs_aCheckSumRoutineControlId[0u]);
	aResponseBuf[0u] = gs_aCheckSumRoutineControlId[0u] + 0x40u;

	for(Index = 0u; Index < TxDataLen - 1u; Index++)
	{
		aResponseBuf[Index + 1u] = gs_aCheckSumRoutineControlId[Index + 1u];
	}
//	if((FW_signature1 != *((uint64*)0x08020ff4)))
//	{
//		i_Status= 0;
//	}

	if(TRUE == i_Status)
	{
		aResponseBuf[TxDataLen] = 0u;
	}
	else
	{
		aResponseBuf[TxDataLen] = 1u;
	}

	TxDataLen++;

	UdsTxId = TP_GetConfigTxMsgID();

	(void)TP_WriteAFrameDataInTP(UdsTxId, NULL_PTR, TxDataLen, aResponseBuf);
}

/*do erase flash response*/
static void DoEraseFlashResponse(uint8 i_Status)
{
	uint8 Index = 0u;
	uint8 aResponseBuf[8u] = {0u};
	uint8 TxDataLen = 0u;
	tUdsId UdsTxId = 0u;

	TxDataLen = sizeof(gs_aEraseMemoryRoutineControlId) / sizeof(gs_aEraseMemoryRoutineControlId[0u]);
	aResponseBuf[0u] = gs_aEraseMemoryRoutineControlId[0u] + 0x40u;

	for(Index = 0u; Index < TxDataLen - 1u; Index++)
	{
		aResponseBuf[Index + 1u] = gs_aEraseMemoryRoutineControlId[Index + 1u];
	}

	if(TRUE == i_Status)
	{
		aResponseBuf[TxDataLen] = 0u;
	}
	else
	{
		aResponseBuf[TxDataLen] = 1u;
	}

	TxDataLen++;

	UdsTxId = TP_GetConfigTxMsgID();

	(void)TP_WriteAFrameDataInTP(UdsTxId, NULL_PTR, TxDataLen, aResponseBuf);
	NRC_flag=0;
}

/*do erase flash*/
static void DoEraseFlash(uint8 TxStatus)
{

	if(TX_MSG_SUCCESSFUL == TxStatus)
	{
		/*do erase flash need request client delay timeout*/
		// Flash_SetOperateFlashActiveJob(FLASH_ERASING, &DoEraseFlashResponse, 0x31, &RequestMoreTime);


		uint32_t Flash_erase_start_add;
		uint32_t Erase_length=0x3A000;    //CHANGED512
		//Unlock the flash to enable the flash control register access**

		gs_RxBlockNum = 0u;
		gs_stDowloadDataInfo.DataLen=0;
		u16_block_num=0;
		gs_stDowloadDataInfo.DataLen=0;
		gs_stDowloadDataInfo.StartAddr=0;

		//Erase the user Flash area
		gu_version=1;

		if(gu_version== 1u)
		{
			Flash_erase_start_add=0x803E000;     //CHANGED512
			Flash_write_Start_Address=0x803E000;  //CHANGED512

			Flash_Erase(Flash_erase_start_add,Erase_length);

		}
		/*else if(gu_version== 2u)
		{
			Flash_erase_start_add=0x8004000;

			Flash_Erase(Flash_erase_start_add,Erase_length);
		}*/

		else{}
		//Fota_flag=1;
		DoEraseFlashResponse(TRUE);

	}
}

/*do check programming dependency*/
static uint8 DoCheckProgrammingDependency(void)
{
	uint8 ret = FALSE;

#if 0
	if(TRUE == Flash_IsReadAppInfoFromFlashValid())
	{
		if(TRUE == Flash_IsAppInFlashValid())
		{
			ret = TRUE;
		}
		else
		{
			ret = FALSE;
		}
	}
	else
	{
		ret = FALSE;
	}
#endif

	return ret;
}

/*********************************************************/
/**********************UDS service other module call function realizing************************/

/*transmitted confirm message callback*/
static void TXConfrimMsgCallback(uint8 i_status)
{
	if(TX_MSG_SUCCESSFUL == i_status)
	{
		SetCurrentSession(PROGRAM_SESSION);
		SetSecurityLevel(NONE_SECURITY);
		printf("call_back_triggered\r\n");

		/*restart s3server time*/
		RestartS3Server();
	}
}

/*write message to host basd on UDS for request enter bootloader mode*/
boolean UDS_TxMsgToHost(void)
{
	tUdsAppMsgInfo stUdsAppMsg = {0u, 0u, {0u}, NULL_PTR};
	boolean ret = FALSE;

	stUdsAppMsg.xUdsId = TP_GetConfigTxMsgID();
	stUdsAppMsg.xDataLen = 2;
	stUdsAppMsg.aDataBuf[0u] = 0x50u;
	stUdsAppMsg.aDataBuf[1u] = 0x02u;
	stUdsAppMsg.pfUDSTxMsgServiceCallBack = TXConfrimMsgCallback;

	ret = TP_WriteAFrameDataInTP(stUdsAppMsg.xUdsId, stUdsAppMsg.pfUDSTxMsgServiceCallBack,
			stUdsAppMsg.xDataLen, stUdsAppMsg.aDataBuf);

	return ret;
}

/*uds time control*/
void UDS_SystemTickCtl(void)
{
	if(GetUdsS3ServerTime())
	{
		SubUdsS3ServerTime(1u);
	}

	if(GetUdsSecurityReqLockTime())
	{
		SubUdsSecurityReqLockTime(1u);
	}

#ifdef EN_DELAY_TIME
	if(TRUE != IsRxUdsMsg())
	{
		if(gs_stJumpAPPDelayTimeInfo.jumpToAPPDelayTime)
		{
			gs_stJumpAPPDelayTimeInfo.jumpToAPPDelayTime--;
		}
		else
		{
			/*max timeout time out*/
			Boot_JumpToAppOrNot();
		}
	}
#endif
}
/*Simple Energy*/

uint64_t swapLong(uint64_t);
uint64_t swappedarray [954];
const uint8_t Y[1]= {0x00};

uint64_t swapLong(uint64_t X) {
	int64_t x = (int64_t) X;
	x = (x & 0x00000000FFFFFFFF) << 32 | (x & 0xFFFFFFFF00000000) >> 32;
	x = (x & 0x0000FFFF0000FFFF) << 16 | (x & 0xFFFF0000FFFF0000) >> 16;
	x = (x & 0x00FF00FF00FF00FF) << 8  | (x & 0xFF00FF00FF00FF00) >> 8;
	return x;
}

/*uint64_t spliiter(uint8_t *uData_msg,uint32_t uData_len)
{

	uint64_t p,Z,temp,i=0;
	for(p=0;p<(uData_len);p+=8)
	{
		Z=0,temp=0;
		Z =(uint64_t) uData_msg[p]<<56 |(uint64_t)  uData_msg[p+1]<<48  |(uint64_t)  uData_msg[p+2]<<40  |(uint64_t)  uData_msg[p+3]<<32  |(uint64_t)  uData_msg[p+4]<<24  |(uint64_t)  uData_msg[p+5]<<16  |(uint64_t)  uData_msg[p+6]<<8 |(uint64_t)  uData_msg[p+7];
		temp=swapLong(Z);
		swappedarray[i] = temp;
		i++;
	}
	return temp;
}*/

void Flash_write_Data(uint32_t Flash_write_Start_Address, uint8_t *uData_msg,uint32_t uData_len)
{


	//uint32_t p = 0;
	//int numberofwords=0;
	//uint64_t swapped;
	//uint64_t withoutswap;//=0x20030000080005cd;

	//numberofwords=4;
	//HAL_FLASH_Unlock();
	//withoutswap=DATA_64[0];


	/*Unlock the flash to enable the flash control register access***/
	//HAL_FLASH_Unlock();

	/*Erase the user Flash area*/



	//Flash_Erase(0x803c000,16);
	/*HAL_FLASH_Unlock();*/

	/*Program the user Flash area word by word*/
	/////////////
	uint64_t p=0,Z=0,temp=0;
	for(p=0;p<(uData_len);p+=8)
	{
		Z=0,temp=0;
		Z =(uint64_t) uData_msg[p]<<56 |(uint64_t)  uData_msg[p+1]<<48  |(uint64_t)  uData_msg[p+2]<<40  |(uint64_t)  uData_msg[p+3]<<32  |(uint64_t)  uData_msg[p+4]<<24  |(uint64_t)  uData_msg[p+5]<<16  |(uint64_t)  uData_msg[p+6]<<8 |(uint64_t)  uData_msg[p+7];
		//osDelay(1);
		temp=swapLong(Z);
		HAL_FLASH_Unlock();
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Flash_write_Start_Address,temp);
		Flash_write_Start_Address +=8;  //use startPageaddress+= 8 for double word
		//osDelay(1);
	}
	////////
	//while(p<((7644/8)+1))
	/*	{
		//while (sofar<numberofwords)    //total number of bytes to be written
		{
			HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, StartPageAddress,swappedarray[p]);
			//sofar++;				//number of words written till now
			StartPageAddress +=8;  //use startPageaddress+= 8 for double word
			p += 1;
			osDelay(50);
		}
		//sofar=0;
	}*/
	//HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, 0x803f800,0x0101010101010101);
	//return TRUE;
}

/**FOTA*/
void Read_Boot_flag()
{			 uint64_t *pointer;
/*HAL_FLASH_Lock();*/
HAL_FLASH_Unlock();

pointer=(uint64_t *)0x8078000u;   //CHANGED512
gu_version=(uint8_t)*pointer;

}

void Change_Boot_flag()
{
	Read_Boot_flag();
	HAL_FLASH_Unlock();
	Flash_Erase(0x8078000u,1);  //CHANGED512
	HAL_FLASH_Unlock();
	if((gu_version== 1u)||(gu_version==0xFF))
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, 0x8078000,(uint64_t)2);     //CHANGED512

	}
	else if(gu_version== 2u)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, 0x8078000,(uint64_t)1);   //CHANGED512
	}
	Read_Boot_flag();
}
/***************************End file********************************/


/******/

/*
uint32_t crc32_table_flash[] = {0x00000000,0x04C11DB7,0x09823B6E,0x0D4326D9,
             0x130476DC,0x17C56B6B,0x1A864DB2,0x1E475005,
             0x2608EDB8,0x22C9F00F,0x2F8AD6D6,0x2B4BCB61,
             0x350C9B64,0x31CD86D3,0x3C8EA00A,0x384FBDBD};

static uint32_t crc_calc_word(uint32_t crc, uint32_t data_word )
{
     crc = crc ^ data_word;
     for(int i = 0; i < 8; i++)
     {
         crc = (crc << 4) ^ crc32_table_flash[crc >> 28];
         crc = crc & 0xFFFFFFFF;
     }
    return crc;
}


uint32_t calculate_crc_flash(uint32_t crc_accum, uint8_t *data_blk_ptr, uint32_t data_blk_size)
{
    uint32_t word_count;
    word_count = (int)(data_blk_size / 4);
    for(uint32_t i = 0; i<word_count; i++)
    {
        for(int j = 0; j < 4; j++)
        {
           u_combine_bytes.bval[j] =  *data_blk_ptr++;
        }
        crc_accum = crc_calc_word(crc_accum, u_combine_bytes.wval);
    }
    return crc_accum;

}


uint32_t calc_sw_crc(void)
{
    uint32_t crc_result;
    uint32_t * p_build_time_crc = (uint32_t *)BUILD_TIME_CRC_LOCATION;

    crc_result = calculate_crc_flash (CRC_SEED, (uint8_t *)0x8021000, 0x1CffC);

    if (*p_build_time_crc == crc_result)
    {
       return 1;
    }
    else
    {
       return 0;
    }

    //return crc_result;
}
 */
