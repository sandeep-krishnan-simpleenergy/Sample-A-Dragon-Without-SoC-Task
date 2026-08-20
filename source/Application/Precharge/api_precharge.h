/**
 * @file api_precharge.h
 * @author Swastik
 * @brief Precharge module API, state machine, status, and error definitions.
 * @version 0.1
 * @date 2026-05-27
 *
 * @copyright Copyright (c) 2026
 */
#include "main.h"

#ifndef API_PRECHARGE_H_
#define API_PRECHARGE_H_

/**
 * @brief Generic precharge operation status.
 */
typedef enum
{
    E_PRECHARGE_OK = 0,     /**< Precharge operation successful */
    E_PRECHARGE_NOT_OK,     /**< Precharge operation failed */
} e_prechargeStatus;

/**
 * @brief Precharge state machine states.
 */
typedef enum
{
    E_PRECHARGE_STATE_INIT = 0,        /**< Initialize precharge module */
    E_PRECHARGE_STATE_CONFIGURE,       /**< Configure precharge parameters */
    E_PRECHARGE_STATE_IN_PROGRESS,     /**< Precharge sequence is running */
    E_PRECHARGE_STATE_COMPLETED,       /**< Precharge completed successfully */
    E_PRECHARGE_STATE_ERROR,           /**< Precharge error detected */
    E_PRECHARGE_STATE_COOLING_PERIOD,  /**< Cooling period before retry */
} e_prechargeStates;

/**
 * @brief Initialize the precharge module.
 */
void prechargeInit(void);

/**
 * @brief 1 ms periodic precharge process.
 */
void precharge1msProcess(void);

/**
 * @brief Get current precharge request status.
 *
 * @return e_prechargeStatus Current precharge request status.
 */
e_prechargeStatus prechargeGetRequestStatus_e(void);

/**
 * @brief Set precharge request.
 *
 * @return e_prechargeStatus Status of precharge request update.
 */
e_prechargeStatus prechargeSetPrechargeRequest_e(void);

/**
 * @brief 
 * 
 * @return e_prechargeStatus 
 */
e_prechargeStatus prechargeGetCompletionStatus_e(void);

/**
 * @brief 
 * 
 * @return uint8_t 
 */
uint8_t prechargerGetErrorCode_u8(void);
void prechargeResetData(void);

void timer1ms_Init(void);
void timer1ms_DeInit(void);
void timer1ms_StartIT(void);
void timer1ms_StopIT(void);

#endif /* API_PRECHARGE_H_ */
