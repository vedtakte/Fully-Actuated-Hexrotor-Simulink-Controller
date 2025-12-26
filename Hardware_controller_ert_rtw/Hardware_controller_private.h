//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Hardware_controller_private.h
//
// Code generated for Simulink model 'Hardware_controller'.
//
// Model version                  : 11.19
// Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
// C/C++ source code generated on : Wed Jun 25 11:41:22 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef Hardware_controller_private_h_
#define Hardware_controller_private_h_
#include "rtwtypes.h"
#include "multiword_types.h"
#include "Hardware_controller_types.h"

// Private macros used by the generated code to access rtModel
#ifndef rtmSetTFinal
#define rtmSetTFinal(rtm, val)         ((rtm)->Timing.tFinal = (val))
#endif

extern real_T rt_atan2d_snf(real_T u0, real_T u1);
extern real_T rt_remd_snf(real_T u0, real_T u1);
extern real32_T rt_sqrt_Ud_Yf_Id_snf(real_T u);

#endif                                 // Hardware_controller_private_h_

//
// File trailer for generated code.
//
// [EOF]
//
