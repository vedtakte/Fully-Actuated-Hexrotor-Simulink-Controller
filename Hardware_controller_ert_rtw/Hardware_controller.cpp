//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Hardware_controller.cpp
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
#include "rtwtypes.h"
#include "Hardware_controller_types.h"
#include <math.h>
#include "Hardware_controller_private.h"
#include "rt_assert.h"

extern "C"
{

#include "rt_nonfinite.h"

}

#include <string.h>
#include "rt_defines.h"
#include <float.h>

// Block signals (default storage)
B_Hardware_controller_T Hardware_controller_B;

// Block states (default storage)
DW_Hardware_controller_T Hardware_controller_DW;

// Real-time model
RT_MODEL_Hardware_controller_T Hardware_controller_M_ =
  RT_MODEL_Hardware_controller_T();
RT_MODEL_Hardware_controller_T *const Hardware_controller_M =
  &Hardware_controller_M_;

// Forward declaration for local functions
static void Hardware_controller_cosd(real_T *x);
static void Hardware_controller_sind(real_T *x);
static real_T Hardware_controller_norm(const real_T x[3]);
static void Hardware_PX4Actuators_setupImpl(px4_internal_block_PX4Actuato_T *obj);
static void rate_monotonic_scheduler(void);

//
// Set which subrates need to run this base step (base rate always runs).
// This function must be called prior to calling the model step function
// in order to remember which rates need to run this base step.  The
// buffering of events allows for overlapping preemption.
//
void Hardware_controller_SetEventsForThisBaseStep(boolean_T *eventFlags)
{
  // Task runs when its counter is zero, computed via rtmStepTask macro
  eventFlags[1] = ((boolean_T)rtmStepTask(Hardware_controller_M, 1));
}

//
//         This function updates active task flag for each subrate
//         and rate transition flags for tasks that exchange data.
//         The function assumes rate-monotonic multitasking scheduler.
//         The function must be called at model base rate so that
//         the generated code self-manages all its subrates and rate
//         transition flags.
//
static void rate_monotonic_scheduler(void)
{
  // To ensure a deterministic data transfer between two rates,
  //  data is transferred at the priority of a fast task and the frequency
  //  of the slow task.  The following flags indicate when the data transfer
  //  happens.  That is, a rate interaction flag is set true when both rates
  //  will run, and false otherwise.


  // tid 0 shares data with slower tid rate: 1
  Hardware_controller_M->Timing.RateInteraction.TID0_1 =
    (Hardware_controller_M->Timing.TaskCounters.TID[1] == 0);

  // Compute which subrates run during the next base time step.  Subrates
  //  are an integer multiple of the base rate counter.  Therefore, the subtask
  //  counter is reset when it reaches its limit (zero means run).

  (Hardware_controller_M->Timing.TaskCounters.TID[1])++;
  if ((Hardware_controller_M->Timing.TaskCounters.TID[1]) > 4) {// Sample time: [0.01s, 0.0s] 
    Hardware_controller_M->Timing.TaskCounters.TID[1] = 0;
  }
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(static_cast<real_T>(tmp), static_cast<real_T>(tmp_0));
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

real_T rt_remd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1) || rtIsInf(u0)) {
    y = (rtNaN);
  } else if (rtIsInf(u1)) {
    y = u0;
  } else {
    real_T q;
    if (u1 < 0.0) {
      q = ceil(u1);
    } else {
      q = floor(u1);
    }

    if ((u1 != 0.0) && (u1 != q)) {
      q = fabs(u0 / u1);
      if (!(fabs(q - floor(q + 0.5)) > DBL_EPSILON * q)) {
        y = 0.0 * u0;
      } else {
        y = fmod(u0, u1);
      }
    } else {
      y = fmod(u0, u1);
    }
  }

  return y;
}

// Function for MATLAB Function: '<S13>/CalculateFixedTiltAttitude'
static void Hardware_controller_cosd(real_T *x)
{
  real_T absx;
  real_T b_x;
  int8_T n;
  if (rtIsInf(*x) || rtIsNaN(*x)) {
    *x = (rtNaN);
  } else {
    b_x = rt_remd_snf(*x, 360.0);
    absx = fabs(b_x);
    if (absx > 180.0) {
      if (b_x > 0.0) {
        b_x -= 360.0;
      } else {
        b_x += 360.0;
      }

      absx = fabs(b_x);
    }

    if (absx <= 45.0) {
      b_x *= 0.017453292519943295;
      n = 0;
    } else if (absx <= 135.0) {
      if (b_x > 0.0) {
        b_x = (b_x - 90.0) * 0.017453292519943295;
        n = 1;
      } else {
        b_x = (b_x + 90.0) * 0.017453292519943295;
        n = -1;
      }
    } else if (b_x > 0.0) {
      b_x = (b_x - 180.0) * 0.017453292519943295;
      n = 2;
    } else {
      b_x = (b_x + 180.0) * 0.017453292519943295;
      n = -2;
    }

    switch (n) {
     case 0:
      *x = cos(b_x);
      break;

     case 1:
      *x = -sin(b_x);
      break;

     case -1:
      *x = sin(b_x);
      break;

     default:
      *x = -cos(b_x);
      break;
    }
  }
}

// Function for MATLAB Function: '<S13>/CalculateFixedTiltAttitude'
static void Hardware_controller_sind(real_T *x)
{
  real_T absx;
  real_T b_x;
  int8_T n;
  if (rtIsInf(*x) || rtIsNaN(*x)) {
    *x = (rtNaN);
  } else {
    b_x = rt_remd_snf(*x, 360.0);
    absx = fabs(b_x);
    if (absx > 180.0) {
      if (b_x > 0.0) {
        b_x -= 360.0;
      } else {
        b_x += 360.0;
      }

      absx = fabs(b_x);
    }

    if (absx <= 45.0) {
      b_x *= 0.017453292519943295;
      n = 0;
    } else if (absx <= 135.0) {
      if (b_x > 0.0) {
        b_x = (b_x - 90.0) * 0.017453292519943295;
        n = 1;
      } else {
        b_x = (b_x + 90.0) * 0.017453292519943295;
        n = -1;
      }
    } else if (b_x > 0.0) {
      b_x = (b_x - 180.0) * 0.017453292519943295;
      n = 2;
    } else {
      b_x = (b_x + 180.0) * 0.017453292519943295;
      n = -2;
    }

    switch (n) {
     case 0:
      *x = sin(b_x);
      break;

     case 1:
      *x = cos(b_x);
      break;

     case -1:
      *x = -cos(b_x);
      break;

     default:
      *x = -sin(b_x);
      break;
    }
  }
}

// Function for MATLAB Function: '<S13>/CalculateFixedTiltAttitude'
static real_T Hardware_controller_norm(const real_T x[3])
{
  real_T absxk;
  real_T scale;
  real_T t;
  real_T y;
  scale = 3.3121686421112381E-170;
  absxk = fabs(x[0]);
  if (absxk > 3.3121686421112381E-170) {
    y = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    y = t * t;
  }

  absxk = fabs(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  return scale * sqrt(y);
}

real32_T rt_sqrt_Ud_Yf_Id_snf(real_T u)
{
  real32_T y;
  if (u == 0.0) {
    y = 0.0F;
  } else {
    y = static_cast<real32_T>(sqrt(u));
  }

  return y;
}

static void Hardware_PX4Actuators_setupImpl(px4_internal_block_PX4Actuato_T *obj)
{
  int32_T n;
  int32_T n_0;
  obj->ValidMotorIdx[0] = true;
  obj->ValidMotorIdx[1] = true;
  obj->ValidMotorIdx[2] = true;
  obj->ValidMotorIdx[3] = true;
  obj->ValidMotorIdx[4] = true;
  obj->ValidMotorIdx[5] = true;
  n = 0;
  for (int32_T b_k = 0; b_k < 12; b_k++) {
    // Start for MATLABSystem: '<Root>/PX4 Actuator Write'
    if (obj->ValidMotorIdx[b_k]) {
      n++;
    }
  }

  n_0 = 0;
  for (int32_T b_k = 0; b_k < 8; b_k++) {
    // Start for MATLABSystem: '<Root>/PX4 Actuator Write'
    if (obj->ValidServoIdx[b_k]) {
      n_0++;
    }
  }

  // Start for MATLABSystem: '<Root>/PX4 Actuator Write'
  obj->QSize = static_cast<uint8_T>(n + n_0);
  MW_actuators_init(obj->QSize);
}

// Model step function for TID0
void Hardware_controller_step0(void)   // Sample time: [0.002s, 0.0s]
{
  real_T rtb_VectorConcatenate_tmp;
  real_T rtb_VectorConcatenate_tmp_0;
  real_T rtb_VectorConcatenate_tmp_1;
  real_T rtb_VectorConcatenate_tmp_2;
  real_T rtb_VectorConcatenate_tmp_3;
  int32_T i;
  int32_T i_0;
  int32_T rtb_VectorConcatenate_tmp_4;
  boolean_T tmp;
  boolean_T tmp_0;

  {                                    // Sample time: [0.002s, 0.0s]
    rate_monotonic_scheduler();
  }

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem_SubsysRanBC_c);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem1_SubsysRanB_i);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem2_SubsysRanB_n);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.AxisRotZeroR3_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem1_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfActionSubsystem2_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.AxisRotDefault_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.Warning_SubsysRanBC_l);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.Error_SubsysRanBC_l);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.None_SubsysRanBC_l);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfNotProper_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.Warning_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.Error_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.None_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.ElseIfNotOrthogonal_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.ElseNoAction_SubsysRanBC);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.IfWarningError_SubsysRanBC);

  // RateTransition generated from: '<S10>/Data Type Conversion6' incorporates:
  //   RateTransition: '<S10>/Rate Transition'

  tmp_0 = Hardware_controller_M->Timing.RateInteraction.TID0_1;
  if (tmp_0) {
    // RateTransition generated from: '<S10>/Data Type Conversion6'
    Hardware_controller_B.q[0] =
      Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[0];
    Hardware_controller_B.q[1] =
      Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[1];
    Hardware_controller_B.q[2] =
      Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[2];
    Hardware_controller_B.q[3] =
      Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[3];
  }

  // End of RateTransition generated from: '<S10>/Data Type Conversion6'

  // Sqrt: '<S69>/sqrt' incorporates:
  //   DataTypeConversion: '<S10>/Data Type Conversion6'
  //   Product: '<S70>/Product'
  //   Product: '<S70>/Product1'
  //   Product: '<S70>/Product2'
  //   Product: '<S70>/Product3'
  //   RateTransition generated from: '<S10>/Data Type Conversion6'
  //   Sum: '<S70>/Sum'

  Hardware_controller_B.Product3_m = sqrt(((static_cast<real_T>
    (Hardware_controller_B.q[0]) * Hardware_controller_B.q[0] +
    static_cast<real_T>(Hardware_controller_B.q[1]) * Hardware_controller_B.q[1])
    + static_cast<real_T>(Hardware_controller_B.q[2]) * Hardware_controller_B.q
    [2]) + static_cast<real_T>(Hardware_controller_B.q[3]) *
    Hardware_controller_B.q[3]);

  // Product: '<S68>/Product' incorporates:
  //   DataTypeConversion: '<S10>/Data Type Conversion6'
  //   RateTransition generated from: '<S10>/Data Type Conversion6'

  Hardware_controller_B.Product_m = Hardware_controller_B.q[0] /
    Hardware_controller_B.Product3_m;

  // Product: '<S68>/Product1' incorporates:
  //   DataTypeConversion: '<S10>/Data Type Conversion6'
  //   RateTransition generated from: '<S10>/Data Type Conversion6'

  Hardware_controller_B.Product1_c = Hardware_controller_B.q[1] /
    Hardware_controller_B.Product3_m;

  // Product: '<S68>/Product2' incorporates:
  //   DataTypeConversion: '<S10>/Data Type Conversion6'
  //   RateTransition generated from: '<S10>/Data Type Conversion6'

  Hardware_controller_B.Product2_d3 = Hardware_controller_B.q[2] /
    Hardware_controller_B.Product3_m;

  // Product: '<S68>/Product3' incorporates:
  //   DataTypeConversion: '<S10>/Data Type Conversion6'
  //   RateTransition generated from: '<S10>/Data Type Conversion6'

  Hardware_controller_B.Product3_m = Hardware_controller_B.q[3] /
    Hardware_controller_B.Product3_m;

  // Product: '<S58>/Product3' incorporates:
  //   Product: '<S62>/Product3'

  Hardware_controller_B.rtb_VectorConcatenate_tmp_f =
    Hardware_controller_B.Product_m * Hardware_controller_B.Product_m;

  // Product: '<S58>/Product2' incorporates:
  //   Product: '<S62>/Product2'

  rtb_VectorConcatenate_tmp = Hardware_controller_B.Product1_c *
    Hardware_controller_B.Product1_c;

  // Product: '<S58>/Product1' incorporates:
  //   Product: '<S62>/Product1'
  //   Product: '<S66>/Product1'

  rtb_VectorConcatenate_tmp_0 = Hardware_controller_B.Product2_d3 *
    Hardware_controller_B.Product2_d3;

  // Product: '<S58>/Product' incorporates:
  //   Product: '<S62>/Product'
  //   Product: '<S66>/Product'

  rtb_VectorConcatenate_tmp_1 = Hardware_controller_B.Product3_m *
    Hardware_controller_B.Product3_m;

  // Sum: '<S58>/Sum' incorporates:
  //   Product: '<S58>/Product'
  //   Product: '<S58>/Product1'
  //   Product: '<S58>/Product2'
  //   Product: '<S58>/Product3'

  Hardware_controller_B.VectorConcatenate[0] =
    ((Hardware_controller_B.rtb_VectorConcatenate_tmp_f +
      rtb_VectorConcatenate_tmp) - rtb_VectorConcatenate_tmp_0) -
    rtb_VectorConcatenate_tmp_1;

  // Product: '<S61>/Product3' incorporates:
  //   Product: '<S59>/Product3'

  Hardware_controller_B.rtb_VectorConcatenate_tmp =
    Hardware_controller_B.Product3_m * Hardware_controller_B.Product_m;

  // Product: '<S61>/Product2' incorporates:
  //   Product: '<S59>/Product2'

  Hardware_controller_B.rtb_VectorConcatenate_tmp_c =
    Hardware_controller_B.Product1_c * Hardware_controller_B.Product2_d3;

  // Gain: '<S61>/Gain' incorporates:
  //   Product: '<S61>/Product2'
  //   Product: '<S61>/Product3'
  //   Sum: '<S61>/Sum'

  Hardware_controller_B.VectorConcatenate[1] =
    (Hardware_controller_B.rtb_VectorConcatenate_tmp_c -
     Hardware_controller_B.rtb_VectorConcatenate_tmp) *
    Hardware_controller_P.Gain_Gain;

  // Product: '<S64>/Product2' incorporates:
  //   Product: '<S60>/Product2'

  rtb_VectorConcatenate_tmp_2 = Hardware_controller_B.Product1_c *
    Hardware_controller_B.Product3_m;

  // Product: '<S64>/Product1' incorporates:
  //   Product: '<S60>/Product1'

  rtb_VectorConcatenate_tmp_3 = Hardware_controller_B.Product_m *
    Hardware_controller_B.Product2_d3;

  // Gain: '<S64>/Gain' incorporates:
  //   Product: '<S64>/Product1'
  //   Product: '<S64>/Product2'
  //   Sum: '<S64>/Sum'

  Hardware_controller_B.VectorConcatenate[2] = (rtb_VectorConcatenate_tmp_3 +
    rtb_VectorConcatenate_tmp_2) * Hardware_controller_P.Gain_Gain_l;

  // Gain: '<S59>/Gain' incorporates:
  //   Sum: '<S59>/Sum'

  Hardware_controller_B.VectorConcatenate[3] =
    (Hardware_controller_B.rtb_VectorConcatenate_tmp +
     Hardware_controller_B.rtb_VectorConcatenate_tmp_c) *
    Hardware_controller_P.Gain_Gain_n;

  // Sum: '<S62>/Sum' incorporates:
  //   Sum: '<S66>/Sum'

  Hardware_controller_B.rtb_VectorConcatenate_tmp_f -= rtb_VectorConcatenate_tmp;
  Hardware_controller_B.VectorConcatenate[4] =
    (Hardware_controller_B.rtb_VectorConcatenate_tmp_f +
     rtb_VectorConcatenate_tmp_0) - rtb_VectorConcatenate_tmp_1;

  // Product: '<S65>/Product1' incorporates:
  //   Product: '<S63>/Product1'

  rtb_VectorConcatenate_tmp = Hardware_controller_B.Product_m *
    Hardware_controller_B.Product1_c;

  // Product: '<S65>/Product2' incorporates:
  //   Product: '<S63>/Product2'

  Hardware_controller_B.rtb_VectorConcatenate_tmp =
    Hardware_controller_B.Product2_d3 * Hardware_controller_B.Product3_m;

  // Gain: '<S65>/Gain' incorporates:
  //   Product: '<S65>/Product1'
  //   Product: '<S65>/Product2'
  //   Sum: '<S65>/Sum'

  Hardware_controller_B.VectorConcatenate[5] =
    (Hardware_controller_B.rtb_VectorConcatenate_tmp - rtb_VectorConcatenate_tmp)
    * Hardware_controller_P.Gain_Gain_c;

  // Gain: '<S60>/Gain' incorporates:
  //   Sum: '<S60>/Sum'

  Hardware_controller_B.VectorConcatenate[6] = (rtb_VectorConcatenate_tmp_2 -
    rtb_VectorConcatenate_tmp_3) * Hardware_controller_P.Gain_Gain_h;

  // Gain: '<S63>/Gain' incorporates:
  //   Sum: '<S63>/Sum'

  Hardware_controller_B.VectorConcatenate[7] = (rtb_VectorConcatenate_tmp +
    Hardware_controller_B.rtb_VectorConcatenate_tmp) *
    Hardware_controller_P.Gain_Gain_o;

  // Sum: '<S66>/Sum'
  Hardware_controller_B.VectorConcatenate[8] =
    (Hardware_controller_B.rtb_VectorConcatenate_tmp_f -
     rtb_VectorConcatenate_tmp_0) + rtb_VectorConcatenate_tmp_1;

  // Gain: '<S33>/Gain1' incorporates:
  //   Concatenate: '<S67>/Vector Concatenate'
  //   Selector: '<S33>/Selector1'

  Hardware_controller_B.Product_m = Hardware_controller_P.Gain1_Gain[2] *
    Hardware_controller_B.VectorConcatenate[6];

  // If: '<S34>/If1' incorporates:
  //   Constant: '<S34>/Constant'

  if (Hardware_controller_P.DirectionCosineMatrixtoRotati_f > 1) {
    // Outputs for IfAction SubSystem: '<S34>/If Warning//Error' incorporates:
    //   ActionPort: '<S43>/if'

    // Bias: '<S47>/Bias1' incorporates:
    //   Concatenate: '<S67>/Vector Concatenate'
    //   Math: '<S47>/Math Function'
    //   Product: '<S47>/Product'

    for (i = 0; i < 3; i++) {
      for (i_0 = 0; i_0 < 3; i_0++) {
        rtb_VectorConcatenate_tmp_4 = 3 * i_0 + i;
        Hardware_controller_B.rtb_VectorConcatenate_m[rtb_VectorConcatenate_tmp_4]
          = ((Hardware_controller_B.VectorConcatenate[3 * i + 1] *
              Hardware_controller_B.VectorConcatenate[3 * i_0 + 1] +
              Hardware_controller_B.VectorConcatenate[3 * i] *
              Hardware_controller_B.VectorConcatenate[3 * i_0]) +
             Hardware_controller_B.VectorConcatenate[3 * i + 2] *
             Hardware_controller_B.VectorConcatenate[3 * i_0 + 2]) +
          Hardware_controller_P.Bias1_Bias[rtb_VectorConcatenate_tmp_4];
      }
    }

    // End of Bias: '<S47>/Bias1'

    // RelationalOperator: '<S55>/Compare' incorporates:
    //   Abs: '<S47>/Abs2'
    //   Constant: '<S55>/Constant'

    for (i = 0; i < 9; i++) {
      Hardware_controller_B.Compare[i] = (fabs
        (Hardware_controller_B.rtb_VectorConcatenate_m[i]) >
        Hardware_controller_P.DirectionCosineMatrixtoRotation);
    }

    // End of RelationalOperator: '<S55>/Compare'

    // Logic: '<S47>/Logical Operator1' incorporates:
    //   RelationalOperator: '<S55>/Compare'

    tmp = Hardware_controller_B.Compare[0];
    for (i = 0; i < 8; i++) {
      tmp = (tmp || Hardware_controller_B.Compare[i + 1]);
    }

    // If: '<S43>/If' incorporates:
    //   Abs: '<S48>/Abs1'
    //   Bias: '<S48>/Bias'
    //   Constant: '<S57>/Constant'
    //   Logic: '<S47>/Logical Operator1'
    //   Product: '<S56>/Product'
    //   Product: '<S56>/Product1'
    //   Product: '<S56>/Product2'
    //   Product: '<S56>/Product3'
    //   Product: '<S56>/Product4'
    //   Product: '<S56>/Product5'
    //   RelationalOperator: '<S57>/Compare'
    //   Sum: '<S56>/Sum'

    if (fabs((((((Hardware_controller_B.VectorConcatenate[0] *
                  Hardware_controller_B.VectorConcatenate[4] *
                  Hardware_controller_B.VectorConcatenate[8] -
                  Hardware_controller_B.VectorConcatenate[0] *
                  Hardware_controller_B.VectorConcatenate[5] *
                  Hardware_controller_B.VectorConcatenate[7]) -
                 Hardware_controller_B.VectorConcatenate[1] *
                 Hardware_controller_B.VectorConcatenate[3] *
                 Hardware_controller_B.VectorConcatenate[8]) +
                Hardware_controller_B.VectorConcatenate[2] *
                Hardware_controller_B.VectorConcatenate[3] *
                Hardware_controller_B.VectorConcatenate[7]) +
               Hardware_controller_B.VectorConcatenate[1] *
               Hardware_controller_B.VectorConcatenate[5] *
               Hardware_controller_B.VectorConcatenate[6]) -
              Hardware_controller_B.VectorConcatenate[2] *
              Hardware_controller_B.VectorConcatenate[4] *
              Hardware_controller_B.VectorConcatenate[6]) +
             Hardware_controller_P.Bias_Bias) >
        Hardware_controller_P.DirectionCosineMatrixtoRotation) {
      // Outputs for IfAction SubSystem: '<S43>/If Not Proper' incorporates:
      //   ActionPort: '<S46>/Action Port'

      // If: '<S46>/If' incorporates:
      //   Constant: '<S46>/Constant'

      if (Hardware_controller_P.DirectionCosineMatrixtoRotati_f == 2) {
        // Outputs for IfAction SubSystem: '<S46>/Warning' incorporates:
        //   ActionPort: '<S54>/Action Port'

        // Assertion: '<S54>/Assertion' incorporates:
        //   Constant: '<S46>/Constant1'

        utAssert(Hardware_controller_P.Constant1_Value != 0.0);

        // End of Outputs for SubSystem: '<S46>/Warning'

        // Update for IfAction SubSystem: '<S46>/Warning' incorporates:
        //   ActionPort: '<S54>/Action Port'

        // Update for If: '<S46>/If'
        srUpdateBC(Hardware_controller_DW.Warning_SubsysRanBC_l);

        // End of Update for SubSystem: '<S46>/Warning'
      } else if (Hardware_controller_P.DirectionCosineMatrixtoRotati_f == 3) {
        // Outputs for IfAction SubSystem: '<S46>/Error' incorporates:
        //   ActionPort: '<S52>/Action Port'

        // Assertion: '<S52>/Assertion' incorporates:
        //   Constant: '<S46>/Constant1'

        utAssert(Hardware_controller_P.Constant1_Value != 0.0);

        // End of Outputs for SubSystem: '<S46>/Error'

        // Update for IfAction SubSystem: '<S46>/Error' incorporates:
        //   ActionPort: '<S52>/Action Port'

        // Update for If: '<S46>/If'
        srUpdateBC(Hardware_controller_DW.Error_SubsysRanBC_l);

        // End of Update for SubSystem: '<S46>/Error'
      } else {
        // Update for IfAction SubSystem: '<S46>/None' incorporates:
        //   ActionPort: '<S53>/Action Port'

        // Update for If: '<S46>/If'
        srUpdateBC(Hardware_controller_DW.None_SubsysRanBC_l);

        // End of Update for SubSystem: '<S46>/None'
      }

      // End of If: '<S46>/If'
      // End of Outputs for SubSystem: '<S43>/If Not Proper'

      // Update for IfAction SubSystem: '<S43>/If Not Proper' incorporates:
      //   ActionPort: '<S46>/Action Port'

      // Update for If: '<S43>/If'
      srUpdateBC(Hardware_controller_DW.IfNotProper_SubsysRanBC);

      // End of Update for SubSystem: '<S43>/If Not Proper'
    } else if (tmp) {
      // Outputs for IfAction SubSystem: '<S43>/Else If Not Orthogonal' incorporates:
      //   ActionPort: '<S44>/Action Port'

      // If: '<S44>/If' incorporates:
      //   Constant: '<S44>/Constant'

      if (Hardware_controller_P.DirectionCosineMatrixtoRotati_f == 2) {
        // Outputs for IfAction SubSystem: '<S44>/Warning' incorporates:
        //   ActionPort: '<S51>/Action Port'

        // Assertion: '<S51>/Assertion' incorporates:
        //   Constant: '<S44>/Constant1'

        utAssert(Hardware_controller_P.Constant1_Value_j != 0.0);

        // End of Outputs for SubSystem: '<S44>/Warning'

        // Update for IfAction SubSystem: '<S44>/Warning' incorporates:
        //   ActionPort: '<S51>/Action Port'

        // Update for If: '<S44>/If'
        srUpdateBC(Hardware_controller_DW.Warning_SubsysRanBC);

        // End of Update for SubSystem: '<S44>/Warning'
      } else if (Hardware_controller_P.DirectionCosineMatrixtoRotati_f == 3) {
        // Outputs for IfAction SubSystem: '<S44>/Error' incorporates:
        //   ActionPort: '<S49>/Action Port'

        // Assertion: '<S49>/Assertion' incorporates:
        //   Constant: '<S44>/Constant1'

        utAssert(Hardware_controller_P.Constant1_Value_j != 0.0);

        // End of Outputs for SubSystem: '<S44>/Error'

        // Update for IfAction SubSystem: '<S44>/Error' incorporates:
        //   ActionPort: '<S49>/Action Port'

        // Update for If: '<S44>/If'
        srUpdateBC(Hardware_controller_DW.Error_SubsysRanBC);

        // End of Update for SubSystem: '<S44>/Error'
      } else {
        // Update for IfAction SubSystem: '<S44>/None' incorporates:
        //   ActionPort: '<S50>/Action Port'

        // Update for If: '<S44>/If'
        srUpdateBC(Hardware_controller_DW.None_SubsysRanBC);

        // End of Update for SubSystem: '<S44>/None'
      }

      // End of If: '<S44>/If'
      // End of Outputs for SubSystem: '<S43>/Else If Not Orthogonal'

      // Update for IfAction SubSystem: '<S43>/Else If Not Orthogonal' incorporates:
      //   ActionPort: '<S44>/Action Port'

      // Update for If: '<S43>/If'
      srUpdateBC(Hardware_controller_DW.ElseIfNotOrthogonal_SubsysRanBC);

      // End of Update for SubSystem: '<S43>/Else If Not Orthogonal'
    } else {
      // Update for IfAction SubSystem: '<S43>/Else No Action' incorporates:
      //   ActionPort: '<S45>/Action Port'

      // Update for If: '<S43>/If'
      srUpdateBC(Hardware_controller_DW.ElseNoAction_SubsysRanBC);

      // End of Update for SubSystem: '<S43>/Else No Action'
    }

    // End of If: '<S43>/If'
    // End of Outputs for SubSystem: '<S34>/If Warning//Error'

    // Update for IfAction SubSystem: '<S34>/If Warning//Error' incorporates:
    //   ActionPort: '<S43>/if'

    // Update for If: '<S34>/If1'
    srUpdateBC(Hardware_controller_DW.IfWarningError_SubsysRanBC);

    // End of Update for SubSystem: '<S34>/If Warning//Error'
  }

  // End of If: '<S34>/If1'

  // If: '<S29>/If'
  if ((Hardware_controller_B.Product_m >= 1.0) ||
      (Hardware_controller_B.Product_m <= -1.0)) {
    // Outputs for IfAction SubSystem: '<S29>/AxisRotZeroR3' incorporates:
    //   ActionPort: '<S32>/Action Port'

    // Fcn: '<S32>/Fcn1' incorporates:
    //   Concatenate: '<S67>/Vector Concatenate'
    //   Gain: '<S33>/Gain3'
    //   Selector: '<S33>/Selector3'

    Hardware_controller_B.Product3_m = rt_atan2d_snf
      (Hardware_controller_P.Gain3_Gain[0] *
       Hardware_controller_B.VectorConcatenate[1],
       Hardware_controller_P.Gain3_Gain[1] *
       Hardware_controller_B.VectorConcatenate[4]);

    // If: '<S39>/If' incorporates:
    //   Constant: '<S40>/Constant'
    //   Constant: '<S41>/Constant'

    if (Hardware_controller_B.Product_m > 1.0) {
      // Outputs for IfAction SubSystem: '<S39>/If Action Subsystem' incorporates:
      //   ActionPort: '<S40>/Action Port'

      Hardware_controller_B.Product_m = Hardware_controller_P.Constant_Value_o;

      // End of Outputs for SubSystem: '<S39>/If Action Subsystem'

      // Update for IfAction SubSystem: '<S39>/If Action Subsystem' incorporates:
      //   ActionPort: '<S40>/Action Port'

      // Update for If: '<S39>/If' incorporates:
      //   Constant: '<S40>/Constant'

      srUpdateBC(Hardware_controller_DW.IfActionSubsystem_SubsysRanBC_c);

      // End of Update for SubSystem: '<S39>/If Action Subsystem'
    } else if (Hardware_controller_B.Product_m < -1.0) {
      // Outputs for IfAction SubSystem: '<S39>/If Action Subsystem1' incorporates:
      //   ActionPort: '<S41>/Action Port'

      Hardware_controller_B.Product_m = Hardware_controller_P.Constant_Value_m;

      // End of Outputs for SubSystem: '<S39>/If Action Subsystem1'

      // Update for IfAction SubSystem: '<S39>/If Action Subsystem1' incorporates:
      //   ActionPort: '<S41>/Action Port'

      // Update for If: '<S39>/If' incorporates:
      //   Constant: '<S41>/Constant'

      srUpdateBC(Hardware_controller_DW.IfActionSubsystem1_SubsysRanB_i);

      // End of Update for SubSystem: '<S39>/If Action Subsystem1'
    } else {
      // Update for IfAction SubSystem: '<S39>/If Action Subsystem2' incorporates:
      //   ActionPort: '<S42>/Action Port'

      // Update for If: '<S39>/If'
      srUpdateBC(Hardware_controller_DW.IfActionSubsystem2_SubsysRanB_n);

      // End of Update for SubSystem: '<S39>/If Action Subsystem2'
    }

    // End of If: '<S39>/If'

    // Fcn: '<S32>/Fcn2'
    if (Hardware_controller_B.Product_m > 1.0) {
      Hardware_controller_B.Product_m = 1.0;
    } else if (Hardware_controller_B.Product_m < -1.0) {
      Hardware_controller_B.Product_m = -1.0;
    }

    Hardware_controller_B.Product_m = asin(Hardware_controller_B.Product_m);

    // End of Fcn: '<S32>/Fcn2'

    // Fcn: '<S32>/Fcn3'
    Hardware_controller_B.Product1_c = 0.0;

    // End of Outputs for SubSystem: '<S29>/AxisRotZeroR3'

    // Update for IfAction SubSystem: '<S29>/AxisRotZeroR3' incorporates:
    //   ActionPort: '<S32>/Action Port'

    // Update for If: '<S29>/If'
    srUpdateBC(Hardware_controller_DW.AxisRotZeroR3_SubsysRanBC);

    // End of Update for SubSystem: '<S29>/AxisRotZeroR3'
  } else {
    // Outputs for IfAction SubSystem: '<S29>/AxisRotDefault' incorporates:
    //   ActionPort: '<S31>/Action Port'

    // Fcn: '<S31>/Fcn1' incorporates:
    //   Concatenate: '<S67>/Vector Concatenate'
    //   Gain: '<S33>/Gain1'
    //   Selector: '<S33>/Selector1'

    Hardware_controller_B.Product3_m = rt_atan2d_snf
      (Hardware_controller_P.Gain1_Gain[0] *
       Hardware_controller_B.VectorConcatenate[3],
       Hardware_controller_B.VectorConcatenate[0] *
       Hardware_controller_P.Gain1_Gain[1]);

    // Update for IfAction SubSystem: '<S35>/If Action Subsystem2' incorporates:
    //   ActionPort: '<S38>/Action Port'

    // Update for If: '<S35>/If'
    srUpdateBC(Hardware_controller_DW.IfActionSubsystem2_SubsysRanBC);

    // End of Update for SubSystem: '<S35>/If Action Subsystem2'

    // Outputs for IfAction SubSystem: '<S35>/If Action Subsystem2' incorporates:
    //   ActionPort: '<S38>/Action Port'

    // If: '<S35>/If' incorporates:
    //   Fcn: '<S31>/Fcn2'
    //   SignalConversion generated from: '<S38>/In'

    Hardware_controller_B.Product_m = asin(Hardware_controller_B.Product_m);

    // End of Outputs for SubSystem: '<S35>/If Action Subsystem2'

    // Fcn: '<S31>/Fcn3' incorporates:
    //   Concatenate: '<S67>/Vector Concatenate'
    //   Gain: '<S33>/Gain2'
    //   Selector: '<S33>/Selector2'

    Hardware_controller_B.Product1_c = rt_atan2d_snf
      (Hardware_controller_P.Gain2_Gain[0] *
       Hardware_controller_B.VectorConcatenate[7],
       Hardware_controller_P.Gain2_Gain[1] *
       Hardware_controller_B.VectorConcatenate[8]);

    // End of Outputs for SubSystem: '<S29>/AxisRotDefault'

    // Update for IfAction SubSystem: '<S29>/AxisRotDefault' incorporates:
    //   ActionPort: '<S31>/Action Port'

    // Update for If: '<S29>/If'
    srUpdateBC(Hardware_controller_DW.AxisRotDefault_SubsysRanBC);

    // End of Update for SubSystem: '<S29>/AxisRotDefault'
  }

  // End of If: '<S29>/If'

  // RateTransition: '<S10>/Rate Transition'
  if (tmp_0) {
    Hardware_controller_DW.RateTransition_Buffer[0] =
      Hardware_controller_B.Product1_c;
    Hardware_controller_DW.RateTransition_Buffer[1] =
      Hardware_controller_B.Product_m;
    Hardware_controller_DW.RateTransition_Buffer[2] =
      Hardware_controller_B.Product3_m;
  }

  // Update absolute time
  // The "clockTick0" counts the number of times the code of this task has
  //  been executed. The absolute time is the multiplication of "clockTick0"
  //  and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
  //  overflow during the application lifespan selected.

  Hardware_controller_M->Timing.taskTime0 =
    ((time_T)(++Hardware_controller_M->Timing.clockTick0)) *
    Hardware_controller_M->Timing.stepSize0;
}

// Model step function for TID1
void Hardware_controller_step1(void)   // Sample time: [0.01s, 0.0s]
{
  real_T q;
  real_T rtb_Saturation_o_tmp_tmp;
  int32_T i;
  int32_T partialTrueCount;
  int32_T trueCount;
  real32_T u0;
  boolean_T positiveInput_data[3];
  boolean_T rEQ0;
  static const real_T a[9] = { 0.47, 0.0, 0.0, 0.0, 0.47, 0.0, 0.0, 0.0, 0.12 };

  static const int8_T b[3] = { 7, 7, 9 };

  static const real_T rate_limits[3] = { 1.2217304763960306, 1.2217304763960306,
    0.52359877559829882 };

  static const int8_T y[9] = { 1, 0, 0, 0, -1, 0, 0, 0, -1 };

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_k);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_o);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_j);

  // Reset subsysRan breadcrumbs
  srClearBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC);

  // Reshape: '<S10>/Reshape4' incorporates:
  //   RateTransition: '<S10>/Rate Transition'

  Hardware_controller_B.Reshape4[0] =
    Hardware_controller_DW.RateTransition_Buffer[0];
  Hardware_controller_B.Reshape4[1] =
    Hardware_controller_DW.RateTransition_Buffer[1];
  Hardware_controller_B.Reshape4[2] =
    Hardware_controller_DW.RateTransition_Buffer[2];

  // MATLABSystem: '<S74>/SourceBlock'
  rEQ0 = uORB_read_step(Hardware_controller_DW.obj_d.orbMetadataObj,
                        &Hardware_controller_DW.obj_d.eventStructObj,
                        &Hardware_controller_B.r, false, 1.0);

  // Outputs for Enabled SubSystem: '<S74>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S75>/Enable'

  // Start for MATLABSystem: '<S74>/SourceBlock'
  if (rEQ0) {
    // SignalConversion generated from: '<S75>/In1'
    Hardware_controller_B.In1 = Hardware_controller_B.r;
    srUpdateBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC);
  }

  // End of Outputs for SubSystem: '<S74>/Enabled Subsystem'

  // Reshape: '<S12>/Reshape' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion11'

  Hardware_controller_B.Reshape[0] = Hardware_controller_B.In1.x;
  Hardware_controller_B.Reshape[1] = Hardware_controller_B.In1.y;
  Hardware_controller_B.Reshape[2] = Hardware_controller_B.In1.z;

  // Sum: '<S20>/Subtract' incorporates:
  //   Constant: '<S5>/Constant2'
  //   Reshape: '<S12>/Reshape'

  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_P.Constant2_Value[0]
    - Hardware_controller_B.Reshape[0];

  // Sum: '<S20>/Subtract1' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'
  //   Gain: '<S22>/Kd'
  //   Gain: '<S22>/Kp'
  //   Sum: '<S20>/Subtract'
  //   Sum: '<S22>/Add'
  //   UnitDelay: '<S22>/Unit Delay'

  q = (Hardware_controller_P.Kp_Gain[0] * Hardware_controller_B.rtb_Subtract_p +
       Hardware_controller_P.Kd_Gain[0] *
       Hardware_controller_DW.UnitDelay_DSTATE[0]) -
    Hardware_controller_B.In1.vx;
  Hardware_controller_DW.UnitDelay_DSTATE[0] = q;

  // Sum: '<S23>/Add' incorporates:
  //   Gain: '<S23>/Kd'
  //   Gain: '<S23>/Kp'
  //   Sum: '<S20>/Subtract1'
  //   UnitDelay: '<S23>/Unit Delay'

  Hardware_controller_DW.UnitDelay_DSTATE_m[0] = Hardware_controller_P.Kp_Gain_e
    * q + Hardware_controller_P.Kd_Gain_f *
    Hardware_controller_DW.UnitDelay_DSTATE_m[0];

  // MATLAB Function: '<S20>/ApplyRateLimits' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'

  if (rtIsNaN(Hardware_controller_B.rtb_Subtract_p)) {
    Hardware_controller_B.Subtract[0] = (rtNaN);
  } else if (Hardware_controller_B.rtb_Subtract_p < 0.0) {
    Hardware_controller_B.Subtract[0] = -1.0;
  } else {
    Hardware_controller_B.Subtract[0] = (Hardware_controller_B.rtb_Subtract_p >
      0.0);
  }

  Hardware_controller_B.y[0] = fabs(static_cast<real_T>
    (Hardware_controller_B.In1.vx));

  // Sum: '<S20>/Subtract' incorporates:
  //   Constant: '<S5>/Constant2'
  //   Reshape: '<S12>/Reshape'

  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_P.Constant2_Value[1]
    - Hardware_controller_B.Reshape[1];

  // Sum: '<S20>/Subtract1' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'
  //   Gain: '<S22>/Kd'
  //   Gain: '<S22>/Kp'
  //   Sum: '<S20>/Subtract'
  //   Sum: '<S22>/Add'
  //   UnitDelay: '<S22>/Unit Delay'

  q = (Hardware_controller_P.Kp_Gain[1] * Hardware_controller_B.rtb_Subtract_p +
       Hardware_controller_P.Kd_Gain[1] *
       Hardware_controller_DW.UnitDelay_DSTATE[1]) -
    Hardware_controller_B.In1.vy;
  Hardware_controller_DW.UnitDelay_DSTATE[1] = q;

  // Sum: '<S23>/Add' incorporates:
  //   Gain: '<S23>/Kd'
  //   Gain: '<S23>/Kp'
  //   Sum: '<S20>/Subtract1'
  //   UnitDelay: '<S23>/Unit Delay'

  Hardware_controller_DW.UnitDelay_DSTATE_m[1] = Hardware_controller_P.Kp_Gain_e
    * q + Hardware_controller_P.Kd_Gain_f *
    Hardware_controller_DW.UnitDelay_DSTATE_m[1];

  // MATLAB Function: '<S20>/ApplyRateLimits' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'

  if (rtIsNaN(Hardware_controller_B.rtb_Subtract_p)) {
    Hardware_controller_B.Subtract[1] = (rtNaN);
  } else if (Hardware_controller_B.rtb_Subtract_p < 0.0) {
    Hardware_controller_B.Subtract[1] = -1.0;
  } else {
    Hardware_controller_B.Subtract[1] = (Hardware_controller_B.rtb_Subtract_p >
      0.0);
  }

  Hardware_controller_B.y[1] = fabs(static_cast<real_T>
    (Hardware_controller_B.In1.vy));

  // Sum: '<S20>/Subtract' incorporates:
  //   Constant: '<S5>/Constant2'
  //   Reshape: '<S12>/Reshape'

  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_P.Constant2_Value[2]
    - Hardware_controller_B.Reshape[2];

  // Sum: '<S20>/Subtract1' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'
  //   Gain: '<S22>/Kd'
  //   Gain: '<S22>/Kp'
  //   Sum: '<S20>/Subtract'
  //   Sum: '<S22>/Add'
  //   UnitDelay: '<S22>/Unit Delay'

  q = (Hardware_controller_P.Kp_Gain[2] * Hardware_controller_B.rtb_Subtract_p +
       Hardware_controller_P.Kd_Gain[2] *
       Hardware_controller_DW.UnitDelay_DSTATE[2]) -
    Hardware_controller_B.In1.vz;
  Hardware_controller_DW.UnitDelay_DSTATE[2] = q;

  // Sum: '<S23>/Add' incorporates:
  //   Gain: '<S23>/Kd'
  //   Gain: '<S23>/Kp'
  //   Sum: '<S20>/Subtract1'
  //   UnitDelay: '<S23>/Unit Delay'

  Hardware_controller_DW.UnitDelay_DSTATE_m[2] = Hardware_controller_P.Kp_Gain_e
    * q + Hardware_controller_P.Kd_Gain_f *
    Hardware_controller_DW.UnitDelay_DSTATE_m[2];

  // MATLAB Function: '<S20>/ApplyRateLimits' incorporates:
  //   DataTypeConversion: '<S12>/Data Type Conversion10'

  if (rtIsNaN(Hardware_controller_B.rtb_Subtract_p)) {
    Hardware_controller_B.Subtract[2] = (rtNaN);
  } else if (Hardware_controller_B.rtb_Subtract_p < 0.0) {
    Hardware_controller_B.Subtract[2] = -1.0;
  } else {
    Hardware_controller_B.Subtract[2] = (Hardware_controller_B.rtb_Subtract_p >
      0.0);
  }

  Hardware_controller_B.y[2] = fabs(static_cast<real_T>
    (Hardware_controller_B.In1.vz));

  // MATLAB Function: '<S13>/CalculateFixedTiltAttitude' incorporates:
  //   Constant: '<Root>/psi_des'
  //   Constant: '<S13>/kappa_sp'
  //   Constant: '<S13>/lamda_sp'

  Hardware_controller_B.d = Hardware_controller_P.kappa_sp_Value;
  Hardware_controller_cosd(&Hardware_controller_B.d);
  q = Hardware_controller_P.kappa_sp_Value;
  Hardware_controller_sind(&q);
  Hardware_controller_B.r_vec[0] = q;
  Hardware_controller_B.r_vec[1] = 0.0 - Hardware_controller_B.d;
  Hardware_controller_B.r_vec[2] = Hardware_controller_B.d * 0.0 - q * 0.0;
  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_norm
    (Hardware_controller_B.r_vec);
  q /= Hardware_controller_B.rtb_Subtract_p;
  Hardware_controller_B.DataTypeConversion10[0] = q;
  Hardware_controller_B.c = q * 0.0;
  q = (0.0 - Hardware_controller_B.d) / Hardware_controller_B.rtb_Subtract_p;
  Hardware_controller_B.DataTypeConversion10[1] = q;
  Hardware_controller_B.c += q * 0.0;
  q = Hardware_controller_B.r_vec[2] / Hardware_controller_B.rtb_Subtract_p;
  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_P.lamda_sp_Value;
  Hardware_controller_cosd(&Hardware_controller_B.rtb_Subtract_p);
  Hardware_controller_B.d = (1.0 - Hardware_controller_B.rtb_Subtract_p) *
    (Hardware_controller_B.c + q);
  Hardware_controller_B.c = Hardware_controller_P.lamda_sp_Value;
  Hardware_controller_sind(&Hardware_controller_B.c);
  Hardware_controller_B.z_axis[0] = (Hardware_controller_B.DataTypeConversion10
    [1] - q * 0.0) * Hardware_controller_B.c + (Hardware_controller_B.d *
    Hardware_controller_B.DataTypeConversion10[0] + 0.0 *
    Hardware_controller_B.rtb_Subtract_p);
  Hardware_controller_B.z_axis[1] = (q * 0.0 -
    Hardware_controller_B.DataTypeConversion10[0]) * Hardware_controller_B.c +
    (Hardware_controller_B.d * Hardware_controller_B.DataTypeConversion10[1] +
     0.0 * Hardware_controller_B.rtb_Subtract_p);
  Hardware_controller_B.z_axis[2] = (Hardware_controller_B.DataTypeConversion10
    [0] * 0.0 - Hardware_controller_B.DataTypeConversion10[1] * 0.0) *
    Hardware_controller_B.c + (Hardware_controller_B.d * q +
    Hardware_controller_B.rtb_Subtract_p);
  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_P.psi_des_Value;
  Hardware_controller_sind(&Hardware_controller_B.rtb_Subtract_p);
  q = Hardware_controller_P.psi_des_Value;
  Hardware_controller_cosd(&q);
  Hardware_controller_B.x_c[0] = q * Hardware_controller_B.z_axis[2] -
    Hardware_controller_B.z_axis[1] * 0.0;
  Hardware_controller_B.x_c[1] = Hardware_controller_B.z_axis[0] * 0.0 -
    -Hardware_controller_B.rtb_Subtract_p * Hardware_controller_B.z_axis[2];
  Hardware_controller_B.x_c[2] = -Hardware_controller_B.rtb_Subtract_p *
    Hardware_controller_B.z_axis[1] - Hardware_controller_B.z_axis[0] * q;
  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_norm
    (Hardware_controller_B.x_c);

  // Switch: '<S13>/Switch between zero tilt and  fixed tilt' incorporates:
  //   Constant: '<S13>/0 for zero tilt 1 for fixed tilt'
  //   MATLAB Function: '<S13>/CalculateFixedTiltAttitude'
  //   MATLAB Function: '<S13>/CalculateZeroTiltToAttitude'

  if (Hardware_controller_P.uforzerotilt1forfixedtilt_Value >
      Hardware_controller_P.Switchbetweenzerotiltandfixedti) {
    q = 0.0;
    Hardware_controller_B.rtb_Subtract_p = 0.0;
  } else {
    q = rt_atan2d_snf(Hardware_controller_B.x_c[1] /
                      Hardware_controller_B.rtb_Subtract_p *
                      Hardware_controller_B.z_axis[0] -
                      Hardware_controller_B.x_c[0] /
                      Hardware_controller_B.rtb_Subtract_p *
                      Hardware_controller_B.z_axis[1],
                      Hardware_controller_B.z_axis[2]) * 57.295779513082323;
    Hardware_controller_B.rtb_Subtract_p = -(asin(Hardware_controller_B.x_c[2] /
      Hardware_controller_B.rtb_Subtract_p) * 57.295779513082323);
  }

  // MATLAB Function: '<S14>/filter' incorporates:
  //   Reshape: '<S10>/Reshape4'
  //   Switch: '<S13>/Switch between zero tilt and  fixed tilt'

  Hardware_controller_B.DataTypeConversion10[0] = q -
    Hardware_controller_B.Reshape4[0];
  Hardware_controller_B.DataTypeConversion10[1] =
    Hardware_controller_B.rtb_Subtract_p - Hardware_controller_B.Reshape4[1];
  Hardware_controller_B.DataTypeConversion10[2] =
    Hardware_controller_P.psi_des_Value - Hardware_controller_B.Reshape4[2];
  trueCount = 0;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<S14>/filter'
    q = Hardware_controller_B.DataTypeConversion10[i];
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      trueCount++;
    }
  }

  partialTrueCount = 0;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<S14>/filter'
    q = Hardware_controller_B.DataTypeConversion10[i];
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      Hardware_controller_B.varargin_1_data[partialTrueCount] = q +
        3.1415926535897931;
      partialTrueCount++;
    }
  }

  // MATLAB Function: '<S14>/filter'
  for (i = 0; i < trueCount; i++) {
    q = Hardware_controller_B.varargin_1_data[i];
    positiveInput_data[i] = (q > 0.0);
    if (rtIsNaN(q)) {
      Hardware_controller_B.rtb_Subtract_p = (rtNaN);
    } else if (rtIsInf(q)) {
      Hardware_controller_B.rtb_Subtract_p = (rtNaN);
    } else if (q == 0.0) {
      Hardware_controller_B.rtb_Subtract_p = 0.0;
    } else {
      Hardware_controller_B.rtb_Subtract_p = fmod(q, 6.2831853071795862);
      rEQ0 = (Hardware_controller_B.rtb_Subtract_p == 0.0);
      if (!rEQ0) {
        q = fabs(q / 6.2831853071795862);
        rEQ0 = !(fabs(q - floor(q + 0.5)) > 2.2204460492503131E-16 * q);
      }

      if (rEQ0) {
        Hardware_controller_B.rtb_Subtract_p = 0.0;
      } else if (Hardware_controller_B.rtb_Subtract_p < 0.0) {
        Hardware_controller_B.rtb_Subtract_p += 6.2831853071795862;
      }
    }

    Hardware_controller_B.varargin_1_data[i] =
      Hardware_controller_B.rtb_Subtract_p;
    if ((Hardware_controller_B.varargin_1_data[i] == 0.0) &&
        positiveInput_data[i]) {
      Hardware_controller_B.varargin_1_data[i] = 6.2831853071795862;
    }
  }

  partialTrueCount = 0;
  trueCount = 0;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<S14>/filter'
    q = Hardware_controller_B.DataTypeConversion10[i];
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      q = Hardware_controller_B.varargin_1_data[partialTrueCount] -
        3.1415926535897931;
      Hardware_controller_B.DataTypeConversion10[i] = q;
      partialTrueCount++;
    }

    // MATLAB Function: '<S14>/MATLAB Function'
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      trueCount++;
    }
  }

  // MATLAB Function: '<S14>/MATLAB Function'
  Hardware_controller_B.x_c[0] = Hardware_controller_B.DataTypeConversion10[0];
  Hardware_controller_B.x_c[1] = Hardware_controller_B.DataTypeConversion10[1];
  Hardware_controller_B.x_c[2] = Hardware_controller_B.DataTypeConversion10[2];
  partialTrueCount = 0;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<S14>/MATLAB Function'
    q = Hardware_controller_B.DataTypeConversion10[i];
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      Hardware_controller_B.varargin_1_data[partialTrueCount] = q +
        3.1415926535897931;
      partialTrueCount++;
    }
  }

  // MATLAB Function: '<S14>/MATLAB Function'
  for (i = 0; i < trueCount; i++) {
    q = Hardware_controller_B.varargin_1_data[i];
    positiveInput_data[i] = (q > 0.0);
    if (rtIsNaN(q)) {
      Hardware_controller_B.rtb_Subtract_p = (rtNaN);
    } else if (rtIsInf(q)) {
      Hardware_controller_B.rtb_Subtract_p = (rtNaN);
    } else if (q == 0.0) {
      Hardware_controller_B.rtb_Subtract_p = 0.0;
    } else {
      Hardware_controller_B.rtb_Subtract_p = fmod(q, 6.2831853071795862);
      rEQ0 = (Hardware_controller_B.rtb_Subtract_p == 0.0);
      if (!rEQ0) {
        q = fabs(q / 6.2831853071795862);
        rEQ0 = !(fabs(q - floor(q + 0.5)) > 2.2204460492503131E-16 * q);
      }

      if (rEQ0) {
        Hardware_controller_B.rtb_Subtract_p = 0.0;
      } else if (Hardware_controller_B.rtb_Subtract_p < 0.0) {
        Hardware_controller_B.rtb_Subtract_p += 6.2831853071795862;
      }
    }

    Hardware_controller_B.varargin_1_data[i] =
      Hardware_controller_B.rtb_Subtract_p;
    if ((Hardware_controller_B.varargin_1_data[i] == 0.0) &&
        positiveInput_data[i]) {
      Hardware_controller_B.varargin_1_data[i] = 6.2831853071795862;
    }
  }

  partialTrueCount = 0;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<S14>/MATLAB Function'
    q = Hardware_controller_B.DataTypeConversion10[i];
    if ((q < -3.1415926535897931) || (q > 3.1415926535897931)) {
      Hardware_controller_B.x_c[i] =
        Hardware_controller_B.varargin_1_data[partialTrueCount] -
        3.1415926535897931;
      partialTrueCount++;
    }
  }

  // MATLAB Function: '<S14>/MATLAB Function' incorporates:
  //   UnitDelay: '<S14>/Unit Delay'

  if (rtIsNaN(Hardware_controller_B.x_c[0])) {
    Hardware_controller_B.rpy_des_a[0] = (rtNaN);
  } else if (Hardware_controller_B.x_c[0] < 0.0) {
    Hardware_controller_B.rpy_des_a[0] = -1.0;
  } else {
    Hardware_controller_B.rpy_des_a[0] = (Hardware_controller_B.x_c[0] > 0.0);
  }

  Hardware_controller_B.r_vec[0] = fabs
    (Hardware_controller_DW.UnitDelay_DSTATE_n[0]);
  Hardware_controller_B.z_axis[0] = 1.0;
  if (fabs(0.2 * Hardware_controller_B.x_c[0]) > 1.2217304763960306) {
    Hardware_controller_B.z_axis[0] = 0.0;
  }

  if (rtIsNaN(Hardware_controller_B.x_c[1])) {
    Hardware_controller_B.rpy_des_a[1] = (rtNaN);
  } else if (Hardware_controller_B.x_c[1] < 0.0) {
    Hardware_controller_B.rpy_des_a[1] = -1.0;
  } else {
    Hardware_controller_B.rpy_des_a[1] = (Hardware_controller_B.x_c[1] > 0.0);
  }

  Hardware_controller_B.r_vec[1] = fabs
    (Hardware_controller_DW.UnitDelay_DSTATE_n[1]);
  Hardware_controller_B.z_axis[1] = 1.0;
  if (fabs(0.2 * Hardware_controller_B.x_c[1]) > 1.2217304763960306) {
    Hardware_controller_B.z_axis[1] = 0.0;
  }

  if (rtIsNaN(Hardware_controller_B.x_c[2])) {
    Hardware_controller_B.rpy_des_a[2] = (rtNaN);
  } else if (Hardware_controller_B.x_c[2] < 0.0) {
    Hardware_controller_B.rpy_des_a[2] = -1.0;
  } else {
    Hardware_controller_B.rpy_des_a[2] = (Hardware_controller_B.x_c[2] > 0.0);
  }

  Hardware_controller_B.r_vec[2] = fabs
    (Hardware_controller_DW.UnitDelay_DSTATE_n[2]);
  Hardware_controller_B.z_axis[2] = 1.0;
  if (fabs(0.2 * Hardware_controller_B.x_c[2]) > 0.52359877559829882) {
    Hardware_controller_B.z_axis[2] = 0.0;
  }

  // MATLABSystem: '<S72>/SourceBlock'
  rEQ0 = uORB_read_step(Hardware_controller_DW.obj_l.orbMetadataObj,
                        &Hardware_controller_DW.obj_l.eventStructObj,
                        &Hardware_controller_B.r2, false, 1.0);

  // Outputs for Enabled SubSystem: '<S72>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S73>/Enable'

  // Start for MATLABSystem: '<S72>/SourceBlock'
  if (rEQ0) {
    // SignalConversion generated from: '<S73>/In1'
    Hardware_controller_B.In1_f = Hardware_controller_B.r2;
    srUpdateBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_j);
  }

  // End of Outputs for SubSystem: '<S72>/Enabled Subsystem'

  // MATLAB Function: '<Root>/DCM' incorporates:
  //   Reshape: '<S10>/Reshape4'

  Hardware_controller_B.rtb_Subtract_p = cos(Hardware_controller_B.Reshape4[1]);
  q = sin(Hardware_controller_B.Reshape4[1]);
  Hardware_controller_B.d = cos(Hardware_controller_B.Reshape4[2]);
  Hardware_controller_B.c = sin(Hardware_controller_B.Reshape4[2]);
  Hardware_controller_B.rtb_Saturation_o_tmp_k = sin
    (Hardware_controller_B.Reshape4[0]);
  Hardware_controller_B.rtb_Saturation_o_tmp_c = cos
    (Hardware_controller_B.Reshape4[0]);
  Hardware_controller_B.rtb_Saturation_o_tmp[0] =
    Hardware_controller_B.rtb_Subtract_p * Hardware_controller_B.d;
  Hardware_controller_B.rtb_Saturation_o_tmp[3] =
    Hardware_controller_B.rtb_Subtract_p * Hardware_controller_B.c;
  Hardware_controller_B.rtb_Saturation_o_tmp[6] = -q;
  rtb_Saturation_o_tmp_tmp = Hardware_controller_B.rtb_Saturation_o_tmp_k * q;
  Hardware_controller_B.rtb_Saturation_o_tmp[1] = rtb_Saturation_o_tmp_tmp *
    Hardware_controller_B.d - Hardware_controller_B.rtb_Saturation_o_tmp_c *
    Hardware_controller_B.c;
  Hardware_controller_B.rtb_Saturation_o_tmp[4] = rtb_Saturation_o_tmp_tmp *
    Hardware_controller_B.c + Hardware_controller_B.rtb_Saturation_o_tmp_c *
    Hardware_controller_B.d;
  Hardware_controller_B.rtb_Saturation_o_tmp[7] =
    Hardware_controller_B.rtb_Saturation_o_tmp_k *
    Hardware_controller_B.rtb_Subtract_p;
  rtb_Saturation_o_tmp_tmp = Hardware_controller_B.rtb_Saturation_o_tmp_c * q;
  Hardware_controller_B.rtb_Saturation_o_tmp[2] = rtb_Saturation_o_tmp_tmp *
    Hardware_controller_B.d + Hardware_controller_B.rtb_Saturation_o_tmp_k *
    Hardware_controller_B.c;
  Hardware_controller_B.rtb_Saturation_o_tmp[5] = rtb_Saturation_o_tmp_tmp *
    Hardware_controller_B.c - Hardware_controller_B.rtb_Saturation_o_tmp_k *
    Hardware_controller_B.d;
  Hardware_controller_B.rtb_Saturation_o_tmp[8] =
    Hardware_controller_B.rtb_Saturation_o_tmp_c *
    Hardware_controller_B.rtb_Subtract_p;
  for (i = 0; i < 3; i++) {
    // MATLAB Function: '<Root>/Force Moment Calculator' incorporates:
    //   DataTypeConversion: '<S11>/Data Type Conversion8'

    Hardware_controller_B.varargin_1_data[i] = (a[i + 3] *
      Hardware_controller_B.In1_f.y + a[i] * Hardware_controller_B.In1_f.x) +
      a[i + 6] * Hardware_controller_B.In1_f.z;

    // Saturate: '<S20>/Saturation' incorporates:
    //   MATLAB Function: '<Root>/Force Moment Calculator'
    //   MATLAB Function: '<S20>/ApplyRateLimits'
    //   Sum: '<S23>/Add'

    Hardware_controller_B.rtb_Subtract_p = (Hardware_controller_B.Subtract[i] *
      static_cast<real_T>(b[i]) - Hardware_controller_B.y[i]) * 0.0 * 0.0 +
      Hardware_controller_DW.UnitDelay_DSTATE_m[i];
    q = Hardware_controller_P.Saturation_LowerSat[i];
    Hardware_controller_B.d = Hardware_controller_P.Saturation_UpperSat[i];
    if (Hardware_controller_B.rtb_Subtract_p > Hardware_controller_B.d) {
      Hardware_controller_B.rtb_Subtract_p = Hardware_controller_B.d;
    } else if (Hardware_controller_B.rtb_Subtract_p < q) {
      Hardware_controller_B.rtb_Subtract_p = q;
    }

    // MATLAB Function: '<Root>/Force Moment Calculator' incorporates:
    //   Saturate: '<S20>/Saturation'

    Hardware_controller_B.dv[i] = ((Hardware_controller_B.rtb_Saturation_o_tmp[i
      + 3] * 0.0 + Hardware_controller_B.rtb_Saturation_o_tmp[i] * 0.0) +
      Hardware_controller_B.rtb_Saturation_o_tmp[i + 6] * -9.81) +
      Hardware_controller_B.rtb_Subtract_p;

    // MATLAB Function: '<S14>/MATLAB Function' incorporates:
    //   Gain: '<S18>/Kp'

    trueCount = static_cast<int32_T>(Hardware_controller_B.z_axis[i]);

    // Saturate: '<S14>/Saturation' incorporates:
    //   Constant: '<S2>/Constant'
    //   Constant: '<S2>/Constant1'
    //   Gain: '<S18>/Kd'
    //   Gain: '<S18>/Kp'
    //   MATLAB Function: '<S14>/MATLAB Function'
    //   MATLAB Function: '<S14>/filter'
    //   Sum: '<S18>/Add'
    //   UnitDelay: '<S14>/Unit Delay'

    Hardware_controller_B.rtb_Subtract_p = ((Hardware_controller_P.Kp_Gain_h *
      Hardware_controller_B.DataTypeConversion10[i] +
      Hardware_controller_P.Constant1_Value_f) +
      (Hardware_controller_P.Constant_Value_k -
       Hardware_controller_DW.UnitDelay_DSTATE_n[i]) *
      Hardware_controller_P.Kd_Gain_j) * static_cast<real_T>(trueCount) +
      (Hardware_controller_B.rpy_des_a[i] * rate_limits[i] -
       Hardware_controller_B.r_vec[i]) * 0.5 * (1.0 - static_cast<real_T>
      (trueCount));
    if (Hardware_controller_B.rtb_Subtract_p >
        Hardware_controller_P.Saturation_UpperSat_m) {
      Hardware_controller_B.dv1[i] = Hardware_controller_P.Saturation_UpperSat_m;
    } else if (Hardware_controller_B.rtb_Subtract_p <
               Hardware_controller_P.Saturation_LowerSat_e) {
      Hardware_controller_B.dv1[i] = Hardware_controller_P.Saturation_LowerSat_e;
    } else {
      Hardware_controller_B.dv1[i] = Hardware_controller_B.rtb_Subtract_p;
    }

    // End of Saturate: '<S14>/Saturation'
  }

  // MATLAB Function: '<Root>/Force Moment Calculator' incorporates:
  //   DataTypeConversion: '<S11>/Data Type Conversion8'

  Hardware_controller_B.x_c[0] = Hardware_controller_B.In1_f.y *
    Hardware_controller_B.varargin_1_data[2] -
    Hardware_controller_B.varargin_1_data[1] * Hardware_controller_B.In1_f.z;
  Hardware_controller_B.x_c[1] = Hardware_controller_B.varargin_1_data[0] *
    Hardware_controller_B.In1_f.z - Hardware_controller_B.In1_f.x *
    Hardware_controller_B.varargin_1_data[2];
  Hardware_controller_B.x_c[2] = Hardware_controller_B.In1_f.x *
    Hardware_controller_B.varargin_1_data[1] -
    Hardware_controller_B.varargin_1_data[0] * Hardware_controller_B.In1_f.y;
  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_B.dv1[1];
  q = Hardware_controller_B.dv1[0];
  Hardware_controller_B.d = Hardware_controller_B.dv1[2];
  for (i = 0; i < 3; i++) {
    // SignalConversion generated from: '<S7>/ SFunction ' incorporates:
    //   MATLAB Function: '<Root>/MATLAB Function1'
    //   Saturate: '<Root>/Saturation'

    Hardware_controller_B.Saturation_o[i] = 1.81289 * Hardware_controller_B.dv[i];
    Hardware_controller_B.Saturation_o[i + 3] = ((a[i + 3] *
      Hardware_controller_B.rtb_Subtract_p + a[i] * q) + a[i + 6] *
      Hardware_controller_B.d) + Hardware_controller_B.x_c[i];
  }

  // MATLAB Function: '<Root>/Control Allocator '
  memset(&Hardware_controller_B.a[0], 0, 36U * sizeof(real_T));
  Hardware_controller_B.a[0] = 3.8827412152980007E+7;
  Hardware_controller_B.a[1] = 3.8827412152980007E+7;
  Hardware_controller_B.a[2] = -1.9413706076490004E+7;
  Hardware_controller_B.a[3] = -1.9413706076490004E+7;
  Hardware_controller_B.a[4] = -1.9413706076490004E+7;
  Hardware_controller_B.a[5] = -1.9413706076490004E+7;
  Hardware_controller_B.a[6] = 0.0;
  Hardware_controller_B.a[7] = 0.0;
  Hardware_controller_B.a[8] = 3.3625525287689328E+7;
  Hardware_controller_B.a[9] = 3.3625525287689328E+7;
  Hardware_controller_B.a[10] = -3.3625525287689328E+7;
  Hardware_controller_B.a[11] = -3.3625525287689328E+7;
  for (i = 0; i < 6; i++) {
    Hardware_controller_B.a[i + 12] = 1.1208508429229775E+7;
  }

  Hardware_controller_B.a[18] = -1.1567321503162244E+8;
  Hardware_controller_B.a[19] = 1.1567321503162244E+8;
  Hardware_controller_B.a[20] = 5.783660751581122E+7;
  Hardware_controller_B.a[21] = -5.783660751581122E+7;
  Hardware_controller_B.a[22] = -5.783660751581122E+7;
  Hardware_controller_B.a[23] = 5.783660751581122E+7;
  Hardware_controller_B.a[24] = 0.0;
  Hardware_controller_B.a[25] = 0.0;
  Hardware_controller_B.a[26] = -1.0017594275480501E+8;
  Hardware_controller_B.a[27] = 1.0017594275480501E+8;
  Hardware_controller_B.a[28] = -1.0017594275480501E+8;
  Hardware_controller_B.a[29] = 1.0017594275480501E+8;
  Hardware_controller_B.a[30] = 8.88045039128858E+7;
  Hardware_controller_B.a[31] = -8.88045039128858E+7;
  Hardware_controller_B.a[32] = 8.88045039128858E+7;
  Hardware_controller_B.a[33] = -8.88045039128858E+7;
  Hardware_controller_B.a[34] = -8.88045039128858E+7;
  Hardware_controller_B.a[35] = 8.88045039128858E+7;

  // MATLAB Function: '<Root>/MATLAB Function1' incorporates:
  //   Saturate: '<Root>/Saturation'

  for (i = 0; i < 9; i++) {
    Hardware_controller_B.rtb_Sqrt_tmp[i] = y[i];
  }

  Hardware_controller_B.rtb_Subtract_p = Hardware_controller_B.Saturation_o[0];
  q = Hardware_controller_B.Saturation_o[3];
  Hardware_controller_B.d = Hardware_controller_B.Saturation_o[1];
  Hardware_controller_B.c = Hardware_controller_B.Saturation_o[4];
  Hardware_controller_B.rtb_Saturation_o_tmp_k =
    Hardware_controller_B.Saturation_o[5];
  Hardware_controller_B.rtb_Saturation_o_tmp_c =
    Hardware_controller_B.Saturation_o[2];
  for (i = 0; i < 3; i++) {
    trueCount = Hardware_controller_B.rtb_Sqrt_tmp[i];
    rtb_Saturation_o_tmp_tmp = static_cast<real_T>(trueCount) *
      Hardware_controller_B.rtb_Subtract_p;
    Hardware_controller_B.rtb_Sqrt_tmp_b = static_cast<real_T>(trueCount) * q;
    trueCount = Hardware_controller_B.rtb_Sqrt_tmp[i + 3];
    rtb_Saturation_o_tmp_tmp += static_cast<real_T>(trueCount) *
      Hardware_controller_B.d;
    Hardware_controller_B.rtb_Sqrt_tmp_b += static_cast<real_T>(trueCount) *
      Hardware_controller_B.c;
    trueCount = Hardware_controller_B.rtb_Sqrt_tmp[i + 6];
    Hardware_controller_B.Subtract[i] = static_cast<real_T>(trueCount) *
      Hardware_controller_B.rtb_Saturation_o_tmp_k +
      Hardware_controller_B.rtb_Sqrt_tmp_b;
    Hardware_controller_B.y[i] = static_cast<real_T>(trueCount) *
      Hardware_controller_B.rtb_Saturation_o_tmp_c + rtb_Saturation_o_tmp_tmp;
  }

  Hardware_controller_B.Saturation_o[0] = Hardware_controller_B.y[0];
  Hardware_controller_B.Saturation_o[3] = Hardware_controller_B.Subtract[0];
  Hardware_controller_B.Saturation_o[1] = Hardware_controller_B.y[1];
  Hardware_controller_B.Saturation_o[4] = Hardware_controller_B.Subtract[1];
  Hardware_controller_B.Saturation_o[2] = Hardware_controller_B.y[2];
  Hardware_controller_B.Saturation_o[5] = Hardware_controller_B.Subtract[2];
  for (i = 0; i < 6; i++) {
    // MATLAB Function: '<Root>/Control Allocator '
    Hardware_controller_B.d = 0.0;
    for (trueCount = 0; trueCount < 6; trueCount++) {
      Hardware_controller_B.d += Hardware_controller_B.a[6 * trueCount + i] *
        Hardware_controller_B.Saturation_o[trueCount];
    }

    // Saturate: '<Root>/Saturation' incorporates:
    //   MATLAB Function: '<Root>/Control Allocator '

    if (Hardware_controller_B.d > Hardware_controller_P.Saturation_UpperSat_mj)
    {
      Hardware_controller_B.d = Hardware_controller_P.Saturation_UpperSat_mj;
    } else if (Hardware_controller_B.d <
               Hardware_controller_P.Saturation_LowerSat_h) {
      Hardware_controller_B.d = Hardware_controller_P.Saturation_LowerSat_h;
    }

    // Sqrt: '<Root>/Sqrt' incorporates:
    //   MATLAB Function: '<Root>/Control Allocator '
    //   Saturate: '<Root>/Saturation'

    Hardware_controller_B.Sqrt[i] = rt_sqrt_Ud_Yf_Id_snf(Hardware_controller_B.d);
  }

  // MATLAB Function: '<Root>/AO_Normalised' incorporates:
  //   Sqrt: '<Root>/Sqrt'

  for (i = 0; i < 6; i++) {
    u0 = Hardware_controller_B.Sqrt[i] / 17320.0F;
    if (!(u0 >= 0.0F)) {
      u0 = 0.0F;
    }

    if (u0 <= 1.0F) {
      Hardware_controller_B.Saturation_o[i] = u0;
    } else {
      Hardware_controller_B.Saturation_o[i] = 1.0;
    }
  }

  // End of MATLAB Function: '<Root>/AO_Normalised'

  // MATLABSystem: '<S24>/SourceBlock'
  rEQ0 = uORB_read_step(Hardware_controller_DW.obj_a.orbMetadataObj,
                        &Hardware_controller_DW.obj_a.eventStructObj,
                        &Hardware_controller_B.r3, false, 1.0);

  // Outputs for Enabled SubSystem: '<S24>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S25>/Enable'

  // Start for MATLABSystem: '<S24>/SourceBlock'
  if (rEQ0) {
    // SignalConversion generated from: '<S25>/In1'
    Hardware_controller_B.In1_g = Hardware_controller_B.r3;
    srUpdateBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_k);
  }

  // End of Outputs for SubSystem: '<S24>/Enabled Subsystem'

  // Sum: '<S20>/Subtract3' incorporates:
  //   DataTypeConversion: '<S9>/Data Type Conversion9'
  //   Sum: '<S23>/Add'
  //   UnitDelay: '<S23>/Unit Delay'

  Hardware_controller_DW.UnitDelay_DSTATE_m[0] -=
    Hardware_controller_B.In1_g.xyz[0];
  Hardware_controller_DW.UnitDelay_DSTATE_m[1] -=
    Hardware_controller_B.In1_g.xyz[1];
  Hardware_controller_DW.UnitDelay_DSTATE_m[2] -=
    Hardware_controller_B.In1_g.xyz[2];

  // DataTypeConversion: '<Root>/Data Type Conversion'
  Hardware_controller_B.DataTypeConversion = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[0]);

  // DataTypeConversion: '<Root>/Data Type Conversion1'
  Hardware_controller_B.DataTypeConversion1 = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[1]);

  // DataTypeConversion: '<Root>/Data Type Conversion2'
  Hardware_controller_B.DataTypeConversion2 = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[2]);

  // DataTypeConversion: '<Root>/Data Type Conversion3'
  Hardware_controller_B.DataTypeConversion3 = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[3]);

  // DataTypeConversion: '<Root>/Data Type Conversion4'
  Hardware_controller_B.DataTypeConversion4 = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[4]);

  // DataTypeConversion: '<Root>/Data Type Conversion5'
  Hardware_controller_B.DataTypeConversion5 = static_cast<real32_T>
    (Hardware_controller_B.Saturation_o[5]);

  // MATLABSystem: '<Root>/PX4 Actuator Write' incorporates:
  //   Constant: '<Root>/ARM Value'

  for (i = 0; i < 12; i++) {
    Hardware_controller_B.motorValues[i] = (rtNaNF);
  }

  for (i = 0; i < 8; i++) {
    Hardware_controller_B.servoValues[i] = (rtNaNF);
  }

  Hardware_controller_B.motorValues[0] =
    Hardware_controller_B.DataTypeConversion;
  Hardware_controller_B.motorValues[1] =
    Hardware_controller_B.DataTypeConversion1;
  Hardware_controller_B.motorValues[2] =
    Hardware_controller_B.DataTypeConversion2;
  Hardware_controller_B.motorValues[3] =
    Hardware_controller_B.DataTypeConversion3;
  Hardware_controller_B.motorValues[4] =
    Hardware_controller_B.DataTypeConversion4;
  Hardware_controller_B.motorValues[5] =
    Hardware_controller_B.DataTypeConversion5;
  MW_actuators_set(Hardware_controller_P.ARMValue_Value,
                   &Hardware_controller_B.motorValues[0],
                   &Hardware_controller_B.servoValues[0]);

  // End of MATLABSystem: '<Root>/PX4 Actuator Write'
  // MATLABSystem: '<S26>/SourceBlock'
  rEQ0 = uORB_read_step(Hardware_controller_DW.obj_p.orbMetadataObj,
                        &Hardware_controller_DW.obj_p.eventStructObj,
                        &Hardware_controller_B.r1, false, 1.0);

  // Outputs for Enabled SubSystem: '<S26>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S28>/Enable'

  // Start for MATLABSystem: '<S26>/SourceBlock'
  if (rEQ0) {
    // SignalConversion generated from: '<S28>/In1'
    Hardware_controller_B.In1_k = Hardware_controller_B.r1;
    srUpdateBC(Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_o);
  }

  // End of Outputs for SubSystem: '<S26>/Enabled Subsystem'

  // RateTransition generated from: '<S10>/Data Type Conversion6'
  Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[0] =
    Hardware_controller_B.In1_k.q[0];
  Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[1] =
    Hardware_controller_B.In1_k.q[1];
  Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[2] =
    Hardware_controller_B.In1_k.q[2];
  Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[3] =
    Hardware_controller_B.In1_k.q[3];

  // Update for UnitDelay: '<S14>/Unit Delay' incorporates:
  //   DataTypeConversion: '<S11>/Data Type Conversion8'

  Hardware_controller_DW.UnitDelay_DSTATE_n[0] = Hardware_controller_B.In1_f.x;
  Hardware_controller_DW.UnitDelay_DSTATE_n[1] = Hardware_controller_B.In1_f.y;
  Hardware_controller_DW.UnitDelay_DSTATE_n[2] = Hardware_controller_B.In1_f.z;

  // Update absolute time
  // The "clockTick1" counts the number of times the code of this task has
  //  been executed. The resolution of this integer timer is 0.01, which is the step size
  //  of the task. Size of "clockTick1" ensures timer will not overflow during the
  //  application lifespan selected.

  Hardware_controller_M->Timing.clockTick1++;
}

// Use this function only if you need to maintain compatibility with an existing static main program.
void Hardware_controller_step(int_T tid)
{
  switch (tid) {
   case 0 :
    Hardware_controller_step0();
    break;

   case 1 :
    Hardware_controller_step1();
    break;

   default :
    // do nothing
    break;
  }
}

// Model initialize function
void Hardware_controller_initialize(void)
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));
  rtmSetTFinal(Hardware_controller_M, -1);
  Hardware_controller_M->Timing.stepSize0 = 0.002;

  // External mode info
  Hardware_controller_M->Sizes.checksums[0] = (1246300914U);
  Hardware_controller_M->Sizes.checksums[1] = (1970681042U);
  Hardware_controller_M->Sizes.checksums[2] = (3933588836U);
  Hardware_controller_M->Sizes.checksums[3] = (2611022804U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[38];
    Hardware_controller_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = &rtAlwaysEnabled;
    systemRan[2] = &rtAlwaysEnabled;
    systemRan[3] = &rtAlwaysEnabled;
    systemRan[4] = &rtAlwaysEnabled;
    systemRan[5] = &rtAlwaysEnabled;
    systemRan[6] = &rtAlwaysEnabled;
    systemRan[7] = &rtAlwaysEnabled;
    systemRan[8] = &rtAlwaysEnabled;
    systemRan[9] = &rtAlwaysEnabled;
    systemRan[10] = &rtAlwaysEnabled;
    systemRan[11] = &rtAlwaysEnabled;
    systemRan[12] = (sysRanDType *)
      &Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_k;
    systemRan[13] = &rtAlwaysEnabled;
    systemRan[14] = (sysRanDType *)
      &Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_o;
    systemRan[15] = &rtAlwaysEnabled;
    systemRan[16] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem_SubsysRanBC;
    systemRan[17] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem1_SubsysRanBC;
    systemRan[18] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem2_SubsysRanBC;
    systemRan[19] = (sysRanDType *)
      &Hardware_controller_DW.AxisRotDefault_SubsysRanBC;
    systemRan[20] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem_SubsysRanBC_c;
    systemRan[21] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem1_SubsysRanB_i;
    systemRan[22] = (sysRanDType *)
      &Hardware_controller_DW.IfActionSubsystem2_SubsysRanB_n;
    systemRan[23] = (sysRanDType *)
      &Hardware_controller_DW.AxisRotZeroR3_SubsysRanBC;
    systemRan[24] = (sysRanDType *)&Hardware_controller_DW.Error_SubsysRanBC;
    systemRan[25] = (sysRanDType *)&Hardware_controller_DW.None_SubsysRanBC;
    systemRan[26] = (sysRanDType *)&Hardware_controller_DW.Warning_SubsysRanBC;
    systemRan[27] = (sysRanDType *)
      &Hardware_controller_DW.ElseIfNotOrthogonal_SubsysRanBC;
    systemRan[28] = (sysRanDType *)
      &Hardware_controller_DW.ElseNoAction_SubsysRanBC;
    systemRan[29] = (sysRanDType *)&Hardware_controller_DW.Error_SubsysRanBC_l;
    systemRan[30] = (sysRanDType *)&Hardware_controller_DW.None_SubsysRanBC_l;
    systemRan[31] = (sysRanDType *)&Hardware_controller_DW.Warning_SubsysRanBC_l;
    systemRan[32] = (sysRanDType *)
      &Hardware_controller_DW.IfNotProper_SubsysRanBC;
    systemRan[33] = (sysRanDType *)
      &Hardware_controller_DW.IfWarningError_SubsysRanBC;
    systemRan[34] = (sysRanDType *)
      &Hardware_controller_DW.EnabledSubsystem_SubsysRanBC_j;
    systemRan[35] = &rtAlwaysEnabled;
    systemRan[36] = (sysRanDType *)
      &Hardware_controller_DW.EnabledSubsystem_SubsysRanBC;
    systemRan[37] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr(Hardware_controller_M->extModeInfo,
      &Hardware_controller_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(Hardware_controller_M->extModeInfo,
                        Hardware_controller_M->Sizes.checksums);
    rteiSetTPtr(Hardware_controller_M->extModeInfo, rtmGetTPtr
                (Hardware_controller_M));
  }

  // block I/O
  (void) memset((static_cast<void *>(&Hardware_controller_B)), 0,
                sizeof(B_Hardware_controller_T));

  // states (dwork)
  (void) memset(static_cast<void *>(&Hardware_controller_DW), 0,
                sizeof(DW_Hardware_controller_T));

  {
    int32_T i;

    // Start for RateTransition generated from: '<S10>/Data Type Conversion6'
    Hardware_controller_B.q[0] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_B.q[1] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_B.q[2] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_B.q[3] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;

    // InitializeConditions for RateTransition generated from: '<S10>/Data Type Conversion6' 
    Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[0] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[1] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[2] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;
    Hardware_controller_DW.TmpRTBAtDataTypeConversion6Inpo[3] =
      Hardware_controller_P.TmpRTBAtDataTypeConversion6Inpo;

    // InitializeConditions for UnitDelay: '<S22>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE[0] =
      Hardware_controller_P.UnitDelay_InitialCondition;

    // InitializeConditions for UnitDelay: '<S23>/Unit Delay' incorporates:
    //   Sum: '<S23>/Add'

    Hardware_controller_DW.UnitDelay_DSTATE_m[0] =
      Hardware_controller_P.UnitDelay_InitialCondition_j;

    // InitializeConditions for UnitDelay: '<S14>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE_n[0] =
      Hardware_controller_P.UnitDelay_InitialCondition_n;

    // InitializeConditions for UnitDelay: '<S22>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE[1] =
      Hardware_controller_P.UnitDelay_InitialCondition;

    // InitializeConditions for UnitDelay: '<S23>/Unit Delay' incorporates:
    //   Sum: '<S23>/Add'

    Hardware_controller_DW.UnitDelay_DSTATE_m[1] =
      Hardware_controller_P.UnitDelay_InitialCondition_j;

    // InitializeConditions for UnitDelay: '<S14>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE_n[1] =
      Hardware_controller_P.UnitDelay_InitialCondition_n;

    // InitializeConditions for UnitDelay: '<S22>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE[2] =
      Hardware_controller_P.UnitDelay_InitialCondition;

    // InitializeConditions for UnitDelay: '<S23>/Unit Delay' incorporates:
    //   Sum: '<S23>/Add'

    Hardware_controller_DW.UnitDelay_DSTATE_m[2] =
      Hardware_controller_P.UnitDelay_InitialCondition_j;

    // InitializeConditions for UnitDelay: '<S14>/Unit Delay'
    Hardware_controller_DW.UnitDelay_DSTATE_n[2] =
      Hardware_controller_P.UnitDelay_InitialCondition_n;

    // SystemInitialize for Enabled SubSystem: '<S24>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S25>/In1' incorporates:
    //   Outport: '<S25>/Out1'

    Hardware_controller_B.In1_g = Hardware_controller_P.Out1_Y0_b;

    // End of SystemInitialize for SubSystem: '<S24>/Enabled Subsystem'

    // SystemInitialize for Enabled SubSystem: '<S26>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S28>/In1' incorporates:
    //   Outport: '<S28>/Out1'

    Hardware_controller_B.In1_k = Hardware_controller_P.Out1_Y0_j;

    // End of SystemInitialize for SubSystem: '<S26>/Enabled Subsystem'

    // SystemInitialize for Enabled SubSystem: '<S72>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S73>/In1' incorporates:
    //   Outport: '<S73>/Out1'

    Hardware_controller_B.In1_f = Hardware_controller_P.Out1_Y0_c;

    // End of SystemInitialize for SubSystem: '<S72>/Enabled Subsystem'

    // SystemInitialize for Enabled SubSystem: '<S74>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S75>/In1' incorporates:
    //   Outport: '<S75>/Out1'

    Hardware_controller_B.In1 = Hardware_controller_P.Out1_Y0;

    // End of SystemInitialize for SubSystem: '<S74>/Enabled Subsystem'

    // Start for MATLABSystem: '<S74>/SourceBlock'
    Hardware_controller_DW.obj_d.matlabCodegenIsDeleted = false;
    Hardware_controller_DW.obj_d.isInitialized = 1;
    Hardware_controller_DW.obj_d.orbMetadataObj = ORB_ID(vehicle_local_position);
    uORB_read_initialize(Hardware_controller_DW.obj_d.orbMetadataObj,
                         &Hardware_controller_DW.obj_d.eventStructObj);
    Hardware_controller_DW.obj_d.isSetupComplete = true;

    // Start for MATLABSystem: '<S72>/SourceBlock'
    Hardware_controller_DW.obj_l.matlabCodegenIsDeleted = false;
    Hardware_controller_DW.obj_l.isInitialized = 1;
    Hardware_controller_DW.obj_l.orbMetadataObj = ORB_ID(sensor_gyro);
    uORB_read_initialize(Hardware_controller_DW.obj_l.orbMetadataObj,
                         &Hardware_controller_DW.obj_l.eventStructObj);
    Hardware_controller_DW.obj_l.isSetupComplete = true;

    // Start for MATLABSystem: '<S24>/SourceBlock'
    Hardware_controller_DW.obj_a.matlabCodegenIsDeleted = false;
    Hardware_controller_DW.obj_a.isInitialized = 1;
    Hardware_controller_DW.obj_a.orbMetadataObj = ORB_ID(vehicle_acceleration);
    uORB_read_initialize(Hardware_controller_DW.obj_a.orbMetadataObj,
                         &Hardware_controller_DW.obj_a.eventStructObj);
    Hardware_controller_DW.obj_a.isSetupComplete = true;

    // Start for MATLABSystem: '<Root>/PX4 Actuator Write'
    for (i = 0; i < 12; i++) {
      Hardware_controller_DW.obj.ValidMotorIdx[i] = false;
    }

    for (i = 0; i < 8; i++) {
      Hardware_controller_DW.obj.ValidServoIdx[i] = false;
    }

    Hardware_controller_DW.obj.matlabCodegenIsDeleted = false;
    Hardware_controller_DW.obj.isSetupComplete = false;
    Hardware_controller_DW.obj.isInitialized = 1;
    Hardware_PX4Actuators_setupImpl(&Hardware_controller_DW.obj);
    Hardware_controller_DW.obj.isSetupComplete = true;

    // End of Start for MATLABSystem: '<Root>/PX4 Actuator Write'

    // Start for MATLABSystem: '<S26>/SourceBlock'
    Hardware_controller_DW.obj_p.matlabCodegenIsDeleted = false;
    Hardware_controller_DW.obj_p.isInitialized = 1;
    Hardware_controller_DW.obj_p.orbMetadataObj = ORB_ID(vehicle_attitude);
    uORB_read_initialize(Hardware_controller_DW.obj_p.orbMetadataObj,
                         &Hardware_controller_DW.obj_p.eventStructObj);
    Hardware_controller_DW.obj_p.isSetupComplete = true;
  }
}

// Model terminate function
void Hardware_controller_terminate(void)
{
  int32_T i;
  real32_T servoValues[8];

  // Terminate for MATLABSystem: '<S74>/SourceBlock'
  if (!Hardware_controller_DW.obj_d.matlabCodegenIsDeleted) {
    Hardware_controller_DW.obj_d.matlabCodegenIsDeleted = true;
    if ((Hardware_controller_DW.obj_d.isInitialized == 1) &&
        Hardware_controller_DW.obj_d.isSetupComplete) {
      uORB_read_terminate(&Hardware_controller_DW.obj_d.eventStructObj);
    }
  }

  // End of Terminate for MATLABSystem: '<S74>/SourceBlock'

  // Terminate for MATLABSystem: '<S72>/SourceBlock'
  if (!Hardware_controller_DW.obj_l.matlabCodegenIsDeleted) {
    Hardware_controller_DW.obj_l.matlabCodegenIsDeleted = true;
    if ((Hardware_controller_DW.obj_l.isInitialized == 1) &&
        Hardware_controller_DW.obj_l.isSetupComplete) {
      uORB_read_terminate(&Hardware_controller_DW.obj_l.eventStructObj);
    }
  }

  // End of Terminate for MATLABSystem: '<S72>/SourceBlock'

  // Terminate for MATLABSystem: '<S24>/SourceBlock'
  if (!Hardware_controller_DW.obj_a.matlabCodegenIsDeleted) {
    Hardware_controller_DW.obj_a.matlabCodegenIsDeleted = true;
    if ((Hardware_controller_DW.obj_a.isInitialized == 1) &&
        Hardware_controller_DW.obj_a.isSetupComplete) {
      uORB_read_terminate(&Hardware_controller_DW.obj_a.eventStructObj);
    }
  }

  // End of Terminate for MATLABSystem: '<S24>/SourceBlock'
  // Terminate for MATLABSystem: '<Root>/PX4 Actuator Write'
  if (!Hardware_controller_DW.obj.matlabCodegenIsDeleted) {
    Hardware_controller_DW.obj.matlabCodegenIsDeleted = true;
    if ((Hardware_controller_DW.obj.isInitialized == 1) &&
        Hardware_controller_DW.obj.isSetupComplete) {
      for (i = 0; i < 12; i++) {
        Hardware_controller_B.motorValues_c[i] = (rtNaNF);
      }

      for (i = 0; i < 8; i++) {
        servoValues[i] = (rtNaNF);
      }

      for (i = 0; i < 12; i++) {
        if (Hardware_controller_DW.obj.ValidMotorIdx[i]) {
          Hardware_controller_B.motorValues_c[i] = 0.0F;
        }
      }

      for (i = 0; i < 8; i++) {
        if (Hardware_controller_DW.obj.ValidServoIdx[i]) {
          servoValues[i] = 0.0F;
        }
      }

      MW_actuators_set(false, &Hardware_controller_B.motorValues_c[0],
                       &servoValues[0]);
      MW_actuators_terminate();
    }
  }

  // End of Terminate for MATLABSystem: '<Root>/PX4 Actuator Write'
  // Terminate for MATLABSystem: '<S26>/SourceBlock'
  if (!Hardware_controller_DW.obj_p.matlabCodegenIsDeleted) {
    Hardware_controller_DW.obj_p.matlabCodegenIsDeleted = true;
    if ((Hardware_controller_DW.obj_p.isInitialized == 1) &&
        Hardware_controller_DW.obj_p.isSetupComplete) {
      uORB_read_terminate(&Hardware_controller_DW.obj_p.eventStructObj);
    }
  }

  // End of Terminate for MATLABSystem: '<S26>/SourceBlock'
}

//
// File trailer for generated code.
//
// [EOF]
//
