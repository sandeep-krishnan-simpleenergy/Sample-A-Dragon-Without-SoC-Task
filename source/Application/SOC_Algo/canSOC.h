/*
 * canSOC.h
 *
 *  Created on: Jul 30, 2025
 *      Author: Sandeep Krishnan
 */

#ifndef APPLICATION_SOC_ALGO_CANSOC_H_
#define APPLICATION_SOC_ALGO_CANSOC_H_

#include <stdint.h>
#include <stdbool.h>

/* ========================================================================== */
/*                            FUNCTION PROTOTYPES                             */
/* ========================================================================== */

/**
 * @brief Update SOC algorithm input parameters from CAN signals.
 */
void SOC_UpdateCanInputParams(void);

/**
 * @brief Update CAN message outputs from SOC algorithm results.
 */
void SOC_UpdatecanOutputParams(void);

/**
 * @brief SOC CAN processing routine.
 *
 * Runs input update, periodic SOC algorithm, and output update.
 */
void SOC_CanProcess(void);

/**
 * @brief Get current measurement for SOC algorithm.
 *
 * @return Current measurement (raw data units).
 */
float SOC_AlgoInterfaceGetCurrentReading(void);

/**
 * @brief Get voltage reading for SOC algorithm.
 *
 * @return Minimum cell voltage (float).
 */
float SOC_AlgoInterfaceGetVoltageReading(void);

/**
 * @brief Get charger connection status for SOC algorithm.
 *
 * @return true if charger is connected/charging, false otherwise.
 */
_Bool SOC_AlgoInterfaceGetChargerStatus(void);

/**
 * @brief Get software state for SOC algorithm.
 *
 * @return Software state (uint8_t).
 */
uint8_t SOC_AlgoInterfaceGetSoftwareStatus(void);

/**
 * @brief Get maximum cell temperature for SOC algorithm.
 *
 * @return Maximum cell temperature in Celsius (float).
 */
float SOC_AlgoInterfaceGetCellTemp(void);

#endif /* APPLICATION_SOC_ALGO_CANSOC_H_ */
