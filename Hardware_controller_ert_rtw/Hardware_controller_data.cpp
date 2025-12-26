//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Hardware_controller_data.cpp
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
#include "Hardware_controller.h"

// Block parameters (default storage)
P_Hardware_controller_T Hardware_controller_P = {
  // Mask Parameter: DirectionCosineMatrixtoRotation
  //  Referenced by:
  //    '<S55>/Constant'
  //    '<S57>/Constant'

  4.4408920985006262E-16,

  // Mask Parameter: DirectionCosineMatrixtoRotati_f
  //  Referenced by:
  //    '<S34>/Constant'
  //    '<S44>/Constant'
  //    '<S46>/Constant'

  1U,

  // Computed Parameter: Out1_Y0
  //  Referenced by: '<S75>/Out1'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample
    (0ULL),                            // ref_timestamp
    0.0,                               // ref_lat
    0.0,                               // ref_lon
    0.0F,                              // x
    0.0F,                              // y
    0.0F,                              // z

    {
      0.0F, 0.0F }
    ,                                  // delta_xy
    0.0F,                              // delta_z
    0.0F,                              // vx
    0.0F,                              // vy
    0.0F,                              // vz
    0.0F,                              // z_deriv

    {
      0.0F, 0.0F }
    ,                                  // delta_vxy
    0.0F,                              // delta_vz
    0.0F,                              // ax
    0.0F,                              // ay
    0.0F,                              // az
    0.0F,                              // heading
    0.0F,                              // delta_heading
    0.0F,                              // ref_alt
    0.0F,                              // dist_bottom
    0.0F,                              // eph
    0.0F,                              // epv
    0.0F,                              // evh
    0.0F,                              // evv
    0.0F,                              // vxy_max
    0.0F,                              // vz_max
    0.0F,                              // hagl_min
    0.0F,                              // hagl_max
    false,                             // xy_valid
    false,                             // z_valid
    false,                             // v_xy_valid
    false,                             // v_z_valid
    0U,                                // xy_reset_counter
    0U,                                // z_reset_counter
    0U,                                // vxy_reset_counter
    0U,                                // vz_reset_counter
    0U,                                // heading_reset_counter
    false,                             // heading_good_for_control
    false,                             // xy_global
    false,                             // z_global
    false,                             // dist_bottom_valid
    0U,                                // dist_bottom_sensor_bitfield
    false,                             // dead_reckoning
    0U                                 // _padding0
  },

  // Computed Parameter: Constant_Value
  //  Referenced by: '<S74>/Constant'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample
    (0ULL),                            // ref_timestamp
    0.0,                               // ref_lat
    0.0,                               // ref_lon
    0.0F,                              // x
    0.0F,                              // y
    0.0F,                              // z

    {
      0.0F, 0.0F }
    ,                                  // delta_xy
    0.0F,                              // delta_z
    0.0F,                              // vx
    0.0F,                              // vy
    0.0F,                              // vz
    0.0F,                              // z_deriv

    {
      0.0F, 0.0F }
    ,                                  // delta_vxy
    0.0F,                              // delta_vz
    0.0F,                              // ax
    0.0F,                              // ay
    0.0F,                              // az
    0.0F,                              // heading
    0.0F,                              // delta_heading
    0.0F,                              // ref_alt
    0.0F,                              // dist_bottom
    0.0F,                              // eph
    0.0F,                              // epv
    0.0F,                              // evh
    0.0F,                              // evv
    0.0F,                              // vxy_max
    0.0F,                              // vz_max
    0.0F,                              // hagl_min
    0.0F,                              // hagl_max
    false,                             // xy_valid
    false,                             // z_valid
    false,                             // v_xy_valid
    false,                             // v_z_valid
    0U,                                // xy_reset_counter
    0U,                                // z_reset_counter
    0U,                                // vxy_reset_counter
    0U,                                // vz_reset_counter
    0U,                                // heading_reset_counter
    false,                             // heading_good_for_control
    false,                             // xy_global
    false,                             // z_global
    false,                             // dist_bottom_valid
    0U,                                // dist_bottom_sensor_bitfield
    false,                             // dead_reckoning
    0U                                 // _padding0
  },

  // Computed Parameter: Out1_Y0_j
  //  Referenced by: '<S28>/Out1'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample

    {
      0.0F, 0.0F, 0.0F, 0.0F }
    ,                                  // q

    {
      0.0F, 0.0F, 0.0F, 0.0F }
    ,                                  // delta_q_reset
    0U,                                // quat_reset_counter

    {
      0U, 0U, 0U, 0U, 0U, 0U, 0U }
    // _padding0
  },

  // Computed Parameter: Constant_Value_d
  //  Referenced by: '<S26>/Constant'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample

    {
      0.0F, 0.0F, 0.0F, 0.0F }
    ,                                  // q

    {
      0.0F, 0.0F, 0.0F, 0.0F }
    ,                                  // delta_q_reset
    0U,                                // quat_reset_counter

    {
      0U, 0U, 0U, 0U, 0U, 0U, 0U }
    // _padding0
  },

  // Computed Parameter: Out1_Y0_c
  //  Referenced by: '<S73>/Out1'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample
    0U,                                // device_id
    0.0F,                              // x
    0.0F,                              // y
    0.0F,                              // z
    0.0F,                              // temperature
    0U,                                // error_count

    {
      0U, 0U, 0U }
    ,                                  // clip_counter
    0U,                                // samples

    {
      0U, 0U, 0U, 0U }
    // _padding0
  },

  // Computed Parameter: Constant_Value_i
  //  Referenced by: '<S72>/Constant'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample
    0U,                                // device_id
    0.0F,                              // x
    0.0F,                              // y
    0.0F,                              // z
    0.0F,                              // temperature
    0U,                                // error_count

    {
      0U, 0U, 0U }
    ,                                  // clip_counter
    0U,                                // samples

    {
      0U, 0U, 0U, 0U }
    // _padding0
  },

  // Computed Parameter: Out1_Y0_b
  //  Referenced by: '<S25>/Out1'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample

    {
      0.0F, 0.0F, 0.0F }
    ,                                  // xyz

    {
      0U, 0U, 0U, 0U }
    // _padding0
  },

  // Computed Parameter: Constant_Value_c
  //  Referenced by: '<S24>/Constant'

  {
    (0ULL),                            // timestamp
    (0ULL),                            // timestamp_sample

    {
      0.0F, 0.0F, 0.0F }
    ,                                  // xyz

    {
      0U, 0U, 0U, 0U }
    // _padding0
  },

  // Expression: 1
  //  Referenced by: '<S40>/Constant'

  1.0,

  // Expression: 1
  //  Referenced by: '<S41>/Constant'

  1.0,

  // Expression: 1
  //  Referenced by: '<S36>/Constant'

  1.0,

  // Expression: 1
  //  Referenced by: '<S37>/Constant'

  1.0,

  // Expression: 0
  //  Referenced by: '<S46>/Constant1'

  0.0,

  // Expression: 0
  //  Referenced by: '<S44>/Constant1'

  0.0,

  // Expression: -eye(3)
  //  Referenced by: '<S47>/Bias1'

  { -1.0, -0.0, -0.0, -0.0, -1.0, -0.0, -0.0, -0.0, -1.0 },

  // Expression: -1
  //  Referenced by: '<S48>/Bias'

  -1.0,

  // Expression: 2
  //  Referenced by: '<S61>/Gain'

  2.0,

  // Expression: 2
  //  Referenced by: '<S64>/Gain'

  2.0,

  // Expression: 2
  //  Referenced by: '<S59>/Gain'

  2.0,

  // Expression: 2
  //  Referenced by: '<S65>/Gain'

  2.0,

  // Expression: 2
  //  Referenced by: '<S60>/Gain'

  2.0,

  // Expression: 2
  //  Referenced by: '<S63>/Gain'

  2.0,

  // Expression: [1 1 -1]
  //  Referenced by: '<S33>/Gain1'

  { 1.0, 1.0, -1.0 },

  // Expression: [1 1]
  //  Referenced by: '<S33>/Gain2'

  { 1.0, 1.0 },

  // Expression: [-1 1]
  //  Referenced by: '<S33>/Gain3'

  { -1.0, 1.0 },

  // Expression: [0; 0; -1];
  //  Referenced by: '<S5>/Constant2'

  { 0.0, 0.0, -1.0 },

  // Expression: [0; 0; 4];
  //  Referenced by: '<S22>/Kp'

  { 0.0, 0.0, 4.0 },

  // Expression: 0
  //  Referenced by: '<S22>/Unit Delay'

  0.0,

  // Expression: [0; 0; 0];
  //  Referenced by: '<S22>/Kd'

  { 0.0, 0.0, 0.0 },

  // Expression: 25
  //  Referenced by: '<S23>/Kp'

  25.0,

  // Expression: 0
  //  Referenced by: '<S23>/Unit Delay'

  0.0,

  // Expression: 0.07
  //  Referenced by: '<S23>/Kd'

  0.07,

  // Expression: [1; 1; 6];
  //  Referenced by: '<S20>/Saturation'

  { 1.0, 1.0, 6.0 },

  // Expression: -[1; 1; 6];
  //  Referenced by: '<S20>/Saturation'

  { -1.0, -1.0, -6.0 },

  // Expression: 0
  //  Referenced by: '<S14>/Unit Delay'

  0.0,

  // Expression: 0
  //  Referenced by: '<S2>/Constant'

  0.0,

  // Expression: 0
  //  Referenced by: '<S2>/Constant1'

  0.0,

  // Expression: 0
  //  Referenced by: '<S13>/0 for zero tilt 1 for fixed tilt'

  0.0,

  // Expression: 0
  //  Referenced by: '<Root>/psi_des'

  0.0,

  // Expression: -0.1
  //  Referenced by: '<S13>/lamda_sp'

  -0.1,

  // Expression: 1
  //  Referenced by: '<S13>/kappa_sp'

  1.0,

  // Expression: 0
  //  Referenced by: '<S13>/Switch between zero tilt and  fixed tilt'

  0.0,

  // Expression: 0.7
  //  Referenced by: '<S18>/Kp'

  0.7,

  // Expression: 0.88
  //  Referenced by: '<S18>/Kd'

  0.88,

  // Expression: 8
  //  Referenced by: '<S14>/Saturation'

  8.0,

  // Expression: -8
  //  Referenced by: '<S14>/Saturation'

  -8.0,

  // Expression: 3e8
  //  Referenced by: '<Root>/Saturation'

  3.0E+8,

  // Expression: 0
  //  Referenced by: '<Root>/Saturation'

  0.0,

  // Computed Parameter: TmpRTBAtDataTypeConversion6Inpo
  //  Referenced by:

  0.0F,

  // Computed Parameter: Assertion_Enabled
  //  Referenced by: '<S54>/Assertion'

  true,

  // Computed Parameter: Assertion_Enabled_p
  //  Referenced by: '<S52>/Assertion'

  true,

  // Computed Parameter: Assertion_Enabled_i
  //  Referenced by: '<S51>/Assertion'

  true,

  // Computed Parameter: Assertion_Enabled_o
  //  Referenced by: '<S49>/Assertion'

  true,

  // Computed Parameter: ARMValue_Value
  //  Referenced by: '<Root>/ARM Value'

  false
};

//
// File trailer for generated code.
//
// [EOF]
//
