/*
 * api_algoInterface_SOC.h
 *
 *  Created on: Jul 30, 2025
 *      Author: Sandeep Krishnan
 */

#ifndef INTERFACE_SOC_API_ALGOINTERFACE_SOC_H_
#define INTERFACE_SOC_API_ALGOINTERFACE_SOC_H_

#include "main.h"

/* ========================================================================== */
/*                           TYPE DEFINITIONS                                 */
/* ========================================================================== */

/**
 * @brief SOC algorithm output parameters structure.
 */
typedef struct
{
    uint8_t ASOC_u8;   /**< Absolute State of Charge */
    uint8_t USOC_u8;   /**< Usable State of Charge   */
    float ASOC_f;
    float USOC_f;
} SOCalgoInterfaceOutput_ts;

/**
 * @brief SOC algorithm input parameters structure.
 */
typedef struct
{
    float    CellCurrent_f;     /**< Cell current in Amperes   */
    float    CellVoltage_f;     /**< Cell voltage in Volts     */
    float    CellTemp_f;        /**< Cell temperature in °C    */
    _Bool    ChargerStatus_b;   /**< Charger status (true/false) */
    uint8_t  SoftwareState_u8;  /**< Software state indicator  */
} SOCalgoInterfaceInput_ts;

#endif /* INTERFACE_SOC_API_ALGOINTERFACE_SOC_H_ */
