/*
 * File: SOC_EKF.c
 *
 * Code generated for Simulink model 'SOC_EKF'.
 *
 * Model version                  : 9.1
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Wed Jul 15 18:06:44 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "SOC_EKF.h"
#include <math.h>
#include "rtwtypes.h"
#include <string.h>
#include "zero_crossing_types.h"

/* Exported data definition */

/* Data with Exported storage */
real32_T ASOC_Float_SOC_EKF;           /* '<Root>/ASOC_Float' */
uint8_T Cell_ASOC_uint8_SOC_EKF;       /* '<Root>/Cell_ASOC_uint8' */
uint8_T Cell_USOC_uint8_SOC_EKF;       /* '<Root>/Cell_USOC_uint8' */
real32_T Predicted_Terminal_Voltage_SOC_;/* '<Root>/Predicted_Terminal_Voltage' */
real32_T USOC_Float_SOC_EKF;           /* '<Root>/USOC_Float' */
real32_T V1_SOC_EKF;                   /* '<Root>/V1' */
real32_T V2_SOC_EKF;                   /* '<Root>/V2' */
real32_T Voltage_Error_SOC_EKF;        /* '<Root>/Voltage_Error' */
real32_T x1_SOC_EKF;                   /* '<Root>/x1' */
real32_T x2_SOC_EKF;                   /* '<Root>/x2' */

/* Block signals and states (default storage) */
DW_SOC_EKF DW_l_SOC_EKF;

/* Previous zero-crossings (trigger) states */
PrevZCX_SOC_EKF PrevZCX_p_SOC_EKF;

/* Real-time model */
static RT_MODEL_SOC_EKF M_SOC_EKF_;
RT_MODEL_SOC_EKF *const M_SOC_EKF = &M_SOC_EKF_;
extern real32_T rt_roundf(real32_T u);
static real32_T look1_iflf_linlc(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex);
static real32_T look1_iflf_binlg(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex);
static real32_T look1_iflf_binlx(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex);
static real32_T look2_iflf_bingg(real32_T u0, real32_T u1, const real32_T bp0[],
  const real32_T bp1[], const real32_T table[], const uint32_T maxIndex[2],
  uint32_T stride);
static void USOC1_Init(void);
static void USOC1(void);
static real32_T look1_iflf_linlc(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex)
{
  real32_T frac;
  real32_T yL_0d0;
  uint32_T bpIdx;

  /* Column-major Lookup 1-D
     Search method: 'linear'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'linear'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    bpIdx = 0U;
    frac = 0.0F;
  } else if (u0 < bp0[maxIndex]) {
    /* Linear Search */
    for (bpIdx = maxIndex >> 1U; u0 < bp0[bpIdx]; bpIdx--) {
    }

    while (u0 >= bp0[bpIdx + 1U]) {
      bpIdx++;
    }

    frac = (u0 - bp0[bpIdx]) / (bp0[bpIdx + 1U] - bp0[bpIdx]);
  } else {
    bpIdx = maxIndex - 1U;
    frac = 1.0F;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'wrapping'
   */
  yL_0d0 = table[bpIdx];
  return (table[bpIdx + 1U] - yL_0d0) * frac + yL_0d0;
}

static real32_T look1_iflf_binlg(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex)
{
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'on'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'on'
   */
  /* Binary Search */
  bpIdx = maxIndex >> 1U;
  iLeft = 0U;
  iRght = maxIndex;
  while (iRght - iLeft > 1U) {
    if (u0 < bp0[bpIdx]) {
      iRght = bpIdx;
    } else {
      iLeft = bpIdx;
    }

    bpIdx = (iRght + iLeft) >> 1U;
  }

  real32_T yL_0d0;

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'wrapping'
   */
  yL_0d0 = table[iLeft];
  return (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]) * (table[iLeft + 1U]
    - yL_0d0) + yL_0d0;
}

static real32_T look1_iflf_binlx(real32_T u0, const real32_T bp0[], const
  real32_T table[], uint32_T maxIndex)
{
  real32_T frac;
  real32_T yL_0d0;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Linear'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Linear'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = (u0 - bp0[0U]) / (bp0[1U] - bp0[0U]);
  } else if (u0 < bp0[maxIndex]) {
    uint32_T bpIdx;
    uint32_T iRght;

    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex - 1U;
    frac = (u0 - bp0[maxIndex - 1U]) / (bp0[maxIndex] - bp0[maxIndex - 1U]);
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'wrapping'
   */
  yL_0d0 = table[iLeft];
  return (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
}

static real32_T look2_iflf_bingg(real32_T u0, real32_T u1, const real32_T bp0[],
  const real32_T bp1[], const real32_T table[], const uint32_T maxIndex[2],
  uint32_T stride)
{
  real32_T fractions[2];
  uint32_T bpIdx;
  uint32_T iLeft;
  uint32_T iLeft_0;
  uint32_T iRght;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear Lagrange'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'on'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'on'
   */
  /* Binary Search */
  bpIdx = maxIndex[0U] >> 1U;
  iLeft = 0U;
  iRght = maxIndex[0U];
  while (iRght - iLeft > 1U) {
    if (u0 < bp0[bpIdx]) {
      iRght = bpIdx;
    } else {
      iLeft = bpIdx;
    }

    bpIdx = (iRght + iLeft) >> 1U;
  }

  fractions[0U] = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'on'
   */
  /* Binary Search */
  bpIdx = maxIndex[1U] >> 1U;
  iLeft_0 = 0U;
  iRght = maxIndex[1U];
  while (iRght - iLeft_0 > 1U) {
    if (u1 < bp1[bpIdx]) {
      iRght = bpIdx;
    } else {
      iLeft_0 = bpIdx;
    }

    bpIdx = (iRght + iLeft_0) >> 1U;
  }

  real32_T frac;
  frac = (u1 - bp1[iLeft_0]) / (bp1[iLeft_0 + 1U] - bp1[iLeft_0]);

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear Lagrange'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'wrapping'
   */
  bpIdx = iLeft_0 * stride + iLeft;
  iLeft = bpIdx + stride;
  return ((1.0F - fractions[0U]) * table[bpIdx] + table[bpIdx + 1U] * fractions
          [0U]) * (1.0F - frac) + ((1.0F - fractions[0U]) * table[iLeft] +
    table[iLeft + 1U] * fractions[0U]) * frac;
}

real32_T rt_roundf(real32_T u)
{
  real32_T y;
  if (fabsf(u) < 8.388608E+6F) {
    if (u >= 0.5F) {
      y = floorf(u + 0.5F);
    } else if (u > -0.5F) {
      y = 0.0F;
    } else {
      y = ceilf(u - 0.5F);
    }
  } else {
    y = u;
  }

  return y;
}

/* System initialize for atomic system: '<S1>/USOC1' */
static void USOC1_Init(void)
{
  /* InitializeConditions for UnitDelay: '<S32>/Unit Delay' */
  DW_l_SOC_EKF.UnitDelay_DSTATE = -1.0;

  /* InitializeConditions for DiscreteIntegrator: '<S15>/Integrator1' */
  DW_l_SOC_EKF.Integrator1_PrevResetState = 2;
  DW_l_SOC_EKF.Integrator1_IC_LOADING = 1U;
}

/* Output and update for atomic system: '<S1>/USOC1' */
static void USOC1(void)
{
  real_T rtb_Switch;
  real_T rtb_Switch_h;
  int32_T tmp;
  real32_T rtb_Add_h;
  real32_T rtb_SOC_D;
  real32_T rtb_Switch1;
  real32_T rtb_Switch2;
  boolean_T rtb_AND2;
  boolean_T rtb_AND_c;

  /* Logic: '<S14>/AND2' incorporates:
   *  Constant: '<S18>/Constant'
   *  Constant: '<S19>/Constant'
   *  Constant: '<S20>/Constant'
   *  Inport: '<Root>/Charger_Status'
   *  RelationalOperator: '<S18>/Compare'
   *  RelationalOperator: '<S19>/Compare'
   *  RelationalOperator: '<S20>/Compare'
   *  UnitDelay: '<S14>/Unit Delay1'
   */
  rtb_AND2 = ((DW_l_SOC_EKF.DataTypeConversion6 < P_SOC_EKF.Current_OV_limit) &&
              Charger_Status_SOC_EKF && (DW_l_SOC_EKF.UnitDelay1_DSTATE >= 0.85F)
              && (DW_l_SOC_EKF.DataTypeConversion6 > 0.0F));

  /* Outputs for Atomic SubSystem: '<S14>/USOC & ASOC Check' */
  /* Logic: '<S21>/AND' incorporates:
   *  Constant: '<S22>/Constant'
   *  Constant: '<S23>/Constant'
   *  Constant: '<S24>/Constant'
   *  Delay: '<S14>/Delay'
   *  Inport: '<Root>/Charger_Status'
   *  RelationalOperator: '<S22>/Compare'
   *  RelationalOperator: '<S23>/Compare'
   *  RelationalOperator: '<S24>/Compare'
   */
  rtb_AND_c = ((DW_l_SOC_EKF.Delay_DSTATE_ki >= 0.97F) && Charger_Status_SOC_EKF
               && (DW_l_SOC_EKF.DataTypeConversion6 <=
                   P_SOC_EKF.Current_OV_limit_ASOC) &&
               (DW_l_SOC_EKF.DataTypeConversion6 > 0.0F));

  /* Switch: '<S25>/Switch' incorporates:
   *  Constant: '<S25>/Constant'
   *  Sum: '<S25>/Add'
   *  UnitDelay: '<S25>/Unit Delay'
   */
  if (rtb_AND_c) {
    rtb_Switch = (real32_T)(DW_l_SOC_EKF.UnitDelay_DSTATE_n + 1.0);
  } else {
    rtb_Switch = 0.0;
  }

  /* End of Switch: '<S25>/Switch' */

  /* Switch: '<S26>/Switch' incorporates:
   *  Constant: '<S26>/Constant'
   *  Sum: '<S26>/Add'
   *  UnitDelay: '<S26>/Unit Delay'
   */
  if (rtb_AND2) {
    rtb_Switch_h = (real32_T)(DW_l_SOC_EKF.UnitDelay_DSTATE_a + 1.0);
  } else {
    rtb_Switch_h = 0.0;
  }

  /* End of Switch: '<S26>/Switch' */

  /* Logic: '<S21>/OR' incorporates:
   *  Constant: '<S27>/Constant'
   *  Constant: '<S28>/Constant'
   *  Logic: '<S21>/AND1'
   *  Logic: '<S21>/AND2'
   *  RelationalOperator: '<S27>/Compare'
   *  RelationalOperator: '<S28>/Compare'
   */
  rtb_AND2 = (((rtb_Switch_h >= 120.0) && rtb_AND2) || ((rtb_Switch >= 120.0) &&
    rtb_AND_c));

  /* Update for UnitDelay: '<S25>/Unit Delay' */
  DW_l_SOC_EKF.UnitDelay_DSTATE_n = rtb_Switch;

  /* Update for UnitDelay: '<S26>/Unit Delay' */
  DW_l_SOC_EKF.UnitDelay_DSTATE_a = rtb_Switch_h;

  /* End of Outputs for SubSystem: '<S14>/USOC & ASOC Check' */

  /* Switch: '<S14>/Switch3' incorporates:
   *  Constant: '<S14>/SOC_charging_end'
   *  DataTypeConversion: '<S5>/Data Type Conversion'
   *  Switch: '<S14>/Switch4'
   *  UnitDelay: '<S14>/Unit Delay1'
   */
  if (rtb_AND2) {
    rtb_Switch_h = 0.98;
    rtb_SOC_D = 0.98F;
  } else {
    rtb_Switch_h = DW_l_SOC_EKF.UnitDelay1_DSTATE;
    rtb_SOC_D = (real32_T)DW_l_SOC_EKF.Saturation1;
  }

  /* End of Switch: '<S14>/Switch3' */

  /* Sum: '<S16>/Subtract' incorporates:
   *  DataTypeConversion: '<S5>/Data Type Conversion'
   */
  rtb_Add_h = (real32_T)rtb_Switch_h - (real32_T)DW_l_SOC_EKF.Saturation1;

  /* SampleTimeMath: '<S34>/TSamp'
   *
   * About '<S34>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   *   */
  rtb_Switch = DW_l_SOC_EKF.Saturation1 * 4.0;

  /* Product: '<S16>/Product' incorporates:
   *  Constant: '<S31>/Constant'
   *  Constant: '<S32>/Constant'
   *  Constant: '<S32>/Constant1'
   *  Inport: '<Root>/Charger_Status'
   *  Logic: '<S16>/AND'
   *  Logic: '<S16>/NOT'
   *  RelationalOperator: '<S31>/Compare'
   *  Sum: '<S32>/Add'
   *  Sum: '<S34>/Diff'
   *  Switch: '<S32>/Switch3'
   *  UnitDelay: '<S32>/Unit Delay'
   *  UnitDelay: '<S34>/UD'
   *
   * Block description for '<S34>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S34>/UD':
   *
   *  Store in Global RAM
   */
  rtb_Switch_h = (rtb_Switch_h < 0.98) || !Charger_Status_SOC_EKF ?
    DW_l_SOC_EKF.UnitDelay_DSTATE + 1.0 >= 1.0 ? rtb_Switch -
    DW_l_SOC_EKF.UD_DSTATE : 0.0 : 0.0;

  /* Switch: '<S16>/Switch1' incorporates:
   *  Abs: '<S33>/Abs'
   *  Constant: '<S35>/Constant'
   *  Constant: '<S36>/Constant'
   *  Constant: '<S37>/Constant'
   *  DataTypeConversion: '<S5>/Data Type Conversion'
   *  Gain: '<S16>/Gain1'
   *  Gain: '<S16>/Gain10'
   *  Gain: '<S16>/Gain3'
   *  Gain: '<S16>/Gain9'
   *  Logic: '<S33>/AND'
   *  Logic: '<S33>/OR1'
   *  RelationalOperator: '<S35>/Compare'
   *  RelationalOperator: '<S36>/Compare'
   *  RelationalOperator: '<S37>/Compare'
   *  Switch: '<S16>/Switch2'
   */
  if ((((real32_T)DW_l_SOC_EKF.Saturation1 > 0.95F) || ((real32_T)
        DW_l_SOC_EKF.Saturation1 < 0.05F)) && (fabsf(rtb_Add_h) > 0.001F)) {
    rtb_Switch1 = (real32_T)(8.0 * rtb_Switch_h);
    rtb_Switch2 = (real32_T)(0.25 * rtb_Switch_h);
  } else {
    rtb_Switch1 = (real32_T)(2.0 * rtb_Switch_h);
    rtb_Switch2 = (real32_T)(0.5 * rtb_Switch_h);
  }

  /* End of Switch: '<S16>/Switch1' */

  /* Switch: '<S16>/Switch' incorporates:
   *  Inport: '<Root>/Charger_Status'
   *  Signum: '<S16>/Sign'
   */
  if (Charger_Status_SOC_EKF) {
    /* Signum: '<S16>/Sign' */
    if (rtb_Add_h < 0.0F) {
      tmp = -1;
    } else {
      tmp = (rtb_Add_h > 0.0F);
    }

    /* MultiPortSwitch: '<S16>/Multiport Switch1' incorporates:
     *  Bias: '<S16>/Add Constant'
     *  Signum: '<S16>/Sign'
     */
    switch (tmp + 1) {
     case 0:
      break;

     case 1:
      rtb_Switch1 = (real32_T)rtb_Switch_h;
      break;

     default:
      rtb_Switch1 = rtb_Switch2;
      break;
    }

    /* End of MultiPortSwitch: '<S16>/Multiport Switch1' */
  } else {
    if (rtb_Add_h < 0.0F) {
      /* Signum: '<S16>/Sign' */
      tmp = -1;
    } else {
      /* Signum: '<S16>/Sign' */
      tmp = (rtb_Add_h > 0.0F);
    }

    /* MultiPortSwitch: '<S16>/Multiport Switch' incorporates:
     *  Bias: '<S16>/Add Constant'
     *  Signum: '<S16>/Sign'
     */
    switch (tmp + 1) {
     case 0:
      rtb_Switch1 = rtb_Switch2;
      break;

     case 1:
      rtb_Switch1 = (real32_T)rtb_Switch_h;
      break;
    }

    /* End of MultiPortSwitch: '<S16>/Multiport Switch' */
  }

  /* End of Switch: '<S16>/Switch' */

  /* DiscreteIntegrator: '<S15>/Integrator1' */
  if (DW_l_SOC_EKF.Integrator1_IC_LOADING != 0) {
    DW_l_SOC_EKF.Integrator1_DSTATE = rtb_SOC_D;

    /* DiscreteIntegrator: '<S15>/Integrator1' */
    rtb_SOC_D = DW_l_SOC_EKF.Integrator1_DSTATE;
  } else if (rtb_AND2 && (DW_l_SOC_EKF.Integrator1_PrevResetState <= 0)) {
    DW_l_SOC_EKF.Integrator1_DSTATE = rtb_SOC_D;

    /* DiscreteIntegrator: '<S15>/Integrator1' */
    rtb_SOC_D = DW_l_SOC_EKF.Integrator1_DSTATE;
  } else {
    /* DiscreteIntegrator: '<S15>/Integrator1' */
    rtb_SOC_D = 0.125F * rtb_Switch1 + DW_l_SOC_EKF.Integrator1_DSTATE;
  }

  /* End of DiscreteIntegrator: '<S15>/Integrator1' */

  /* Switch: '<S15>/Switch5' incorporates:
   *  Constant: '<S15>/SOCLimit_Full_Charge1'
   *  Constant: '<S15>/SOC_Limit_Full_Charge'
   *  Constant: '<S29>/Constant'
   *  Logic: '<S15>/OR'
   *  RelationalOperator: '<S29>/Compare'
   *  UnitDelay: '<S15>/Unit Delay2'
   */
  if (rtb_AND2 || (DW_l_SOC_EKF.UnitDelay2_DSTATE >= 0.9701F)) {
    rtb_Add_h = 0.98F;
  } else {
    rtb_Add_h = 0.97F;
  }

  /* End of Switch: '<S15>/Switch5' */

  /* Switch: '<S30>/Switch2' incorporates:
   *  Constant: '<S15>/Constant'
   *  RelationalOperator: '<S30>/LowerRelop1'
   *  RelationalOperator: '<S30>/UpperRelop'
   *  Switch: '<S30>/Switch'
   */
  if (rtb_SOC_D > rtb_Add_h) {
    rtb_Switch2 = rtb_Add_h;
  } else if (rtb_SOC_D < 0.0F) {
    /* Switch: '<S30>/Switch' incorporates:
     *  Constant: '<S15>/Constant'
     */
    rtb_Switch2 = 0.0F;
  } else {
    rtb_Switch2 = rtb_SOC_D;
  }

  /* End of Switch: '<S30>/Switch2' */

  /* Gain: '<S17>/U_SOC' */
  rtb_Add_h = 100.0F * rtb_Switch2;

  /* Sum: '<S38>/Add' incorporates:
   *  Gain: '<S38>/Gain'
   *  Gain: '<S38>/Gain1'
   *  Math: '<S38>/Square'
   */
  rtb_Add_h = (1.277791F * rtb_Add_h - 9.95198F) + rtb_Add_h * rtb_Add_h *
    -0.00158F;

  /* Saturate: '<S17>/SOC_saturation_U' */
  if (rtb_Add_h > 100.0F) {
    /* Outport: '<Root>/USOC_Float' */
    USOC_Float_SOC_EKF = 100.0F;
  } else if (rtb_Add_h < 0.0F) {
    /* Outport: '<Root>/USOC_Float' */
    USOC_Float_SOC_EKF = 0.0F;
  } else {
    /* Outport: '<Root>/USOC_Float' */
    USOC_Float_SOC_EKF = rtb_Add_h;
  }

  /* End of Saturate: '<S17>/SOC_saturation_U' */

  /* Outport: '<Root>/Cell_USOC_uint8' incorporates:
   *  DataTypeConversion: '<S17>/Data Type Conversion'
   *  Outport: '<Root>/USOC_Float'
   */
  Cell_USOC_uint8_SOC_EKF = (uint8_T)rt_roundf(USOC_Float_SOC_EKF);

  /* Update for UnitDelay: '<S14>/Unit Delay1' */
  DW_l_SOC_EKF.UnitDelay1_DSTATE = rtb_Switch2;

  /* Update for Delay: '<S14>/Delay' incorporates:
   *  DataTypeConversion: '<S5>/Data Type Conversion'
   */
  DW_l_SOC_EKF.Delay_DSTATE_ki = (real32_T)DW_l_SOC_EKF.Saturation1;

  /* Update for UnitDelay: '<S34>/UD'
   *
   * Block description for '<S34>/UD':
   *
   *  Store in Global RAM
   */
  DW_l_SOC_EKF.UD_DSTATE = rtb_Switch;

  /* Update for UnitDelay: '<S32>/Unit Delay' incorporates:
   *  Constant: '<S32>/Constant1'
   *  Sum: '<S32>/Add'
   */
  DW_l_SOC_EKF.UnitDelay_DSTATE++;

  /* Update for DiscreteIntegrator: '<S15>/Integrator1' */
  DW_l_SOC_EKF.Integrator1_IC_LOADING = 0U;
  DW_l_SOC_EKF.Integrator1_DSTATE = 0.125F * rtb_Switch1 + rtb_SOC_D;
  DW_l_SOC_EKF.Integrator1_PrevResetState = (int8_T)rtb_AND2;

  /* Update for UnitDelay: '<S15>/Unit Delay2' */
  DW_l_SOC_EKF.UnitDelay2_DSTATE = rtb_Switch2;
}

/* Model step function */
void SOC_EKF_step(void)
{
  real_T rtb_A_0[9];
  real_T rtb_Add1[9];
  real_T rtb_Add2[9];
  real_T rtb_Add3[3];
  real_T rtb_MatrixDivide[3];
  real_T Delay_DSTATE_k;
  real_T rtb_A_1;
  real_T rtb_A_2;
  real_T rtb_Switch5;
  int32_T Delay_DSTATE_tmp;
  int32_T i;
  int32_T i_0;
  int32_T rtb_Add1_tmp;
  real32_T rtb_A[9];
  real32_T rtb_Add_e[3];
  real32_T rtb_Transpose[3];
  real32_T rtb_Error_tmp;
  real32_T rtb_V_terminal_tmp;
  real32_T rtb_uDLookupTable1;
  real32_T rtb_uDLookupTableR1;
  real32_T rtb_uDR2Table;
  boolean_T rtb_Compare_gy;

  /* RelationalOperator: '<S6>/Compare' incorporates:
   *  Constant: '<S6>/Constant'
   *  Inport: '<Root>/State'
   */
  rtb_Compare_gy = (State_SOC_EKF == 3.0F);

  /* Delay: '<S2>/Delay' incorporates:
   *  Constant: '<S2>/Constant2'
   */
  DW_l_SOC_EKF.icLoad = ((rtb_Compare_gy && (PrevZCX_p_SOC_EKF.Delay_Reset_ZCE
    != POS_ZCSIG)) || DW_l_SOC_EKF.icLoad);
  PrevZCX_p_SOC_EKF.Delay_Reset_ZCE = rtb_Compare_gy;
  if (DW_l_SOC_EKF.icLoad) {
    for (i = 0; i < 9; i++) {
      DW_l_SOC_EKF.Delay_DSTATE[i] = ConstP_d_SOC_EKF.Constant2_Value[i];
    }
  }

  /* Lookup_n-D: '<S1>/1-D Lookup Table1' incorporates:
   *  Inport: '<Root>/Cell_voltage'
   */
  rtb_uDLookupTable1 = look1_iflf_linlc(Cell_voltage_SOC_EKF, P_SOC_EKF.OCV_ekf,
    P_SOC_EKF.SOC_ekf, 20U);

  /* Delay: '<S2>/Delay One Step' */
  if (DW_l_SOC_EKF.icLoad_g) {
    DW_l_SOC_EKF.DelayOneStep_DSTATE = rtb_uDLookupTable1;
  }

  /* Lookup_n-D: '<S9>/2-D Lookup Table R1' incorporates:
   *  Delay: '<S2>/Delay One Step'
   */
  rtb_uDLookupTableR1 = look1_iflf_binlx(DW_l_SOC_EKF.DelayOneStep_DSTATE,
    ConstP_d_SOC_EKF.pooled12, ConstP_d_SOC_EKF.uDLookupTableR1_tableData, 20U);

  /* Lookup_n-D: '<S9>/1-D R2 Table' incorporates:
   *  Delay: '<S2>/Delay One Step'
   */
  rtb_uDR2Table = look1_iflf_binlg(DW_l_SOC_EKF.DelayOneStep_DSTATE,
    ConstP_d_SOC_EKF.pooled12, ConstP_d_SOC_EKF.uDR2Table_tableData, 20U);

  /* MATLAB Function: '<S2>/MATLAB Function' incorporates:
   *  Delay: '<S2>/Delay One Step'
   *  Lookup_n-D: '<S9>/1-D C2 Table'
   *  Lookup_n-D: '<S9>/2-D Lookup Table C1'
   */
  rtb_V_terminal_tmp = expf(-0.25F / (rtb_uDLookupTableR1 * look1_iflf_binlx
    (DW_l_SOC_EKF.DelayOneStep_DSTATE, ConstP_d_SOC_EKF.pooled12,
     ConstP_d_SOC_EKF.uDLookupTableC1_tableData, 20U)));
  rtb_Error_tmp = expf(-0.25F / (rtb_uDR2Table * look1_iflf_binlg
    (DW_l_SOC_EKF.DelayOneStep_DSTATE, ConstP_d_SOC_EKF.pooled12,
     ConstP_d_SOC_EKF.uDC2Table_tableData, 20U)));
  rtb_A[0] = 1.0F;
  rtb_A[3] = 0.0F;
  rtb_A[6] = 0.0F;
  rtb_A[1] = 0.0F;
  rtb_A[4] = rtb_V_terminal_tmp;
  rtb_A[7] = 0.0F;
  rtb_A[2] = 0.0F;
  rtb_A[5] = 0.0F;
  rtb_A[8] = rtb_Error_tmp;

  /* Inport: '<Root>/Charger_Status' */
  if (Charger_Status_SOC_EKF) {
    /* Switch: '<S4>/Switch4' incorporates:
     *  Constant: '<S4>/Constant2'
     *  Sum: '<S2>/Add2'
     *  Switch: '<S4>/Switch'
     */
    memcpy(&rtb_Add2[0], &ConstP_d_SOC_EKF.pooled5[0], 9U * sizeof(real_T));
  } else {
    /* Switch: '<S4>/Switch4' incorporates:
     *  Constant: '<S4>/Constant6'
     *  Sum: '<S2>/Add2'
     */
    memcpy(&rtb_Add2[0], &ConstP_d_SOC_EKF.Constant6_Value[0], 9U * sizeof
           (real_T));
  }

  /* Product: '<S2>/MatrixMultiply' incorporates:
   *  Delay: '<S2>/Delay'
   */
  for (i_0 = 0; i_0 < 3; i_0++) {
    rtb_Switch5 = 0.0;
    rtb_A_1 = 0.0;
    rtb_A_2 = 0.0;
    for (i = 0; i < 3; i++) {
      Delay_DSTATE_k = DW_l_SOC_EKF.Delay_DSTATE[3 * i_0 + i];
      rtb_Switch5 += rtb_A[3 * i] * Delay_DSTATE_k;
      rtb_A_1 += rtb_A[3 * i + 1] * Delay_DSTATE_k;
      rtb_A_2 += rtb_A[3 * i + 2] * Delay_DSTATE_k;
    }

    rtb_A_0[3 * i_0 + 2] = rtb_A_2;
    rtb_A_0[3 * i_0 + 1] = rtb_A_1;
    rtb_A_0[3 * i_0] = rtb_Switch5;
  }

  /* Sum: '<S2>/Add1' incorporates:
   *  Math: '<S2>/Transpose2'
   *  Product: '<S2>/MatrixMultiply'
   *  Sum: '<S2>/Add2'
   */
  for (i_0 = 0; i_0 < 3; i_0++) {
    /* Product: '<S2>/MatrixMultiply' */
    rtb_Switch5 = rtb_A_0[i_0 + 3];
    rtb_A_1 = rtb_A_0[i_0];
    rtb_A_2 = rtb_A_0[i_0 + 6];
    for (i = 0; i < 3; i++) {
      rtb_Add1_tmp = 3 * i + i_0;
      rtb_Add1[rtb_Add1_tmp] = ((rtb_A[i + 3] * rtb_Switch5 + rtb_A_1 * rtb_A[i])
        + rtb_A[i + 6] * rtb_A_2) + rtb_Add2[rtb_Add1_tmp];
    }
  }

  /* End of Sum: '<S2>/Add1' */

  /* Delay: '<S7>/Delay' incorporates:
   *  Constant: '<S7>/Constant1'
   *  Constant: '<S7>/Constant2'
   *  SignalConversion generated from: '<S7>/Delay'
   */
  if (DW_l_SOC_EKF.icLoad_n) {
    DW_l_SOC_EKF.Delay_DSTATE_k[0] = rtb_uDLookupTable1;
    DW_l_SOC_EKF.Delay_DSTATE_k[1] = 0.0;
    DW_l_SOC_EKF.Delay_DSTATE_k[2] = 0.0;
  }

  /* Switch: '<S3>/Switch' incorporates:
   *  Constant: '<S10>/Constant'
   *  Constant: '<S11>/Constant'
   *  Constant: '<S12>/Constant'
   *  Constant: '<S3>/Constant2'
   *  Inport: '<Root>/Cell_Current'
   *  Inport: '<Root>/State'
   *  Logic: '<S3>/OR'
   *  RelationalOperator: '<S10>/Compare'
   *  RelationalOperator: '<S11>/Compare'
   *  RelationalOperator: '<S12>/Compare'
   */
  if ((State_SOC_EKF == 1.0F) || (State_SOC_EKF == 2.0F) || (State_SOC_EKF ==
       3.0F)) {
    DW_l_SOC_EKF.DataTypeConversion6 = Cell_Current_SOC_EKF;
  } else {
    DW_l_SOC_EKF.DataTypeConversion6 = 0.0F;
  }

  /* End of Switch: '<S3>/Switch' */

  /* Gain: '<S3>/Gain6' */
  rtb_uDLookupTable1 = -1.0F / P_SOC_EKF.Ns * DW_l_SOC_EKF.DataTypeConversion6;

  /* Product: '<S2>/Matrix Multiply1' incorporates:
   *  Constant: '<S1>/Constant1'
   *  MATLAB Function: '<S2>/MATLAB Function'
   */
  rtb_Transpose[0] = -1.402918E-5F * rtb_uDLookupTable1;
  rtb_Transpose[1] = (1.0F - rtb_V_terminal_tmp) * rtb_uDLookupTableR1 *
    rtb_uDLookupTable1;
  rtb_Transpose[2] = (1.0F - rtb_Error_tmp) * rtb_uDR2Table * rtb_uDLookupTable1;

  /* Delay: '<S7>/Delay' incorporates:
   *  Product: '<S2>/Matrix Multiply'
   */
  Delay_DSTATE_k = DW_l_SOC_EKF.Delay_DSTATE_k[1];
  rtb_Switch5 = DW_l_SOC_EKF.Delay_DSTATE_k[0];
  rtb_A_1 = DW_l_SOC_EKF.Delay_DSTATE_k[2];
  for (i_0 = 0; i_0 < 3; i_0++) {
    /* Sum: '<S2>/Add' incorporates:
     *  Delay: '<S7>/Delay'
     *  Product: '<S2>/Matrix Multiply'
     */
    rtb_Add_e[i_0] = (real32_T)((rtb_A[i_0 + 3] * Delay_DSTATE_k + rtb_A[i_0] *
      rtb_Switch5) + rtb_A[i_0 + 6] * rtb_A_1) + rtb_Transpose[i_0];
  }

  /* Saturate: '<S2>/Saturation' */
  if (rtb_Add_e[0] > 1.0F) {
    rtb_uDLookupTableR1 = 1.0F;
  } else if (rtb_Add_e[0] < 0.0F) {
    rtb_uDLookupTableR1 = 0.0F;
  } else {
    rtb_uDLookupTableR1 = rtb_Add_e[0];
  }

  /* End of Saturate: '<S2>/Saturation' */

  /* Lookup_n-D: '<S2>/dVo//SOC' incorporates:
   *  Sum: '<S2>/V_terminal'
   */
  rtb_uDR2Table = look1_iflf_binlx(rtb_uDLookupTableR1,
    ConstP_d_SOC_EKF.pooled12, ConstP_d_SOC_EKF.dVoSOC_tableData, 20U);

  /* SignalConversion generated from: '<S2>/Transpose' incorporates:
   *  Constant: '<S2>/Constant'
   *  Constant: '<S2>/Constant1'
   *  Lookup_n-D: '<S2>/dVo//SOC'
   *  Sum: '<S2>/V_terminal'
   */
  rtb_Transpose[0] = look1_iflf_binlx(rtb_uDLookupTableR1,
    ConstP_d_SOC_EKF.pooled12, ConstP_d_SOC_EKF.dVoSOC_tableData, 20U);
  rtb_Transpose[1] = -1.0F;
  rtb_Transpose[2] = -1.0F;

  /* Product: '<S2>/MatrixMultiply1' incorporates:
   *  Lookup_n-D: '<S2>/dVo//SOC'
   *  Math: '<S2>/Transpose'
   *  Math: '<S2>/Transpose1'
   *  Sum: '<S2>/Add1'
   */
  rtb_Switch5 = 0.0;
  for (i_0 = 0; i_0 < 3; i_0++) {
    rtb_Switch5 += ((rtb_Add1[3 * i_0] * rtb_uDR2Table - rtb_Add1[3 * i_0 + 1])
                    - rtb_Add1[3 * i_0 + 2]) * rtb_Transpose[i_0];
  }

  /* End of Product: '<S2>/MatrixMultiply1' */

  /* Switch: '<S4>/Switch5' incorporates:
   *  Constant: '<S4>/Constant7'
   *  Inport: '<Root>/Charger_Status'
   */
  if (Charger_Status_SOC_EKF) {
    /* Switch: '<S4>/Switch1' incorporates:
     *  Constant: '<S13>/Constant'
     *  Constant: '<S4>/Constant1'
     *  Constant: '<S4>/Constant3'
     *  Inport: '<Root>/Cell_voltage'
     *  Logic: '<S4>/AND'
     *  RelationalOperator: '<S13>/Compare'
     */
    if (Charger_Status_SOC_EKF && (Cell_voltage_SOC_EKF > 4.0F)) {
      Delay_DSTATE_k = 0.05;
    } else {
      Delay_DSTATE_k = 5.0;
    }

    /* End of Switch: '<S4>/Switch1' */
  } else {
    Delay_DSTATE_k = 5.0;
  }

  /* Sum: '<S2>/Add4' incorporates:
   *  Switch: '<S4>/Switch5'
   */
  rtb_Switch5 += Delay_DSTATE_k;

  /* Sum: '<S2>/V_terminal' incorporates:
   *  Delay: '<S2>/Delay One Step'
   *  Inport: '<Root>/T_Cell'
   *  Lookup_n-D: '<S2>/2-D Lookup Table'
   *  Lookup_n-D: '<S9>/1-D R0 Table'
   *  MATLAB Function: '<S2>/MATLAB Function'
   *  Product: '<S2>/Matrix Multiply2'
   */
  rtb_uDLookupTableR1 = ((look2_iflf_bingg(rtb_uDLookupTableR1, T_Cell_SOC_EKF,
    P_SOC_EKF.SOC, P_SOC_EKF.T_cell, P_SOC_EKF.OCV,
    ConstP_d_SOC_EKF.uDLookupTable_maxIndex, 21U) + rtb_Add_e[1]) +
    rtb_uDLookupTable1 * -look1_iflf_binlg(DW_l_SOC_EKF.DelayOneStep_DSTATE,
    P_SOC_EKF.SOC_R0_MAT, ConstP_d_SOC_EKF.uDR0Table_tableData, 10U)) +
    rtb_Add_e[2];

  /* Sum: '<S2>/Error' incorporates:
   *  Inport: '<Root>/Cell_voltage'
   */
  rtb_uDR2Table = Cell_voltage_SOC_EKF - rtb_uDLookupTableR1;

  /* Product: '<S2>/Matrix Divide' incorporates:
   *  Math: '<S2>/Transpose'
   *  Math: '<S2>/Transpose1'
   *  Product: '<S2>/Matrix Multiply7'
   *  Sum: '<S2>/Add1'
   */
  rtb_uDLookupTable1 = rtb_Transpose[0];
  for (i = 0; i < 3; i++) {
    Delay_DSTATE_k = ((rtb_Add1[i] * rtb_uDLookupTable1 - rtb_Add1[i + 3]) -
                      rtb_Add1[i + 6]) / rtb_Switch5;

    /* Product: '<S2>/Matrix Divide' incorporates:
     *  Sum: '<S2>/Add1'
     */
    rtb_MatrixDivide[i] = Delay_DSTATE_k;

    /* Sum: '<S2>/Add3' incorporates:
     *  Product: '<S2>/Matrix Divide'
     *  Product: '<S2>/Matrix Multiply6'
     */
    rtb_Add3[i] = Delay_DSTATE_k * rtb_uDR2Table + rtb_Add_e[i];
  }

  /* End of Product: '<S2>/Matrix Divide' */

  /* Saturate: '<S2>/Saturation1' */
  if (rtb_Add3[0] > 1.0) {
    DW_l_SOC_EKF.Saturation1 = 1.0;
  } else if (rtb_Add3[0] < 0.0) {
    DW_l_SOC_EKF.Saturation1 = 0.0;
  } else {
    DW_l_SOC_EKF.Saturation1 = rtb_Add3[0];
  }

  /* End of Saturate: '<S2>/Saturation1' */

  /* Gain: '<S1>/Gain4' */
  rtb_uDLookupTable1 = (real32_T)(100.0 * DW_l_SOC_EKF.Saturation1);

  /* Outport: '<Root>/Cell_ASOC_uint8' incorporates:
   *  DataTypeConversion: '<S1>/Data Type Conversion3'
   */
  Cell_ASOC_uint8_SOC_EKF = (uint8_T)rtb_uDLookupTable1;

  /* Outport: '<Root>/ASOC_Float' */
  ASOC_Float_SOC_EKF = rtb_uDLookupTable1;

  /* Outputs for Atomic SubSystem: '<S1>/USOC1' */
  USOC1();

  /* End of Outputs for SubSystem: '<S1>/USOC1' */

  /* DataTypeConversion: '<S2>/Data Type Conversion6' */
  DW_l_SOC_EKF.DataTypeConversion6 = (real32_T)rtb_Add3[1];

  /* Outport: '<Root>/V1' */
  V1_SOC_EKF = DW_l_SOC_EKF.DataTypeConversion6;

  /* Outport: '<Root>/V2' incorporates:
   *  DataTypeConversion: '<S2>/Data Type Conversion7'
   */
  V2_SOC_EKF = (real32_T)rtb_Add3[2];

  /* Outport: '<Root>/Voltage_Error' */
  Voltage_Error_SOC_EKF = rtb_uDR2Table;

  /* Outport: '<Root>/Predicted_Terminal_Voltage' */
  Predicted_Terminal_Voltage_SOC_ = rtb_uDLookupTableR1;

  /* Outport: '<Root>/x1' */
  x1_SOC_EKF = rtb_V_terminal_tmp;

  /* Outport: '<Root>/x2' */
  x2_SOC_EKF = rtb_Error_tmp;

  /* Update for Delay: '<S2>/Delay' */
  DW_l_SOC_EKF.icLoad = false;

  /* Product: '<S2>/Matrix Multiply4' incorporates:
   *  Product: '<S2>/Matrix Divide'
   */
  Delay_DSTATE_k = rtb_MatrixDivide[0];
  rtb_Switch5 = rtb_MatrixDivide[1];
  rtb_A_1 = rtb_MatrixDivide[2];
  for (i_0 = 0; i_0 < 3; i_0++) {
    /* Product: '<S2>/Matrix Multiply4' incorporates:
     *  Math: '<S2>/Transpose'
     */
    rtb_uDLookupTable1 = rtb_Transpose[i_0];

    /* Sum: '<S2>/Add2' incorporates:
     *  Constant: '<S2>/I'
     *  Math: '<S2>/Transpose'
     *  Product: '<S2>/Matrix Divide'
     *  Product: '<S2>/Matrix Multiply4'
     */
    rtb_Add2[3 * i_0] = ConstP_d_SOC_EKF.I_Value[3 * i_0] - Delay_DSTATE_k *
      rtb_uDLookupTable1;

    /* Product: '<S2>/Matrix Multiply5' incorporates:
     *  Delay: '<S2>/Delay'
     */
    DW_l_SOC_EKF.Delay_DSTATE[3 * i_0] = 0.0;

    /* Sum: '<S2>/Add2' incorporates:
     *  Constant: '<S2>/I'
     *  Math: '<S2>/Transpose'
     *  Product: '<S2>/Matrix Divide'
     *  Product: '<S2>/Matrix Multiply4'
     *  Product: '<S2>/Matrix Multiply5'
     */
    i = 3 * i_0 + 1;
    rtb_Add2[i] = ConstP_d_SOC_EKF.I_Value[i] - rtb_Switch5 * rtb_uDLookupTable1;

    /* Product: '<S2>/Matrix Multiply5' incorporates:
     *  Delay: '<S2>/Delay'
     */
    DW_l_SOC_EKF.Delay_DSTATE[i] = 0.0;

    /* Sum: '<S2>/Add2' incorporates:
     *  Constant: '<S2>/I'
     *  Math: '<S2>/Transpose'
     *  Product: '<S2>/Matrix Divide'
     *  Product: '<S2>/Matrix Multiply4'
     *  Product: '<S2>/Matrix Multiply5'
     */
    i = 3 * i_0 + 2;
    rtb_Add2[i] = ConstP_d_SOC_EKF.I_Value[i] - rtb_A_1 * rtb_uDLookupTable1;

    /* Product: '<S2>/Matrix Multiply5' incorporates:
     *  Delay: '<S2>/Delay'
     */
    DW_l_SOC_EKF.Delay_DSTATE[i] = 0.0;
  }

  /* Update for Delay: '<S2>/Delay One Step' incorporates:
   *  DataTypeConversion: '<S2>/Data Type Conversion3'
   */
  DW_l_SOC_EKF.icLoad_g = false;
  DW_l_SOC_EKF.DelayOneStep_DSTATE = (real32_T)DW_l_SOC_EKF.Saturation1;

  /* Update for Delay: '<S7>/Delay' */
  DW_l_SOC_EKF.icLoad_n = false;
  for (i = 0; i < 3; i++) {
    /* Product: '<S2>/Matrix Multiply5' incorporates:
     *  Delay: '<S2>/Delay'
     *  Sum: '<S2>/Add1'
     */
    rtb_Switch5 = DW_l_SOC_EKF.Delay_DSTATE[3 * i];
    rtb_Add1_tmp = 3 * i + 1;
    rtb_A_1 = DW_l_SOC_EKF.Delay_DSTATE[rtb_Add1_tmp];
    Delay_DSTATE_tmp = 3 * i + 2;
    rtb_A_2 = DW_l_SOC_EKF.Delay_DSTATE[Delay_DSTATE_tmp];
    for (i_0 = 0; i_0 < 3; i_0++) {
      Delay_DSTATE_k = rtb_Add1[3 * i + i_0];
      rtb_Switch5 += rtb_Add2[3 * i_0] * Delay_DSTATE_k;
      rtb_A_1 += rtb_Add2[3 * i_0 + 1] * Delay_DSTATE_k;
      rtb_A_2 += rtb_Add2[3 * i_0 + 2] * Delay_DSTATE_k;
    }

    DW_l_SOC_EKF.Delay_DSTATE[Delay_DSTATE_tmp] = rtb_A_2;
    DW_l_SOC_EKF.Delay_DSTATE[rtb_Add1_tmp] = rtb_A_1;
    DW_l_SOC_EKF.Delay_DSTATE[3 * i] = rtb_Switch5;

    /* Update for Delay: '<S7>/Delay' */
    DW_l_SOC_EKF.Delay_DSTATE_k[i] = rtb_Add3[i];
  }
}

/* Model initialize function */
void SOC_EKF_initialize(void)
{
  PrevZCX_p_SOC_EKF.Delay_Reset_ZCE = POS_ZCSIG;

  /* InitializeConditions for Delay: '<S2>/Delay' */
  DW_l_SOC_EKF.icLoad = true;

  /* InitializeConditions for Delay: '<S2>/Delay One Step' */
  DW_l_SOC_EKF.icLoad_g = true;

  /* InitializeConditions for Delay: '<S7>/Delay' */
  DW_l_SOC_EKF.icLoad_n = true;

  /* SystemInitialize for Atomic SubSystem: '<S1>/USOC1' */
  USOC1_Init();

  /* End of SystemInitialize for SubSystem: '<S1>/USOC1' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
