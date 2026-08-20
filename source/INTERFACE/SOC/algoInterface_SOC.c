/*
 * algoInterface_SOC.c
 *
 *  Created on: Jul 30, 2025
 *      Author: Sandeep Krishnan
 */

#include "algoInterface_SOC.h"
#include "SOC_EKF.h"

#include "state_machine.h"
#include "can_bus.h"
#include "canSOC.h"
#include "algoInterface_SOC.h"
#include "bms_protection.h"
#include "current.h"
/* ========================================================================== */
/*                             GLOBAL VARIABLES                               */
/* ========================================================================== */
 real32_T Cell_Current_SOC_EKF;/* '<Root>/Cell_current' */
 real32_T Cell_voltage_SOC_EKF;/* '<Root>/Cell_voltage' */
 boolean_T Charger_Status_SOC_EKF;/* '<Root>/Charger_status' */
 real32_T State_SOC_EKF; /* '<Root>/State' */
 real32_T T_Cell_SOC_EKF;/* '<Root>/T_cell' */

SOCalgoInterface_ts gAlgoInterfaceSOC_s;

/* ========================================================================== */
/*                          FUNCTION DEFINITIONS                              */
/* ========================================================================== */

/**
 * @brief Initialize SOC algorithm interface.
 *
 * Sets all input/output fields to zero and initializes the SOC algorithm model.
 */
void SOC_AlgoInterfaceInit(void)
{
    gAlgoInterfaceSOC_s.input_s.SoftwareState_u8 = 0U;
    gAlgoInterfaceSOC_s.input_s.ChargerStatus_b  = 0U;
    gAlgoInterfaceSOC_s.input_s.CellTemp_f       = 0.0f;
    gAlgoInterfaceSOC_s.input_s.CellVoltage_f    = 0.0f;
    gAlgoInterfaceSOC_s.input_s.CellCurrent_f    = 0.0f;

    gAlgoInterfaceSOC_s.output_s.ASOC_u8 = 0U;
    gAlgoInterfaceSOC_s.output_s.USOC_u8 = 0U;
    gAlgoInterfaceSOC_s.output_s.USOC_f  = 0U;
    gAlgoInterfaceSOC_s.output_s.ASOC_f  = 0U;

    SOC_EKF_initialize();
}

/**
 * @brief Periodic SOC algorithm interface processing.
 *
 * Updates input parameters, executes SOC algorithm step,
 * and updates output parameters.
 */
void SOC_AlgoInterfacePeriodic(void)
{
    SOC_AlgoUpdateInputParams();


    SOC_EKF_step();


    SOC_AlgoUpdateOutputParams();
}

/**
 * @brief Update SOC algorithm model input variables.
 */
void SOC_AlgoUpdateInputParams(void)
{
	State_SOC_EKF          = gAlgoInterfaceSOC_s.input_s.SoftwareState_u8;
	Charger_Status_SOC_EKF = gAlgoInterfaceSOC_s.input_s.ChargerStatus_b;
    T_Cell_SOC_EKF         = gAlgoInterfaceSOC_s.input_s.CellTemp_f;
    Cell_voltage_SOC_EKF   = gAlgoInterfaceSOC_s.input_s.CellVoltage_f;
    Cell_Current_SOC_EKF   = gAlgoInterfaceSOC_s.input_s.CellCurrent_f;
}

/**
 * @brief Update SOC algorithm interface with results from the model.
 */
void SOC_AlgoUpdateOutputParams(void)
{
    gAlgoInterfaceSOC_s.output_s.ASOC_u8 = Cell_ASOC_uint8_SOC_EKF;
    gAlgoInterfaceSOC_s.output_s.USOC_u8 = Cell_USOC_uint8_SOC_EKF;
    gAlgoInterfaceSOC_s.output_s.ASOC_f = ASOC_Float_SOC_EKF;//rtASOC_Float;
	gAlgoInterfaceSOC_s.output_s.USOC_f = USOC_Float_SOC_EKF;//rtUSOC_Float;
}

/**
 * @brief Set input parameters for SOC algorithm interface.
 *
 * @param[in] aAlgoInterfaceSOC_s Pointer to struct containing new input values.
 */
void SOC_AlgoInterfaceSetInputParams(SOCalgoInterface_ts* aAlgoInterfaceSOC_s)
{
    gAlgoInterfaceSOC_s.input_s.SoftwareState_u8 = aAlgoInterfaceSOC_s->input_s.SoftwareState_u8;
    gAlgoInterfaceSOC_s.input_s.ChargerStatus_b  = aAlgoInterfaceSOC_s->input_s.ChargerStatus_b;
    gAlgoInterfaceSOC_s.input_s.CellTemp_f       = aAlgoInterfaceSOC_s->input_s.CellTemp_f;
    gAlgoInterfaceSOC_s.input_s.CellVoltage_f    = aAlgoInterfaceSOC_s->input_s.CellVoltage_f;
    gAlgoInterfaceSOC_s.input_s.CellCurrent_f    = aAlgoInterfaceSOC_s->input_s.CellCurrent_f;
}

/**
 * @brief Retrieve SOC algorithm interface output parameters.
 *
 * @param[out] aAlgoInterfaceSOC_s Pointer to struct where output values are stored.
 */
void SOC_AlgoInterfaceGetOutputParams(SOCalgoInterface_ts* aAlgoInterfaceSOC_s)
{
	aAlgoInterfaceSOC_s->output_s.ASOC_f = gAlgoInterfaceSOC_s.output_s.ASOC_f;
	aAlgoInterfaceSOC_s->output_s.USOC_f = gAlgoInterfaceSOC_s.output_s.USOC_f;
    aAlgoInterfaceSOC_s->output_s.ASOC_u8 = gAlgoInterfaceSOC_s.output_s.ASOC_u8;
    aAlgoInterfaceSOC_s->output_s.USOC_u8 = gAlgoInterfaceSOC_s.output_s.USOC_u8;
}
