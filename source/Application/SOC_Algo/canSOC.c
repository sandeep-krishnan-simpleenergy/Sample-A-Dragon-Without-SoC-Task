/*
 * canSOC.c
 *
 *  Created on: Jul 30, 2025
 *      Author: Sandeep Krishnan
 */
#include "state_machine.h"
#include "can_bus.h"
#include "canSOC.h"
#include "algoInterface_SOC.h"
#include "bms_protection.h"
#include "current.h"

/**
 * @brief Update SOC algorithm input parameters from CAN signals.
 *
 * This function collects current system values (software state,
 * charger status, cell temperature, voltage, and current)
 * and updates the SOC algorithm input structure.
 */
void SOC_UpdateCanInputParams(void)
{
    SOCalgoInterface_ts lAlgoInterfaceSOC_s;

    lAlgoInterfaceSOC_s.input_s.SoftwareState_u8 = SOC_AlgoInterfaceGetSoftwareStatus();
    lAlgoInterfaceSOC_s.input_s.ChargerStatus_b  = SOC_AlgoInterfaceGetChargerStatus();
    lAlgoInterfaceSOC_s.input_s.CellTemp_f       = SOC_AlgoInterfaceGetCellTemp();
    lAlgoInterfaceSOC_s.input_s.CellVoltage_f    = SOC_AlgoInterfaceGetVoltageReading();
    lAlgoInterfaceSOC_s.input_s.CellCurrent_f    = SOC_AlgoInterfaceGetCurrentReading();

    SOC_AlgoInterfaceSetInputParams(&lAlgoInterfaceSOC_s);
}

/**
 * @brief Update CAN message outputs from SOC algorithm results.
 *
 * This function retrieves SOC algorithm output values
 * and updates corresponding CAN messages.
 */
void SOC_UpdatecanOutputParams(void)
{
    SOCalgoInterface_ts lAlgoInterfaceSOC_s;

    SOC_AlgoInterfaceGetOutputParams(&lAlgoInterfaceSOC_s);


    msgSOC.b.ASOC_u16 	 = lAlgoInterfaceSOC_s.output_s.ASOC_f * 100;
    msgSOC.b.USOC_u16  	 = lAlgoInterfaceSOC_s.output_s.USOC_f * 100;
    msg28.b.USOC_u8      = lAlgoInterfaceSOC_s.output_s.USOC_u8;
    msg28.b.ASOC_u8      = lAlgoInterfaceSOC_s.output_s.ASOC_u8;
}

/**
 * @brief SOC CAN processing routine.
 *
 * Runs the sequence of updating inputs, executing periodic
 * SOC algorithm, and updating outputs to CAN messages.
 */
void SOC_CanProcess(void)
{
    SOC_UpdateCanInputParams();
    SOC_AlgoInterfacePeriodic();
    SOC_UpdatecanOutputParams();
}

/**
 * @brief Get current measurement for SOC algorithm.
 *
 * Reads current value from INA module.
 *
 * @return Current measurement (raw data units).
 */
float SOC_AlgoInterfaceGetCurrentReading(void)
{
    return ina.ina_current.data;
}

/**
 * @brief Get voltage reading for SOC algorithm.
 *
 * Provides the minimum cell voltage from global measurement.
 *
 * @return Minimum cell voltage (float).
 */
float SOC_AlgoInterfaceGetVoltageReading(void)
{
    return gMinCellVolt_f;
}

/**
 * @brief Get charger connection status for SOC algorithm.
 *
 * Checks if charger is connected or if system is in charging state.
 *
 * @return true if charger is connected/charging, false otherwise.
 */
_Bool SOC_AlgoInterfaceGetChargerStatus(void)
{
    _Bool lChargerStatus_b = 0;

    if ((bcm_rx.connected_charger == 1) || (systemState.CurrentState == state_PBPCHARGING))
    {
        lChargerStatus_b = 1;
    }
    else
    {
        lChargerStatus_b = 0;
    }

    return lChargerStatus_b;
}

/**
 * @brief Get software state for SOC algorithm.
 *
 * Retrieves the current BMS state from CAN message 26.
 *
 * @return Software state (uint8_t).
 */
uint8_t SOC_AlgoInterfaceGetSoftwareStatus(void)
{
    return msg26.b.bmsstate;
}

/**
 * @brief Get maximum cell temperature for SOC algorithm.
 *
 * Provides the maximum cell temperature from protection module.
 *
 * @return Maximum cell temperature in Celsius (float).
 */
float SOC_AlgoInterfaceGetCellTemp(void)
{
    return MaxCellTemp;
}
