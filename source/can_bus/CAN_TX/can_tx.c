/*
 * api_can_tx.c
 *
 *  Created on: Jan 20, 2026
 *      Author: Sandeep Krishnan
 */

#include "api_can_tx.h"
#include "can_tx.h"
#include "precharge.h"

/**
 * @brief CAN transmit message configuration table.
 *
 * @details
 * Table defining all periodic CAN messages to be transmitted by the BMS.
 * Each entry specifies:
 *  - The transmit function for the message.
 *  - The message periodicity in milliseconds.
 *  - The permission type controlling when the message is allowed to be sent.
 *
 * Messages are grouped by transmission permission:
 *  - Always allowed (CAN_TX_ALLOWED_ALWAYS)
 *  - Disabled during FOTA (CAN_TX_NOT_ALLOWED_FOTA)
 *
 * This table is used by the periodic scheduler @ref can_tx_message to
 * transmit CAN messages at their configured intervals.
 *
 * @see can_tx_message
 * @see e_canTxPermission_t
 */
static const s_canTxMsgConfig_t gCanTxMsgTable_sa[] =
{
    /* ---------------- Always Allowed ---------------- */
    { CAN_Tx_Msg26,      100U,   CAN_TX_ALLOWED_ALWAYS    },
	{ CAN_Tx_Msg28,      200U,   CAN_TX_ALLOWED_ALWAYS    },
	{ CAN_Tx_SWIN1Msg,  1000U,   CAN_TX_ALLOWED_ALWAYS    },
	{ CAN_Tx_SWINMsg,   1000U,   CAN_TX_ALLOWED_ALWAYS    },


    /* ---------------- Disabled During FOTA ----------- */
    { CAN_Tx_Msg111,     100U,   CAN_TX_NOT_ALLOWED_FOTA  },
	{ CAN_Tx_MsgSOC,     200U,	 CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_Msg112,     200U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_Msg113,     200U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_Msg114,     200U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_Msg115,     200U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_Msg120,     200U,   CAN_TX_NOT_ALLOWED_FOTA  },

    { CAN_Tx_Msg30,     1000U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_MsgTEL3,   1000U,   CAN_TX_NOT_ALLOWED_FOTA  },
    { CAN_Tx_HWVNMsg,   1000U,   CAN_TX_NOT_ALLOWED_FOTA  },
};


/**
 * @brief Periodic CAN transmit scheduler.
 *
 * @details
 * Called at a fixed time base, this function schedules and transmits CAN
 * messages based on their configured periodicity and runtime permission
 * conditions using a table-driven approach.
 *
 * @see gCanTxMsgTable_sa
 * @see CanTx_IsAllowed
 */

void can_tx_message(void)
{
    static uint32_t lTimer_u32 = 0U;
    uint16_t        lIndex_u16;

    /* Timer rollover protection */
    if (lTimer_u32 > CAN_TX_MSG_MAX_PERIODICITY_MS)
    {
        lTimer_u32 = 0U;
    }

    /* Iterate through CAN Tx message table */
    for (lIndex_u16 = 0U;
         lIndex_u16 < (uint16_t)(sizeof(gCanTxMsgTable_sa) / sizeof(gCanTxMsgTable_sa[0]));
         lIndex_u16++)
    {
        if (((lTimer_u32 * CAN_PERIODICITY) %
              gCanTxMsgTable_sa[lIndex_u16].periodMs_u32) == 0U)
        {
            if (CanTx_IsAllowed(gCanTxMsgTable_sa[lIndex_u16].permission_e) == true)
            {
                gCanTxMsgTable_sa[lIndex_u16].TxFunction();
            }
        }
    }

    lTimer_u32++;
}

/**
 * @brief Checks whether CAN transmission is allowed based on permission type.
 *
 * @details
 * Evaluates the given CAN transmission permission against the current system
 * state and returns whether the CAN message is permitted to be transmitted.
 *
 * @param permission_e CAN transmission permission condition.
 *
 * @return
 * true  – Transmission is allowed
 * false – Transmission is not allowed
 *
 * @see systemState.CurrentState
 */

 _Bool CanTx_IsAllowed(e_canTxPermission_t permission_e)
{
    _Bool lRet_b = false;

    switch (permission_e)
    {
        case CAN_TX_ALLOWED_ALWAYS:
            lRet_b = true;
            break;

        case CAN_TX_NOT_ALLOWED_FOTA:
            if ((systemState.CurrentState != state_FOTA) && (bcm_rx.vehicle_state != 8))
            {
                lRet_b = true;
            }
            break;

        case CAN_TX_ALLOWED_FOTA:
        	if((systemState.CurrentState == state_FOTA) || (bcm_rx.vehicle_state == 8) )
        	{
        		lRet_b = true;
        	}
        default:
            lRet_b = false;
            break;
    }

    return lRet_b;
}

 /**
  * @brief Adds a CAN message to the FDCAN transmit FIFO with retry mechanism.
  *
  * @details
  * Attempts to queue a CAN message for transmission using the FDCAN HAL API.
  * A local copy of the transmit header is used for safety, and the function
  * retries the operation up to a predefined number of attempts in case of
  * temporary failures. An error counter is incremented if transmission fails.
  *
  * @param data Pointer to the CAN payload data.
  *
  * @return HAL status indicating success or failure of the transmit request.
  */


HAL_StatusTypeDef can_Addmessage(const uint8_t *data)
{
		FDCAN_TxHeaderTypeDef localTxHeader = TxHeader; // Local copy for thread safety
		int retry_count = 0;
		const int max_retries = 3;
		HAL_StatusTypeDef status;

		do {
			status = HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &localTxHeader, data);
			if (status == HAL_OK) {
				break;
			}
			retry_count++;
			// Optionally, add a small delay here if using RTOS: osDelay(1);
		} while (retry_count < max_retries);

		if (status != HAL_OK) {
			// Log error or increment a diagnostic counter
			debug_fdcan_errorcounter++;
			// Optionally, print/log: printf("CAN Tx failed after %d retries\n", retry_count);
		}
		return status;
}

/**
 * @brief Generic CAN transmit function with notification-based completion.
 *
 * @details
 * Configures the FDCAN transmit header using the provided frame configuration,
 * queues the CAN message for transmission, and waits for a task notification
 * to confirm successful transmission within a defined timeout.
 *
 * @param pCfg  Pointer to CAN transmit frame configuration.
 * @param pData Pointer to CAN payload data.
 *
 * @return
 * HAL_OK       – Message transmitted successfully
 * HAL_ERROR    – Failed to queue the CAN message
 * HAL_TIMEOUT  – Transmission not confirmed within timeout
 */

static HAL_StatusTypeDef CAN_TxGeneric(const s_canTxFrameCfg_t *pCfg,
                                      const uint8_t *pData)
{
    uint32_t notifyFlag_u32;

    TxHeader.Identifier    = pCfg->canId;
    TxHeader.DataLength    = pCfg->dlc;
    TxHeader.MessageMarker = pCfg->marker;

    if (can_Addmessage(pData) != HAL_OK)
    {
        return HAL_ERROR;
    }

    notifyFlag_u32 = ulTaskNotifyTake(pdTRUE,
                                      pdMS_TO_TICKS(CANBUS_DELAY));

    if (notifyFlag_u32 == 1U)
    {
        debug_fdcan_errorcounter = 0U;
    return HAL_OK;
    }

    return HAL_TIMEOUT;
}


/**
 * @brief Transmits a specific BMS CAN message.
 *
 * @details
 * Prepares the payload for the corresponding CAN message (e.g., cell voltages,
 * temperatures, SOC, firmware versions) and calls CAN_TxGeneric to transmit
 * the message over the FDCAN bus. Some messages perform additional processing
 * such as filtering zero voltage readings or scaling SOC values.
 *
 * Each function corresponds to a unique CAN message ID and uses its respective
 * configuration structure.
 *
 * @note
 * - The functions do not return transmission status; errors are handled
 *   internally by CAN_TxGeneric.
 * - Payload arrays are constructed locally for multi-byte signals.
 *
 * @see CAN_TxGeneric
 * @see gCanTxCfg_BmsStatus, gCanTxCfg_BmsCellV1, gCanTxCfg_BmsTel3, etc.
 */


void CAN_Tx_Msg26(void)
{
    /* Populate msg26 fields */
    /* msg26.xxx = ... */

    (void)CAN_TxGeneric(&gCanTxCfg_BmsStatus,
                        msg26.bms_safety_status);
}
void CAN_Tx_MsgSOC(void)
{
    /* Populate msg26 fields */
    /* msg26.xxx = ... */

    (void)CAN_TxGeneric(&gCanTxCfg_SOC,
                        msgSOC.data);
}

void CAN_Tx_Msg28(void)
{
    /* Populate msg28 fields */

    (void)CAN_TxGeneric(&gCanTxCfg_BmsTel1,
    		msg28.msg28arr);
}

void CAN_Tx_Msg30(void)
{
    /* Populate msg30 fields */

    (void)CAN_TxGeneric(&gCanTxCfg_BmsTel2,
                        msg30.arr);
}

void CAN_Tx_Msg111(void)
{
    /* Populate msg111 fields */

    (void)CAN_TxGeneric(&gCanTxCfg_BmsFetTemp,
                        msg111.arr);
}

void CAN_Tx_Msg112(void)
{
    /* Populate msg112 fields */
	uint8_t data[8] = {0};

		data[0] = (uint8_t)msg112.cell_volt1;
		data[1] = (uint8_t)(msg112.cell_volt1>>8);
		data[2] = (uint8_t)msg112.cell_volt2;
		data[3] = (uint8_t )(msg112.cell_volt2>>8);
		data[4] = (uint8_t )msg112.cell_volt3;
		data[5] = (uint8_t)(msg112.cell_volt3>>8);
		data[6] = (uint8_t )msg112.cell_volt4;
		data[7] = (uint8_t)(msg112.cell_volt4>>8);

    (void)CAN_TxGeneric(&gCanTxCfg_BmsCellV1,
    		data);
}


void CAN_Tx_Msg113(void)
{
    /* Populate msg113 fields */

	uint8_t data[8] = {0};

		data[0] = (uint8_t)msg113.cell_volt5;
		data[1] = (uint8_t)(msg113.cell_volt5>>8);
		data[2] = (uint8_t)msg113.cell_volt6;
		data[3] = (uint8_t )(msg113.cell_volt6>>8);
		data[4] = (uint8_t )msg113.cell_volt7;
		data[5] = (uint8_t)(msg113.cell_volt7>>8);
		data[6] = (uint8_t )msg113.cell_volt8;
		data[7] = (uint8_t)(msg113.cell_volt8>>8);

    (void)CAN_TxGeneric(&gCanTxCfg_BmsCellV2,
    		data);
}

void CAN_Tx_Msg114(void)
{
    /* Populate msg114 fields */

	uint8_t data[8] = {0};

		data[0] = (uint8_t)msg114.cell_volt9;
		data[1] = (uint8_t)(msg114.cell_volt9>>8);
		data[2] = (uint8_t)msg114.cell_volt10;
		data[3] = (uint8_t )(msg114.cell_volt10>>8);
		data[4] = (uint8_t )msg114.cell_volt11;
		data[5] = (uint8_t)(msg114.cell_volt11>>8);
		data[6] = (uint8_t )msg114.cell_volt12;
		data[7] = (uint8_t)(msg114.cell_volt12>>8);

    (void)CAN_TxGeneric(&gCanTxCfg_BmsCellV3,
    		data);
}

void CAN_Tx_Msg115(void)
{
    /* Populate msg115 fields */
	uint8_t data[8] = {0};

		data[0] = (uint8_t)msg115.cell_volt13;
		data[1] = (uint8_t)(msg115.cell_volt13>>8);
		data[2] = (uint8_t)msg115.cell_volt14;
		data[3] = (uint8_t )(msg115.cell_volt14>>8);
		data[4] = 0;
		data[5] = 0;
		data[6] = 0;
		data[7] = 0;

    (void)CAN_TxGeneric(&gCanTxCfg_BmsCellV4,
    		data);
}

void CAN_Tx_Msg120(void)
{
    /* Populate msg120 fields */

	uint8_t data[8] = {0};

		data[0] = msg120.fbtemp1;
		data[1] = msg120.fbtemp2;
		data[2] = msg120.fbtemp3;
		data[3] = msg120.fbtemp4;
		data[4] = msg120.fbtemp5;
		data[5] = msg120.fbtemp6;
		data[6] = msg120.fbtemp7;
		data[7] = msg120.sharon;

    (void)CAN_TxGeneric(&gCanTxCfg_BmsBattTemp,
    		data);
}


void CAN_Tx_MsgTEL3(void)
{
		union_soc_data_typdef Ah_Message;
		static uint8_t zero_count = 0;
		static float volatile prev_valid = 0.0f;
		float volatile sample = 0.0f;

	Ah_Message.b.ah = (int16_t)(SOC_Info_Un.SOC_Struct.Ah*10);
	Ah_Message.b.Chg_KWh = (Kwh_Info_Un.Kwh_Struct.Charge_Kwh)*10;
	Ah_Message.b.Dchg_KWh = (Kwh_Info_Un.Kwh_Struct.Discharge_Kwh)*10;

	sample = PackVotgmv;
	if ((systemState.CurrentState == state_CHARGING || systemState.CurrentState == state_DISCHARGING))
	{
		if ((PackVotgmv <= 30.0f) && (filtered_bat_voltage_U16 > 0))
		{
			zero_count++;
			if (zero_count < 5)
			{
				sample = prev_valid; // Ignore isolated zero
			}
			else
			{
				prev_valid = 0.0f; // Accept zero after 5 consecutive
			}
		}
		else
		{
			zero_count = 0;
			prev_valid = PackVotgmv;
		}
	}
	else
	{
		zero_count = 0;
		prev_valid = PackVotgmv;
	}



	Ah_Message.b.packVoltage = (uint16_t)sample;

	 (void)CAN_TxGeneric(&gCanTxCfg_BmsTel3,
			 Ah_Message.data);
}

void CAN_Tx_SWINMsg(void)
{
	CAN_TxGeneric(&gCanTxCfg_BmsSwIn,
			versionno);
}

void CAN_Tx_SWIN1Msg(void)
{
	CAN_TxGeneric(&gCanTxCfg_BmsSwIn1,
			versionno1);
}

void CAN_Tx_HWVNMsg(void)
{
	uint16_t data[4] = {0};

	data[0]=(uint16_t)(PackVotgmv*1000) ;
	data[1]=(uint16_t)(raw_cell_voltages[0][0]<<0|raw_cell_voltages[0][1]<<8);
	data[2]=0;
	data[3]=0;




	CAN_TxGeneric(&gCanTxCfg_BmsHwVn,
						data);
}


