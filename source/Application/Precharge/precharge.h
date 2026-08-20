/**
 * @file precharge.h
 * @author Swastik
 * @brief Internal precharge module configuration, error flags, and runtime data.
 * @version 0.1
 * @date 2026-05-27
 *
 * @copyright Copyright (c) 2026
 */


#include "api_precharge.h"

#ifndef PRECHARGE_H_
#define PRECHARGE_H_


#define PRECHARGE_1RC_VOLTAGE_RATIO                (0.63f)
#define PRECHARGE_HALF_RC_VOLTAGE_RATIO            (0.40f)
#define PRE_CHG_MIN_BATT_VOLTAGE                   (0.0f)

/* Precharge timing configuration */
#define PRECHARGE_TIMEOUT_DURATION_MS              (2000U)  /**< Maximum allowed precharge duration */
#define PRECHARGE_PULSE_ON_OFF_DURATION_MS         (3U)     /**< ON/OFF duration during initial pulse mode */
#define PRECHARGE_PULSE_COUNT                      (3U)    /**< Number of initial precharge pulses */
#define PRECHARGE_PULSE_WINDOW_MS                  (PRECHARGE_PULSE_ON_OFF_DURATION_MS * PRECHARGE_PULSE_COUNT * 2U) /**< Total pulse mode window */

/* Voltage rise / dv-dt monitoring */
#define PRECHARGE_DV_DT_MIN_RISE_V                 (0.5f)   /**< Minimum expected voltage rise for dv/dt validation */
#define PRECHARGE_DV_DT_MIN_RISE_V_1               (0.05f)  /**< Minimum expected voltage rise for dv/dt validation */
#define PRECHARGE_DV_DT_INVALID_RISE_LIMIT         (2U)     /**< Allowed consecutive invalid dv/dt samples */
#define PRECHARGE_DV_DT_INVALID_RISE_LIMIT_1       (6U)     /**< Allowed consecutive invalid dv/dt samples */
#define PRECHARGE_DV_DT_DISABLE_THRESHOLD_V_1      (36.0f)  /**< Disable dv/dt check above this voltage */
#define PRECHARGE_DV_DT_DISABLE_THRESHOLD_V        (26.0f)  /**< Disable dv/dt check above this voltage */

/* Precharge completion threshold */
#define PRECHARGE_FINAL_VOLTAGE_RATIO              (0.95f)  /**< Precharge completion threshold: 95% of pack voltage */
#define PRE_CHG_VOLTAGE_DROP                       (3.50f)

/* Resistor energy monitoring */
#define PRECHARGE_RESISTOR_ENERGY_LIMIT_J          (4.0f)   /**< Energy limit per resistor in Joules */
#define PRECHARGE_RESISTOR_VALUE_OHM               (100.0f) /**< Individual precharge resistor value */
#define PRECHARGE_ENERGY_SAMPLING_INTERVAL_SEC     (0.01f)  /**< Energy calculation interval: 10 ms */

/* Cooling period */
#define PRECHARGE_COOLDOWN_TIME_MS                 (1000U)  /**< Cooling time before retry */

/* Pack voltage filtering */
#define PRECHARGE_PACK_VTG_AVERAGE_COUNT_MAX       (10U)    /**< Number of samples for pack voltage averaging */

/**
 * @brief Precharge error flags.
 */
typedef union
{
    uint8_t prechargeErrorCode_u8; /**< Complete precharge error byte */

    struct
    {
        uint8_t prechargeTimeoutError_u1 : 1; /**< Precharge timeout occurred */
        uint8_t prechargeDvdtError_u1    : 1; /**< Voltage rise/dv-dt validation failed */
        uint8_t prechargeEnergyError_u1  : 1; /**< Resistor energy limit exceeded */
        uint8_t reserved_u5              : 5; /**< Reserved for future error flags */
    };
} u_prechargeErrors;

/**
 * @brief Precharge runtime control structure.
 */
typedef struct
{
    e_prechargeStates state_e;          /**< Current precharge state */
    u_prechargeErrors error_u;          /**< Precharge error status */

    e_prechargeStatus requested_e;      /**< Precharge request status */
    e_prechargeStatus fetStatus_e;      /**< Precharge FET command/status */
    e_prechargeStatus completed_e;      /**< Precharge completion status */

    float packVtgAccumulator_f;         /**< Accumulator for pack voltage averaging */
    uint8_t packVtgAccCounter_u8;       /**< Pack voltage averaging sample counter */

    float lastRefPackVtg_f;             /**< Previous reference voltage for dv/dt check */
    float energyAccumulated_f;          /**< Accumulated resistor energy in Joules */

    uint16_t counter_u16;               /**< General purpose timing counter in ms */
    uint8_t pulseDurationCounter_u8;    /**< Counter for pulse ON/OFF duration */
    uint8_t dvdtErrorCounter_u8;        /**< Consecutive dv/dt failure counter */

} s_precharge;

extern volatile s_precharge gPreCharge_s;
extern volatile uint16_t gAccumulatedVoltage_u16,gEnergyAccumulated_u16,gEnergyErrorCode_u16,gInputBatVoltage_u16;

#endif /* PRECHARGE_H_ */
