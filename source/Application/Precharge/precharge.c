/**
 * @file precharge.c
 * @author Swastik
 * @brief Precharge state machine implementation.
 * @version 0.1
 * @date 2026-05-27
 */

#include "api_precharge.h"
#include "precharge.h"
#include "main.h"
#include "state_machine.h"
#include "bms_protection.h"
#include "stm32l5xx_it.h"

volatile s_precharge gPreCharge_s;
volatile uint16_t gAccumulatedVoltage_u16=0,gEnergyAccumulated_u16=0,gEnergyErrorCode_u16=0,gInputBatVoltage_u16=0;
volatile float gRCThreshold_f = 0.0f;
volatile float gHalfRCThreshold_f = 0.0f;
/**
 * @brief Reset precharge runtime variables.
 */


/**
 * @brief Execute precharge monitoring and protection logic.
 */
static void prechargeOnProgressTask(void);

void prechargeResetData(void)
{
    gPreCharge_s.error_u.prechargeErrorCode_u8 = 0U;

    gPreCharge_s.state_e = E_PRECHARGE_STATE_INIT;

    gPreCharge_s.requested_e = E_PRECHARGE_NOT_OK;
    gPreCharge_s.fetStatus_e = E_PRECHARGE_NOT_OK;
    gPreCharge_s.completed_e = E_PRECHARGE_NOT_OK;

    gPreCharge_s.packVtgAccumulator_f = 0.0f;
    gPreCharge_s.packVtgAccCounter_u8 = 0U;
    gPreCharge_s.lastRefPackVtg_f = 0.0f;
    gPreCharge_s.energyAccumulated_f = 0.0f;

    gPreCharge_s.counter_u16 = 0U;
    gPreCharge_s.pulseDurationCounter_u8 = 0U;
    gPreCharge_s.dvdtErrorCounter_u8 = 0U;
}

void prechargeInit(void)
{
    prechargeResetData();
}

void precharge1msProcess(void)
{
    switch (gPreCharge_s.state_e)
    {
        case E_PRECHARGE_STATE_INIT:
        {
            if (gPreCharge_s.requested_e == E_PRECHARGE_OK)
            {
                gPreCharge_s.state_e = E_PRECHARGE_STATE_CONFIGURE;
            }
        }
        break;

        case E_PRECHARGE_STATE_CONFIGURE:
        {
            /* Configure ADC placeholder */
            
            HAL_ADC_Stop_DMA(&hadc1);
            HAL_ADC_DeInit(&hadc1);
            gRCThreshold_f = PRE_CHG_1RC_MEASUREMENT();
		    gHalfRCThreshold_f = PRE_CHG_HALF_RC_VOLTAGE_MEASUREMENT();
		    gInputBatVoltage_u16 = sumofcellvolt*1000;
//            ADC_Config_PackVoltage();
            /* Configure/start 1ms timer placeholder */

            gPreCharge_s.error_u.prechargeErrorCode_u8 = 0U;
            gPreCharge_s.completed_e = E_PRECHARGE_NOT_OK;
     

            gPreCharge_s.counter_u16 = 0U;
            gPreCharge_s.pulseDurationCounter_u8 = 0U;
            gPreCharge_s.dvdtErrorCounter_u8 = 0U;
            gPreCharge_s.packVtgAccumulator_f = 0.0f;
            gPreCharge_s.packVtgAccCounter_u8 = 0U;
            gPreCharge_s.lastRefPackVtg_f = 0.0f;
            gPreCharge_s.energyAccumulated_f = 0.0f;

            /* Turn ON precharge FET placeholder */
            PRE_CHG(1);
            gPreCharge_s.fetStatus_e = E_PRECHARGE_OK;
            gPreCharge_s.state_e = E_PRECHARGE_STATE_IN_PROGRESS;
        }
        break;

        case E_PRECHARGE_STATE_IN_PROGRESS:
        {
            prechargeOnProgressTask();

            if (gPreCharge_s.error_u.prechargeErrorCode_u8 > 0U)
            {
                /* Turn OFF precharge FET placeholder */
                gPreCharge_s.fetStatus_e = E_PRECHARGE_NOT_OK;

                gPreCharge_s.counter_u16 = 0U;
                gPreCharge_s.state_e = E_PRECHARGE_STATE_ERROR;
            }
            else if (gPreCharge_s.completed_e == E_PRECHARGE_OK)
            {
                /* Turn OFF precharge FET placeholder after precharge completion */
                gPreCharge_s.fetStatus_e = E_PRECHARGE_NOT_OK;

                gPreCharge_s.counter_u16 = 0U;
                gPreCharge_s.state_e = E_PRECHARGE_STATE_COMPLETED;
            }
            else
            {
                /* Continue precharge */
            }
        }
        break;

        case E_PRECHARGE_STATE_COMPLETED:
        {
            /* Precharge completed. Higher layer can close main path/contactors. */
        	gEnergyAccumulated_u16 = gPreCharge_s.energyAccumulated_f*1000;
            gPreCharge_s.state_e=E_PRECHARGE_STATE_COOLING_PERIOD;
        }
        break;

        case E_PRECHARGE_STATE_ERROR:
        {
            /* Keep precharge FET OFF during error */
            PRE_CHG(0);
            gEnergyAccumulated_u16 = gPreCharge_s.energyAccumulated_f*1000;
            gEnergyErrorCode_u16 = gPreCharge_s.error_u.prechargeErrorCode_u8;
            gPreCharge_s.fetStatus_e = E_PRECHARGE_OK;
            gPreCharge_s.fetStatus_e = E_PRECHARGE_NOT_OK;
//            Change_State(state_FAULT);
            gPreCharge_s.counter_u16 = 0U;
            gPreCharge_s.state_e = E_PRECHARGE_STATE_COOLING_PERIOD;
        }
        break;

        case E_PRECHARGE_STATE_COOLING_PERIOD:
        {
            gPreCharge_s.counter_u16++;

            if (gPreCharge_s.counter_u16 >= PRECHARGE_COOLDOWN_TIME_MS)
            {
                /* Reset full precharge runtime data after cooling period */
                timer1ms_StopIT();
                timer1ms_DeInit();
                /* Disable 1ms timer interrupt placeholder */
            }
        }
        break;

        default:
        {
            gPreCharge_s.state_e = E_PRECHARGE_STATE_ERROR;
        }
        break;
    }
}

static void prechargeOnProgressTask(void)
{
    float lPackVtg_f = 0.0f;
    float lVbat_f = 0.0f;
    float lVdiff_f = 0.0f;

    lVbat_f= sumofcellvolt;
    lPackVtg_f= PRE_CHG_PACK_VOLTAGE_MEASUREMENT();
    /*
     * ADC placeholder:
     * lPackVtg_f = prechargeReadDcLinkVoltage();
     * lVbat_f    = prechargeReadBatteryVoltage();
     */

    gPreCharge_s.counter_u16++;

    if (gPreCharge_s.counter_u16 >= PRECHARGE_TIMEOUT_DURATION_MS)
    {
        gPreCharge_s.error_u.prechargeTimeoutError_u1 = 1U;
    }


    if (gPreCharge_s.counter_u16 <= PRECHARGE_PULSE_WINDOW_MS)
    {
        gPreCharge_s.pulseDurationCounter_u8++;

        if (gPreCharge_s.pulseDurationCounter_u8 >= PRECHARGE_PULSE_ON_OFF_DURATION_MS)
        {
            if (gPreCharge_s.fetStatus_e == E_PRECHARGE_OK)
            {
                PRE_CHG(0);

                /* Turn OFF precharge FET placeholder */
                gPreCharge_s.fetStatus_e = E_PRECHARGE_NOT_OK;
            }
            else
            {
                /* Turn ON precharge FET placeholder */
                PRE_CHG(1);

                gPreCharge_s.fetStatus_e = E_PRECHARGE_OK;
            }

            gPreCharge_s.pulseDurationCounter_u8 = 0U;
        }
    }
    else
    {
        /* After pulse window, keep precharge FET continuously ON */
    	PRE_CHG(1);
        gPreCharge_s.fetStatus_e = E_PRECHARGE_OK;
    }

    gPreCharge_s.packVtgAccumulator_f += lPackVtg_f;
    gPreCharge_s.packVtgAccCounter_u8++;

    if (gPreCharge_s.packVtgAccCounter_u8 >= PRECHARGE_PACK_VTG_AVERAGE_COUNT_MAX)
    {
        gPreCharge_s.packVtgAccumulator_f =
            gPreCharge_s.packVtgAccumulator_f / (float)PRECHARGE_PACK_VTG_AVERAGE_COUNT_MAX;

        if (gPreCharge_s.packVtgAccumulator_f < gHalfRCThreshold_f)
        {
            if ((gPreCharge_s.packVtgAccumulator_f - gPreCharge_s.lastRefPackVtg_f) >= PRECHARGE_DV_DT_MIN_RISE_V)
            {
                gPreCharge_s.dvdtErrorCounter_u8 = 0U;
            }
            else
            {
                gPreCharge_s.dvdtErrorCounter_u8++;
            }

            if (gPreCharge_s.dvdtErrorCounter_u8 >= PRECHARGE_DV_DT_INVALID_RISE_LIMIT)
            {
                gPreCharge_s.error_u.prechargeDvdtError_u1 = 1U;
            }

        }
        else if (gPreCharge_s.packVtgAccumulator_f < gRCThreshold_f)
		{
            if ((gPreCharge_s.packVtgAccumulator_f - gPreCharge_s.lastRefPackVtg_f) >= PRECHARGE_DV_DT_MIN_RISE_V_1)
            {
                gPreCharge_s.dvdtErrorCounter_u8 = 0U;
            }
            else
            {
                gPreCharge_s.dvdtErrorCounter_u8++;
            }

            if (gPreCharge_s.dvdtErrorCounter_u8 >= PRECHARGE_DV_DT_INVALID_RISE_LIMIT_1)
            {
                gPreCharge_s.error_u.prechargeDvdtError_u1 = 1U;
            }

		}
        else
        {

        }


        lVdiff_f = lVbat_f - gPreCharge_s.packVtgAccumulator_f;

        if (lVdiff_f > 0.0f)
        {
            gPreCharge_s.energyAccumulated_f +=
                ((lVdiff_f * lVdiff_f) / PRECHARGE_RESISTOR_VALUE_OHM) *
                PRECHARGE_ENERGY_SAMPLING_INTERVAL_SEC;
        }

        if (gPreCharge_s.energyAccumulated_f > PRECHARGE_RESISTOR_ENERGY_LIMIT_J)
        {
            gPreCharge_s.error_u.prechargeEnergyError_u1 = 1U;
        }

        if (gPreCharge_s.packVtgAccumulator_f >= (lVbat_f - PRE_CHG_VOLTAGE_DROP))
        {
            gPreCharge_s.completed_e = E_PRECHARGE_OK;
        }


        gAccumulatedVoltage_u16 = gPreCharge_s.packVtgAccumulator_f*1000;
        gEnergyAccumulated_u16 =  gPreCharge_s.energyAccumulated_f * 1000;

        gPreCharge_s.lastRefPackVtg_f = gPreCharge_s.packVtgAccumulator_f;

        gPreCharge_s.packVtgAccumulator_f = 0.0f;
        gPreCharge_s.packVtgAccCounter_u8 = 0U;
    }
}

e_prechargeStatus prechargeSetPrechargeRequest_e(void)
{
    e_prechargeStatus lReturn_e = E_PRECHARGE_NOT_OK;

    if (gPreCharge_s.requested_e == E_PRECHARGE_NOT_OK)
    {
        /* Configure/start 1ms timer */
        timer1ms_Init();
        timer1ms_StartIT();
        gPreCharge_s.requested_e = E_PRECHARGE_OK;
        lReturn_e = E_PRECHARGE_OK;
    }

    return lReturn_e;
}

e_prechargeStatus prechargeGetRequestStatus_e(void)
{
    return gPreCharge_s.requested_e;
}

uint8_t prechargerGetErrorCode_u8(void)
{
   return gPreCharge_s.error_u.prechargeErrorCode_u8;
}
e_prechargeStatus prechargeGetCompletionStatus_e(void)
{
    return gPreCharge_s.completed_e;
}

void timer1ms_Init(void)
{
//	TIM7_Init();

}
void timer1ms_StartIT(void)
{
//	HAL_TIM_Base_Start_IT(&htim7);
}

void timer1ms_StopIT(void)
{
//	HAL_TIM_Base_Stop_IT(&htim7);
}

void timer1ms_DeInit(void)
{
//	HAL_TIM_Base_DeInit(&htim7);
}
