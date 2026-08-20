/*
 * File: SOC_EKF_data.c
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
#include "masterConfig.h"

/* Block parameters (default storage) */
P_e_SOC_EKF P_SOC_EKF = {
  /* Variable: Current_OV_limit
   * Referenced by: '<S18>/Constant'
   */
  MASTER_CONFIGURATION_SOC_OVER_CURRENT_LIMIT_USOC,

  /* Variable: Current_OV_limit_ASOC
   * Referenced by: '<S23>/Constant'
   */
  MASTER_CONFIGURATION_SOC_OVER_CURRENT_LIMIT_ASOC,

  /* Variable: Ns
   * Referenced by: '<S3>/Gain6'
   */
  MASTER_CONFIGURATION_SOC_NS_CELLS,

  /* Variable: OCV
   * Referenced by: '<S2>/2-D Lookup Table'
   */
  { 3.1002F, 3.2113F, 3.3062F, 3.3956F, 3.4664F, 3.5117F, 3.5535F, 3.6117F,
    3.6615F, 3.7038F, 3.7451F, 3.785F, 3.8245F, 3.8651F, 3.9131F, 3.9661F,
    4.0182F, 4.0583F, 4.0769F, 4.0993F, 4.1824F, 3.01F, 3.161F, 3.259F, 3.3574F,
    3.4374F, 3.4977F, 3.5322F, 3.5866F, 3.6457F, 3.6933F, 3.7354F, 3.7764F,
    3.8166F, 3.8602F, 3.9144F, 3.9611F, 4.0134F, 4.0565F, 4.0775F, 4.1F, 4.124F,
    2.8287F, 3.0793F, 3.2027F, 3.3032F, 3.3986F, 3.4716F, 3.5161F, 3.5623F,
    3.6183F, 3.6769F, 3.724F, 3.7672F, 3.8085F, 3.8527F, 3.9122F, 3.9544F,
    4.0071F, 4.0543F, 4.0783F, 4.1012F, 4.1868F, 2.8182F, 3.0771F, 3.2004F,
    3.2945F, 3.3869F, 3.4632F, 3.5143F, 3.5571F, 3.6128F, 3.6676F, 3.7248F,
    3.7684F, 3.8099F, 3.8509F, 3.9122F, 3.9538F, 4.0065F, 4.0542F, 4.0786F,
    4.0997F, 4.1727F, 2.814F, 3.0775F, 3.1997F, 3.2921F, 3.3818F, 3.4592F,
    3.5133F, 3.5555F, 3.6115F, 3.6652F, 3.7266F, 3.7707F, 3.8124F, 3.8525F,
    3.9139F, 3.9552F, 4.0081F, 4.056F, 4.0803F, 4.1018F, 4.177F, 2.7907F,
    3.0716F, 3.195F, 3.2858F, 3.3706F, 3.4491F, 3.5101F, 3.55F, 3.607F, 3.6608F,
    3.7269F, 3.7718F, 3.8137F, 3.8532F, 3.9136F, 3.9553F, 4.0083F, 4.0567F,
    4.081F, 4.1021F, 4.1748F },

  /* Variable: OCV_ekf
   * Referenced by: '<S1>/1-D Lookup Table1'
   */
  { 2.8182F, 3.0771F, 3.2004F, 3.2945F, 3.3869F, 3.4632F, 3.5143F, 3.5571F,
    3.6128F, 3.6676F, 3.7248F, 3.7684F, 3.8099F, 3.8509F, 3.9122F, 3.9538F,
    4.0065F, 4.0542F, 4.0786F, 4.0997F, 4.17F },

  /* Variable: SOC
   * Referenced by: '<S2>/2-D Lookup Table'
   */
  { 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F, 0.35F, 0.4F, 0.45F, 0.5F, 0.55F,
    0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F, 0.95F, 1.0F },

  /* Variable: SOC_R0_MAT
   * Referenced by: '<S9>/1-D R0 Table'
   */
  { 0.0F, 0.1F, 0.2F, 0.3F, 0.4F, 0.5F, 0.6F, 0.7F, 0.8F, 0.9F, 1.0F },

  /* Variable: SOC_ekf
   * Referenced by: '<S1>/1-D Lookup Table1'
   */
  { 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F, 0.35F, 0.4F, 0.45F, 0.5F, 0.55F,
    0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F, 0.95F, 1.0F },

  /* Variable: T_cell
   * Referenced by: '<S2>/2-D Lookup Table'
   */
  { 0.0F, 10.0F, 25.0F, 35.0F, 45.0F, 55.0F }
};

/* Constant parameters (default storage) */
const ConstP_SOC_EKF ConstP_d_SOC_EKF = {
  /* Pooled Parameter (Expression: [1e-6 0 0;0 1e-9 0;0 0 1e-9])
   * Referenced by:
   *   '<S4>/Constant'
   *   '<S4>/Constant2'
   */
  { 1.0E-6, 0.0, 0.0, 0.0, 1.0E-9, 0.0, 0.0, 0.0, 1.0E-9 },

  /* Expression: [1e-9 0 0;0 1e-9 0;0 0 1e-9]
   * Referenced by: '<S4>/Constant6'
   */
  { 1.0E-9, 0.0, 0.0, 0.0, 1.0E-9, 0.0, 0.0, 0.0, 1.0E-9 },

  /* Expression: [1,0,0;0,1,0;0,0,1]
   * Referenced by: '<S2>/I'
   */
  { 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0 },

  /* Computed Parameter: Constant2_Value
   * Referenced by: '<S2>/Constant2'
   */
  { 1.0E-6F, 0.0F, 0.0F, 0.0F, 1.0E-6F, 0.0F, 0.0F, 0.0F, 1.0E-6F },

  /* Computed Parameter: uDR0Table_tableData
   * Referenced by: '<S9>/1-D R0 Table'
   */
  { 0.0705F, 0.0441F, 0.0336F, 0.0265F, 0.0264F, 0.0264F, 0.0257F, 0.0287F,
    0.0293F, 0.0263F, 0.0295F },

  /* Computed Parameter: uDLookupTableR1_tableData
   * Referenced by: '<S9>/2-D Lookup Table R1'
   */
  { 0.01549F, 0.022694F, 0.012289F, 0.0073149F, 0.0077876F, 0.0089721F,
    0.0087519F, 0.0094365F, 0.0089837F, 0.011593F, 0.010674F, 0.011461F,
    0.010246F, 0.011305F, 0.010958F, 0.012847F, 0.010983F, 0.01265F, 0.010965F,
    0.012068F, 0.012294F },

  /* Pooled Parameter (Expression: [0 0.05 0.1 0.15 0.2 0.25 0.3 0.35 0.4 0.45 0.5 0.55 0.6 0.65 0.7 0.75 0.8 0.85 0.9 0.95 1])
   * Referenced by:
   *   '<S2>/dVo//SOC'
   *   '<S9>/1-D C2 Table'
   *   '<S9>/1-D R2 Table'
   *   '<S9>/2-D Lookup Table C1'
   *   '<S9>/2-D Lookup Table R1'
   */
  { 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F, 0.35F, 0.4F, 0.45F, 0.5F, 0.55F,
    0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F, 0.95F, 1.0F },

  /* Computed Parameter: uDLookupTableC1_tableData
   * Referenced by: '<S9>/2-D Lookup Table C1'
   */
  { 3800.2F, 103.78F, 96.373F, 98.741F, 97.505F, 99.311F, 97.735F, 99.471F,
    97.848F, 99.679F, 97.585F, 99.526F, 97.546F, 99.717F, 98.313F, 99.564F,
    97.833F, 99.867F, 96.909F, 99.72F, 97.35F },

  /* Computed Parameter: uDR2Table_tableData
   * Referenced by: '<S9>/1-D R2 Table'
   */
  { 0.024634F, 0.025839F, 0.011511F, 0.0072957F, 0.006921F, 0.0082455F,
    0.0089212F, 0.0093314F, 0.010499F, 0.012109F, 0.013155F, 0.011993F,
    0.011916F, 0.01156F, 0.016197F, 0.013547F, 0.014417F, 0.012742F, 0.013514F,
    0.011929F, 0.013429F },

  /* Computed Parameter: uDC2Table_tableData
   * Referenced by: '<S9>/1-D C2 Table'
   */
  { 29.055F, 1033.1F, 989.06F, 1066.0F, 967.97F, 996.54F, 982.23F, 1086.4F,
    1041.7F, 1090.0F, 1085.9F, 1031.9F, 1058.4F, 1032.9F, 1190.4F, 1040.1F,
    1118.5F, 1024.5F, 1092.8F, 999.76F, 1032.1F },

  /* Computed Parameter: dVoSOC_tableData
   * Referenced by: '<S2>/dVo//SOC'
   */
  { 5.178F, 3.822F, 2.174F, 1.865F, 1.687F, 1.274F, 0.939F, 0.985F, 1.105F,
    1.12F, 1.008F, 0.851F, 0.825F, 1.023F, 1.029F, 0.943F, 1.004F, 0.721F,
    0.455F, 0.941F, 1.46F },

  /* Computed Parameter: uDLookupTable_maxIndex
   * Referenced by: '<S2>/2-D Lookup Table'
   */
  { 20U, 5U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
