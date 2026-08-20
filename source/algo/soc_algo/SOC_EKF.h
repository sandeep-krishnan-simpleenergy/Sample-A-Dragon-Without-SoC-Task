/*
 * File: SOC_EKF.h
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

#ifndef SOC_EKF_h_
#define SOC_EKF_h_
#ifndef SOC_EKF_COMMON_INCLUDES_
#define SOC_EKF_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* SOC_EKF_COMMON_INCLUDES_ */

#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_SOC_EKF RT_MODEL_SOC_EKF;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  real_T Delay_DSTATE[9];              /* '<S2>/Delay' */
  real_T Delay_DSTATE_k[3];            /* '<S7>/Delay' */
  real_T Saturation1;                  /* '<S2>/Saturation1' */
  real_T UD_DSTATE;                    /* '<S34>/UD' */
  real_T UnitDelay_DSTATE;             /* '<S32>/Unit Delay' */
  real_T UnitDelay_DSTATE_n;           /* '<S25>/Unit Delay' */
  real_T UnitDelay_DSTATE_a;           /* '<S26>/Unit Delay' */
  real_T MatrixDivide_DWORK4;          /* '<S2>/Matrix Divide' */
  real32_T DataTypeConversion6;        /* '<S2>/Data Type Conversion6' */
  real32_T DelayOneStep_DSTATE;        /* '<S2>/Delay One Step' */
  real32_T UnitDelay1_DSTATE;          /* '<S14>/Unit Delay1' */
  real32_T Delay_DSTATE_ki;            /* '<S14>/Delay' */
  real32_T Integrator1_DSTATE;         /* '<S15>/Integrator1' */
  real32_T UnitDelay2_DSTATE;          /* '<S15>/Unit Delay2' */
  int8_T Integrator1_PrevResetState;   /* '<S15>/Integrator1' */
  uint8_T Integrator1_IC_LOADING;      /* '<S15>/Integrator1' */
  boolean_T icLoad;                    /* '<S2>/Delay' */
  boolean_T icLoad_g;                  /* '<S2>/Delay One Step' */
  boolean_T icLoad_n;                  /* '<S7>/Delay' */
} DW_SOC_EKF;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState Delay_Reset_ZCE;          /* '<S2>/Delay' */
} PrevZCX_SOC_EKF;

/* Constant parameters (default storage) */
typedef struct {
  /* Pooled Parameter (Expression: [1e-6 0 0;0 1e-9 0;0 0 1e-9])
   * Referenced by:
   *   '<S4>/Constant'
   *   '<S4>/Constant2'
   */
  real_T pooled5[9];

  /* Expression: [1e-9 0 0;0 1e-9 0;0 0 1e-9]
   * Referenced by: '<S4>/Constant6'
   */
  real_T Constant6_Value[9];

  /* Expression: [1,0,0;0,1,0;0,0,1]
   * Referenced by: '<S2>/I'
   */
  real_T I_Value[9];

  /* Computed Parameter: Constant2_Value
   * Referenced by: '<S2>/Constant2'
   */
  real32_T Constant2_Value[9];

  /* Computed Parameter: uDR0Table_tableData
   * Referenced by: '<S9>/1-D R0 Table'
   */
  real32_T uDR0Table_tableData[11];

  /* Computed Parameter: uDLookupTableR1_tableData
   * Referenced by: '<S9>/2-D Lookup Table R1'
   */
  real32_T uDLookupTableR1_tableData[21];

  /* Pooled Parameter (Expression: [0 0.05 0.1 0.15 0.2 0.25 0.3 0.35 0.4 0.45 0.5 0.55 0.6 0.65 0.7 0.75 0.8 0.85 0.9 0.95 1])
   * Referenced by:
   *   '<S2>/dVo//SOC'
   *   '<S9>/1-D C2 Table'
   *   '<S9>/1-D R2 Table'
   *   '<S9>/2-D Lookup Table C1'
   *   '<S9>/2-D Lookup Table R1'
   */
  real32_T pooled12[21];

  /* Computed Parameter: uDLookupTableC1_tableData
   * Referenced by: '<S9>/2-D Lookup Table C1'
   */
  real32_T uDLookupTableC1_tableData[21];

  /* Computed Parameter: uDR2Table_tableData
   * Referenced by: '<S9>/1-D R2 Table'
   */
  real32_T uDR2Table_tableData[21];

  /* Computed Parameter: uDC2Table_tableData
   * Referenced by: '<S9>/1-D C2 Table'
   */
  real32_T uDC2Table_tableData[21];

  /* Computed Parameter: dVoSOC_tableData
   * Referenced by: '<S2>/dVo//SOC'
   */
  real32_T dVoSOC_tableData[21];

  /* Computed Parameter: uDLookupTable_maxIndex
   * Referenced by: '<S2>/2-D Lookup Table'
   */
  uint32_T uDLookupTable_maxIndex[2];
} ConstP_SOC_EKF;

/* Parameters (default storage) */
struct P_e_SOC_EKF_ {
  real32_T Current_OV_limit;           /* Variable: Current_OV_limit
                                        * Referenced by: '<S18>/Constant'
                                        */
  real32_T Current_OV_limit_ASOC;      /* Variable: Current_OV_limit_ASOC
                                        * Referenced by: '<S23>/Constant'
                                        */
  real32_T Ns;                         /* Variable: Ns
                                        * Referenced by: '<S3>/Gain6'
                                        */
  real32_T OCV[126];                   /* Variable: OCV
                                        * Referenced by: '<S2>/2-D Lookup Table'
                                        */
  real32_T OCV_ekf[21];                /* Variable: OCV_ekf
                                        * Referenced by: '<S1>/1-D Lookup Table1'
                                        */
  real32_T SOC[21];                    /* Variable: SOC
                                        * Referenced by: '<S2>/2-D Lookup Table'
                                        */
  real32_T SOC_R0_MAT[11];             /* Variable: SOC_R0_MAT
                                        * Referenced by: '<S9>/1-D R0 Table'
                                        */
  real32_T SOC_ekf[21];                /* Variable: SOC_ekf
                                        * Referenced by: '<S1>/1-D Lookup Table1'
                                        */
  real32_T T_cell[6];                  /* Variable: T_cell
                                        * Referenced by: '<S2>/2-D Lookup Table'
                                        */
};

/* Parameters (default storage) */
typedef struct P_e_SOC_EKF_ P_e_SOC_EKF;

/* Real-time Model Data Structure */
struct tag_RTM_SOC_EKF {
  const char_T * volatile errorStatus;
};

/* Block parameters (default storage) */
extern P_e_SOC_EKF P_SOC_EKF;

/* Block signals and states (default storage) */
extern DW_SOC_EKF DW_l_SOC_EKF;

/* Zero-crossing (trigger) state */
extern PrevZCX_SOC_EKF PrevZCX_p_SOC_EKF;

/* Constant parameters (default storage) */
extern const ConstP_SOC_EKF ConstP_d_SOC_EKF;

/* Model entry point functions */
extern void SOC_EKF_initialize(void);
extern void SOC_EKF_step(void);

/* Exported data declaration */

/* Data with Exported storage */
extern real32_T ASOC_Float_SOC_EKF;    /* '<Root>/ASOC_Float' */
extern uint8_T Cell_ASOC_uint8_SOC_EKF;/* '<Root>/Cell_ASOC_uint8' */
extern uint8_T Cell_USOC_uint8_SOC_EKF;/* '<Root>/Cell_USOC_uint8' */
extern real32_T Predicted_Terminal_Voltage_SOC_;/* '<Root>/Predicted_Terminal_Voltage' */
extern real32_T USOC_Float_SOC_EKF;    /* '<Root>/USOC_Float' */
extern real32_T V1_SOC_EKF;            /* '<Root>/V1' */
extern real32_T V2_SOC_EKF;            /* '<Root>/V2' */
extern real32_T Voltage_Error_SOC_EKF; /* '<Root>/Voltage_Error' */
extern real32_T x1_SOC_EKF;            /* '<Root>/x1' */
extern real32_T x2_SOC_EKF;            /* '<Root>/x2' */

/* Data with Imported storage */
extern real32_T Cell_Current_SOC_EKF;  /* '<Root>/Cell_Current' */
extern real32_T Cell_voltage_SOC_EKF;  /* '<Root>/Cell_voltage' */
extern boolean_T Charger_Status_SOC_EKF;/* '<Root>/Charger_Status' */
extern real32_T State_SOC_EKF;         /* '<Root>/State' */
extern real32_T T_Cell_SOC_EKF;        /* '<Root>/T_Cell' */

/* Real-time Model object */
extern RT_MODEL_SOC_EKF *const M_SOC_EKF;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S14>/Scope' : Unused code path elimination
 * Block '<S30>/Data Type Duplicate' : Unused code path elimination
 * Block '<S30>/Data Type Propagation' : Unused code path elimination
 * Block '<S15>/Scope' : Unused code path elimination
 * Block '<S15>/Scope1' : Unused code path elimination
 * Block '<S34>/Data Type Duplicate' : Unused code path elimination
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
 * Block '<Root>/Scope2' : Unused code path elimination
 * Block '<Root>/Scope3' : Unused code path elimination
 * Block '<Root>/Scope4' : Unused code path elimination
 * Block '<Root>/Scope5' : Unused code path elimination
 * Block '<S2>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S2>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S2>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S2>/Data Type Conversion4' : Eliminate redundant data type conversion
 * Block '<S2>/Data Type Conversion5' : Eliminate redundant data type conversion
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'SOC_EKF'
 * '<S1>'   : 'SOC_EKF/SOCEKF'
 * '<S2>'   : 'SOC_EKF/SOCEKF/Kalman_Filter'
 * '<S3>'   : 'SOC_EKF/SOCEKF/Subsystem'
 * '<S4>'   : 'SOC_EKF/SOCEKF/Subsystem1'
 * '<S5>'   : 'SOC_EKF/SOCEKF/USOC1'
 * '<S6>'   : 'SOC_EKF/SOCEKF/Kalman_Filter/Compare To Constant'
 * '<S7>'   : 'SOC_EKF/SOCEKF/Kalman_Filter/Delay - X'
 * '<S8>'   : 'SOC_EKF/SOCEKF/Kalman_Filter/MATLAB Function'
 * '<S9>'   : 'SOC_EKF/SOCEKF/Kalman_Filter/Subsystem'
 * '<S10>'  : 'SOC_EKF/SOCEKF/Subsystem/Compare To Constant'
 * '<S11>'  : 'SOC_EKF/SOCEKF/Subsystem/Compare To Constant1'
 * '<S12>'  : 'SOC_EKF/SOCEKF/Subsystem/Compare To Constant2'
 * '<S13>'  : 'SOC_EKF/SOCEKF/Subsystem1/Compare To Constant1'
 * '<S14>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC'
 * '<S15>'  : 'SOC_EKF/SOCEKF/USOC1/Columb_Counter_SOC_99%_Hold_Requirement '
 * '<S16>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm '
 * '<S17>'  : 'SOC_EKF/SOCEKF/USOC1/Subsystem'
 * '<S18>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/Check_Charging'
 * '<S19>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/Check_disCharging'
 * '<S20>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/Compare To Constant1'
 * '<S21>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check'
 * '<S22>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Compare To Constant'
 * '<S23>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Compare To Constant1'
 * '<S24>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Compare To Constant2'
 * '<S25>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Counter for ASOC'
 * '<S26>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Counter for USOC'
 * '<S27>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Counter for ASOC/Compare To Constant'
 * '<S28>'  : 'SOC_EKF/SOCEKF/USOC1/Charge Completion to make 100% USOC/USOC & ASOC Check/Counter for USOC/Compare To Constant'
 * '<S29>'  : 'SOC_EKF/SOCEKF/USOC1/Columb_Counter_SOC_99%_Hold_Requirement /Compare To Constant'
 * '<S30>'  : 'SOC_EKF/SOCEKF/USOC1/Columb_Counter_SOC_99%_Hold_Requirement /Saturation Dynamic'
 * '<S31>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Compare To Constant'
 * '<S32>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Neglect sample 1'
 * '<S33>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Subsystem1'
 * '<S34>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Neglect sample 1/Discrete Derivative1'
 * '<S35>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Subsystem1/Compare To Constant2'
 * '<S36>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Subsystem1/Compare To Constant3'
 * '<S37>'  : 'SOC_EKF/SOCEKF/USOC1/Slope Matching Algorithm /Subsystem1/Compare To Constant4'
 * '<S38>'  : 'SOC_EKF/SOCEKF/USOC1/Subsystem/Voltage_Offset'
 */
#endif                                 /* SOC_EKF_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
