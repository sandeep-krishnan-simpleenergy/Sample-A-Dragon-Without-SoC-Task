/*
 * File: zero_crossing_types.h
 *
 * Copyright © 2025 Simpleenergy Private Limited. All rights reserved.
 *
 * This source code is the intellectual property of Simpleenergy Private Limited.
 * Unauthorized use, reproduction, modification, or distribution is prohibited
 * without prior written permission.
 *
 * Algo Name    : State Of Charge
 * Algo Version : SOC.BMSX.0200.0004// <-- EDIT THIS VERSION AS NEEDED
 *
 * Authors:
 *   Mohd Almasood  (mohd.almasood@simpleenergy.in)
 *   Mukul Anand    (mukul.anand@simpleenergy.in )
 *   Shiv Pratap Singh Rajawat  (shiv.pratap@simpleenergy.in)
 *
 * Abstract:
 * State of Charge (SOC) is estimated using Coulomb counting by integrating
 * the battery current over time to track the charge entering and leaving the battery.
 *
 * Code generated for Simulink model 'SOC_algo_verA1'.
 *
 * Model version                  : 6.29
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Thu Mar 26 13:19:22 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: STMicroelectronics->ST10/Super10
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef ZERO_CROSSING_TYPES_H
#define ZERO_CROSSING_TYPES_H
#include "rtwtypes.h"

/* Trigger directions: falling, either, and rising */
typedef enum {
  FALLING_ZERO_CROSSING = -1,
  ANY_ZERO_CROSSING = 0,
  RISING_ZERO_CROSSING = 1
} ZCDirection;

/* Previous state of a trigger signal */
typedef uint8_T ZCSigState;

/* Initial value of a trigger zero crossing signal */
#define UNINITIALIZED_ZCSIG            0x03U
#define NEG_ZCSIG                      0x02U
#define POS_ZCSIG                      0x01U
#define ZERO_ZCSIG                     0x00U

/* Current state of a trigger signal */
typedef enum { FALLING_ZCEVENT = -1, NO_ZCEVENT = 0, RISING_ZCEVENT = 1 }
  ZCEventType;

#endif                                 /* ZERO_CROSSING_TYPES_H */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
