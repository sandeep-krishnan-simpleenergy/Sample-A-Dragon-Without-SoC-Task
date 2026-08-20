/*
 * can_tx.h
 *
 *  Created on: Jan 20, 2026
 *      Author: Sandeep Krishnan
 */

#ifndef CAN_BUS_CAN_TX_CAN_TX_H_
#define CAN_BUS_CAN_TX_CAN_TX_H_

#include "can_bus.h"
#include "config.h"
#include "main.h"
#include "masterConfig.h"
#include "precharge.h"


// #endif

#define CANID_DIAGNOSTICS1 0xC10FFF1
#define CANID_DIAGNOSTICS2 0xC11FFF1
#define CANID_DIAGNOSTICS3 0xC12FFF1

typedef enum
{
	CAN_TX_ALLOWED_ALWAYS = 0,
    CAN_TX_ALLOWED_FOTA,
    CAN_TX_NOT_ALLOWED_FOTA
} e_canTxPermission_t;

typedef struct
{
    void (*TxFunction)(void);
    uint16_t periodMs_u32;
    e_canTxPermission_t permission_e;
} s_canTxMsgConfig_t;

typedef struct
{
    uint32_t canId;
    uint8_t  dlc;
    uint8_t  marker;
} s_canTxFrameCfg_t;

/* ---------- BMS Status / Telemetry ---------- */

static const s_canTxFrameCfg_t gCanTxCfg_BmsStatus =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_STATUS,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 0U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsTel1 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_TEL1,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 1U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsTel2 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_TEL2,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 2U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsTel3 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_TEL3,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 3U
};

/* ---------- Temperature ---------- */

static const s_canTxFrameCfg_t gCanTxCfg_BmsBattTemp =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_BATTTEMP,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 4U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsFetTemp =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_FETTEMP,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 5U
};

/* ---------- Cell Voltages ---------- */

static const s_canTxFrameCfg_t gCanTxCfg_BmsCellV1 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_CELLV1,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 6U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsCellV2 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_CELLV2,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 7U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsCellV3 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_CELLV3,
    .dlc    = FDCAN_DLC_BYTES_8,
     8U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsCellV4 =
{
    .canId  =  MASTER_CONFIGURATION_CANID_BMS_CELLV4,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 9U
};

/* ---------- Switch / Hardware ---------- */

static const s_canTxFrameCfg_t gCanTxCfg_BmsSwIn1 =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_SWIN1,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 10U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsSwIn =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_SWIN,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 11U
};

static const s_canTxFrameCfg_t gCanTxCfg_BmsHwVn =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_HWVN,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 12U
};

static const s_canTxFrameCfg_t gCanTxCfg_SOC =
{
    .canId  = MASTER_CONFIGURATION_CANID_BMS_SOX,
    .dlc    = FDCAN_DLC_BYTES_8,
    .marker = 13U
};

void CAN_Tx_Msg26(void);
void CAN_Tx_MsgSOC(void);
void CAN_Tx_Msg28(void);
void CAN_Tx_Msg30(void);
void CAN_Tx_Msg111(void);
void CAN_Tx_Msg112(void);
void CAN_Tx_Msg113(void);
void CAN_Tx_Msg114(void);
void CAN_Tx_Msg115(void);
void CAN_Tx_Msg120(void);
void CAN_Tx_MsgTEL3(void);
void CAN_Tx_HWVNMsg(void);
void CAN_Tx_SWIN1Msg(void);
void CAN_Tx_SWINMsg(void);

HAL_StatusTypeDef can_Addmessage(const uint8_t *data);
_Bool CanTx_IsAllowed(e_canTxPermission_t permission);

#endif /* CAN_BUS_CAN_TX_CAN_TX_H_ */
