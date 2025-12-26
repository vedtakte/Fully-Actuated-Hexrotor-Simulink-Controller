//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Hardware_controller.h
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
#ifndef Hardware_controller_h_
#define Hardware_controller_h_
#include <poll.h>
#include <uORB/uORB.h>
#include "rtwtypes.h"
#include "rtw_extmode.h"
#include "sysran_types.h"
#include "MW_PX4_Actuators.h"
#include "MW_uORB_Read.h"
#include "Hardware_controller_types.h"
#include <uORB/topics/vehicle_local_position.h>
#include <uORB/topics/vehicle_attitude.h>
#include <uORB/topics/sensor_gyro.h>
#include <uORB/topics/vehicle_acceleration.h>

extern "C"
{

#include "rt_nonfinite.h"

}

extern "C"
{

#include "rtGetNaN.h"

}

#include <string.h>
#include <stddef.h>

// Macros for accessing real-time model data structure
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetRTWExtModeInfo
#define rtmGetRTWExtModeInfo(rtm)      ((rtm)->extModeInfo)
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   ((rtm)->Timing.taskTime0)
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                (&(rtm)->Timing.taskTime0)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

// Block signals (default storage)
struct B_Hardware_controller_T {
  real_T a[36];
  px4_Bus_vehicle_local_position In1;  // '<S75>/In1'
  px4_Bus_vehicle_local_position r;
  real_T rtb_Saturation_o_tmp[9];
  real_T VectorConcatenate[9];         // '<S67>/Vector Concatenate'
  real_T rtb_VectorConcatenate_m[9];
  px4_Bus_vehicle_attitude In1_k;      // '<S28>/In1'
  px4_Bus_vehicle_attitude r1;
  real32_T motorValues[12];
  real32_T motorValues_c[12];
  px4_Bus_sensor_gyro In1_f;           // '<S73>/In1'
  px4_Bus_sensor_gyro r2;
  real_T Saturation_o[6];              // '<Root>/Saturation'
  real32_T servoValues[8];
  px4_Bus_vehicle_acceleration In1_g;  // '<S25>/In1'
  px4_Bus_vehicle_acceleration r3;
  real_T Reshape4[3];                  // '<S10>/Reshape4'
  real_T Reshape[3];                   // '<S12>/Reshape'
  real_T y[3];
  real_T r_vec[3];
  real_T z_axis[3];
  real_T x_c[3];
  real_T varargin_1_data[3];
  real_T Subtract[3];                  // '<S20>/Subtract'
  real_T DataTypeConversion10[3];      // '<S12>/Data Type Conversion10'
  real_T rpy_des_a[3];
  real_T dv[3];
  real_T dv1[3];
  real32_T Sqrt[6];                    // '<Root>/Sqrt'
  real32_T q[4];
  int8_T rtb_Sqrt_tmp[9];
  boolean_T Compare[9];                // '<S55>/Compare'
  real_T c;
  real_T d;
  real_T rtb_Saturation_o_tmp_k;
  real_T rtb_Saturation_o_tmp_c;
  real_T rtb_Sqrt_tmp_b;
  real_T rtb_Subtract_p;
  real_T Product3_m;                   // '<S68>/Product3'
  real_T Product2_d3;                  // '<S68>/Product2'
  real_T Product1_c;                   // '<S68>/Product1'
  real_T Product_m;                    // '<S68>/Product'
  real_T rtb_VectorConcatenate_tmp;
  real_T rtb_VectorConcatenate_tmp_c;
  real_T rtb_VectorConcatenate_tmp_f;
  real32_T DataTypeConversion;         // '<Root>/Data Type Conversion'
  real32_T DataTypeConversion1;        // '<Root>/Data Type Conversion1'
  real32_T DataTypeConversion2;        // '<Root>/Data Type Conversion2'
  real32_T DataTypeConversion3;        // '<Root>/Data Type Conversion3'
  real32_T DataTypeConversion4;        // '<Root>/Data Type Conversion4'
  real32_T DataTypeConversion5;        // '<Root>/Data Type Conversion5'
};

// Block states (default storage) for system '<Root>'
struct DW_Hardware_controller_T {
  px4_internal_block_PX4Actuato_T obj; // '<Root>/PX4 Actuator Write'
  px4_internal_block_Subscriber_T obj_d;// '<S74>/SourceBlock'
  px4_internal_block_Subscriber_T obj_l;// '<S72>/SourceBlock'
  px4_internal_block_Subscriber_T obj_p;// '<S26>/SourceBlock'
  px4_internal_block_Subscriber_T obj_a;// '<S24>/SourceBlock'
  real_T UnitDelay_DSTATE[3];          // '<S22>/Unit Delay'
  real_T UnitDelay_DSTATE_m[3];        // '<S23>/Unit Delay'
  real_T UnitDelay_DSTATE_n[3];        // '<S14>/Unit Delay'
  real_T RateTransition_Buffer[3];     // '<S10>/Rate Transition'
  struct {
    void *LoggedData;
  } Scope_PWORK;                       // '<Root>/Scope'

  struct {
    void *LoggedData;
  } Scope1_PWORK;                      // '<Root>/Scope1'

  struct {
    void *LoggedData[6];
  } Scope2_PWORK;                      // '<Root>/Scope2'

  real32_T TmpRTBAtDataTypeConversion6Inpo[4];// synthesized block
  int8_T EnabledSubsystem_SubsysRanBC; // '<S74>/Enabled Subsystem'
  int8_T EnabledSubsystem_SubsysRanBC_j;// '<S72>/Enabled Subsystem'
  int8_T IfWarningError_SubsysRanBC;   // '<S34>/If Warning//Error'
  int8_T ElseNoAction_SubsysRanBC;     // '<S43>/Else No Action'
  int8_T ElseIfNotOrthogonal_SubsysRanBC;// '<S43>/Else If Not Orthogonal'
  int8_T None_SubsysRanBC;             // '<S44>/None'
  int8_T Error_SubsysRanBC;            // '<S44>/Error'
  int8_T Warning_SubsysRanBC;          // '<S44>/Warning'
  int8_T IfNotProper_SubsysRanBC;      // '<S43>/If Not Proper'
  int8_T None_SubsysRanBC_l;           // '<S46>/None'
  int8_T Error_SubsysRanBC_l;          // '<S46>/Error'
  int8_T Warning_SubsysRanBC_l;        // '<S46>/Warning'
  int8_T AxisRotDefault_SubsysRanBC;   // '<S29>/AxisRotDefault'
  int8_T IfActionSubsystem2_SubsysRanBC;// '<S35>/If Action Subsystem2'
  int8_T IfActionSubsystem1_SubsysRanBC;// '<S35>/If Action Subsystem1'
  int8_T IfActionSubsystem_SubsysRanBC;// '<S35>/If Action Subsystem'
  int8_T AxisRotZeroR3_SubsysRanBC;    // '<S29>/AxisRotZeroR3'
  int8_T IfActionSubsystem2_SubsysRanB_n;// '<S39>/If Action Subsystem2'
  int8_T IfActionSubsystem1_SubsysRanB_i;// '<S39>/If Action Subsystem1'
  int8_T IfActionSubsystem_SubsysRanBC_c;// '<S39>/If Action Subsystem'
  int8_T EnabledSubsystem_SubsysRanBC_o;// '<S26>/Enabled Subsystem'
  int8_T EnabledSubsystem_SubsysRanBC_k;// '<S24>/Enabled Subsystem'
};

// Parameters (default storage)
struct P_Hardware_controller_T_ {
  real_T DirectionCosineMatrixtoRotation;
                              // Mask Parameter: DirectionCosineMatrixtoRotation
                                 //  Referenced by:
                                 //    '<S55>/Constant'
                                 //    '<S57>/Constant'

  uint8_T DirectionCosineMatrixtoRotati_f;
                              // Mask Parameter: DirectionCosineMatrixtoRotati_f
                                 //  Referenced by:
                                 //    '<S34>/Constant'
                                 //    '<S44>/Constant'
                                 //    '<S46>/Constant'

  px4_Bus_vehicle_local_position Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S75>/Out1'

  px4_Bus_vehicle_local_position Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S74>/Constant'

  px4_Bus_vehicle_attitude Out1_Y0_j;  // Computed Parameter: Out1_Y0_j
                                          //  Referenced by: '<S28>/Out1'

  px4_Bus_vehicle_attitude Constant_Value_d;// Computed Parameter: Constant_Value_d
                                               //  Referenced by: '<S26>/Constant'

  px4_Bus_sensor_gyro Out1_Y0_c;       // Computed Parameter: Out1_Y0_c
                                          //  Referenced by: '<S73>/Out1'

  px4_Bus_sensor_gyro Constant_Value_i;// Computed Parameter: Constant_Value_i
                                          //  Referenced by: '<S72>/Constant'

  px4_Bus_vehicle_acceleration Out1_Y0_b;// Computed Parameter: Out1_Y0_b
                                            //  Referenced by: '<S25>/Out1'

  px4_Bus_vehicle_acceleration Constant_Value_c;// Computed Parameter: Constant_Value_c
                                                   //  Referenced by: '<S24>/Constant'

  real_T Constant_Value_o;             // Expression: 1
                                          //  Referenced by: '<S40>/Constant'

  real_T Constant_Value_m;             // Expression: 1
                                          //  Referenced by: '<S41>/Constant'

  real_T Constant_Value_j;             // Expression: 1
                                          //  Referenced by: '<S36>/Constant'

  real_T Constant_Value_h;             // Expression: 1
                                          //  Referenced by: '<S37>/Constant'

  real_T Constant1_Value;              // Expression: 0
                                          //  Referenced by: '<S46>/Constant1'

  real_T Constant1_Value_j;            // Expression: 0
                                          //  Referenced by: '<S44>/Constant1'

  real_T Bias1_Bias[9];                // Expression: -eye(3)
                                          //  Referenced by: '<S47>/Bias1'

  real_T Bias_Bias;                    // Expression: -1
                                          //  Referenced by: '<S48>/Bias'

  real_T Gain_Gain;                    // Expression: 2
                                          //  Referenced by: '<S61>/Gain'

  real_T Gain_Gain_l;                  // Expression: 2
                                          //  Referenced by: '<S64>/Gain'

  real_T Gain_Gain_n;                  // Expression: 2
                                          //  Referenced by: '<S59>/Gain'

  real_T Gain_Gain_c;                  // Expression: 2
                                          //  Referenced by: '<S65>/Gain'

  real_T Gain_Gain_h;                  // Expression: 2
                                          //  Referenced by: '<S60>/Gain'

  real_T Gain_Gain_o;                  // Expression: 2
                                          //  Referenced by: '<S63>/Gain'

  real_T Gain1_Gain[3];                // Expression: [1 1 -1]
                                          //  Referenced by: '<S33>/Gain1'

  real_T Gain2_Gain[2];                // Expression: [1 1]
                                          //  Referenced by: '<S33>/Gain2'

  real_T Gain3_Gain[2];                // Expression: [-1 1]
                                          //  Referenced by: '<S33>/Gain3'

  real_T Constant2_Value[3];           // Expression: [0; 0; -1];
                                          //  Referenced by: '<S5>/Constant2'

  real_T Kp_Gain[3];                   // Expression: [0; 0; 4];
                                          //  Referenced by: '<S22>/Kp'

  real_T UnitDelay_InitialCondition;   // Expression: 0
                                          //  Referenced by: '<S22>/Unit Delay'

  real_T Kd_Gain[3];                   // Expression: [0; 0; 0];
                                          //  Referenced by: '<S22>/Kd'

  real_T Kp_Gain_e;                    // Expression: 25
                                          //  Referenced by: '<S23>/Kp'

  real_T UnitDelay_InitialCondition_j; // Expression: 0
                                          //  Referenced by: '<S23>/Unit Delay'

  real_T Kd_Gain_f;                    // Expression: 0.07
                                          //  Referenced by: '<S23>/Kd'

  real_T Saturation_UpperSat[3];       // Expression: [1; 1; 6];
                                          //  Referenced by: '<S20>/Saturation'

  real_T Saturation_LowerSat[3];       // Expression: -[1; 1; 6];
                                          //  Referenced by: '<S20>/Saturation'

  real_T UnitDelay_InitialCondition_n; // Expression: 0
                                          //  Referenced by: '<S14>/Unit Delay'

  real_T Constant_Value_k;             // Expression: 0
                                          //  Referenced by: '<S2>/Constant'

  real_T Constant1_Value_f;            // Expression: 0
                                          //  Referenced by: '<S2>/Constant1'

  real_T uforzerotilt1forfixedtilt_Value;// Expression: 0
                                            //  Referenced by: '<S13>/0 for zero tilt 1 for fixed tilt'

  real_T psi_des_Value;                // Expression: 0
                                          //  Referenced by: '<Root>/psi_des'

  real_T lamda_sp_Value;               // Expression: -0.1
                                          //  Referenced by: '<S13>/lamda_sp'

  real_T kappa_sp_Value;               // Expression: 1
                                          //  Referenced by: '<S13>/kappa_sp'

  real_T Switchbetweenzerotiltandfixedti;// Expression: 0
                                            //  Referenced by: '<S13>/Switch between zero tilt and  fixed tilt'

  real_T Kp_Gain_h;                    // Expression: 0.7
                                          //  Referenced by: '<S18>/Kp'

  real_T Kd_Gain_j;                    // Expression: 0.88
                                          //  Referenced by: '<S18>/Kd'

  real_T Saturation_UpperSat_m;        // Expression: 8
                                          //  Referenced by: '<S14>/Saturation'

  real_T Saturation_LowerSat_e;        // Expression: -8
                                          //  Referenced by: '<S14>/Saturation'

  real_T Saturation_UpperSat_mj;       // Expression: 3e8
                                          //  Referenced by: '<Root>/Saturation'

  real_T Saturation_LowerSat_h;        // Expression: 0
                                          //  Referenced by: '<Root>/Saturation'

  real32_T TmpRTBAtDataTypeConversion6Inpo;
                          // Computed Parameter: TmpRTBAtDataTypeConversion6Inpo
                             //  Referenced by:

  boolean_T Assertion_Enabled;         // Computed Parameter: Assertion_Enabled
                                          //  Referenced by: '<S54>/Assertion'

  boolean_T Assertion_Enabled_p;      // Computed Parameter: Assertion_Enabled_p
                                         //  Referenced by: '<S52>/Assertion'

  boolean_T Assertion_Enabled_i;      // Computed Parameter: Assertion_Enabled_i
                                         //  Referenced by: '<S51>/Assertion'

  boolean_T Assertion_Enabled_o;      // Computed Parameter: Assertion_Enabled_o
                                         //  Referenced by: '<S49>/Assertion'

  boolean_T ARMValue_Value;            // Computed Parameter: ARMValue_Value
                                          //  Referenced by: '<Root>/ARM Value'

};

// Real-time Model Data Structure
struct tag_RTM_Hardware_controller_T {
  const char_T *errorStatus;
  RTWExtModeInfo *extModeInfo;

  //
  //  Sizes:
  //  The following substructure contains sizes information
  //  for many of the model attributes such as inputs, outputs,
  //  dwork, sample times, etc.

  struct {
    uint32_T checksums[4];
  } Sizes;

  //
  //  SpecialInfo:
  //  The following substructure contains special information
  //  related to other components that are dependent on RTW.

  struct {
    const void *mappingInfo;
  } SpecialInfo;

  //
  //  Timing:
  //  The following substructure contains information regarding
  //  the timing information for the model.

  struct {
    time_T taskTime0;
    uint32_T clockTick0;
    time_T stepSize0;
    uint32_T clockTick1;
    struct {
      uint8_T TID[2];
    } TaskCounters;

    struct {
      boolean_T TID0_1;
    } RateInteraction;

    time_T tFinal;
    boolean_T stopRequestedFlag;
  } Timing;
};

// Block parameters (default storage)
#ifdef __cplusplus

extern "C"
{

#endif

  extern P_Hardware_controller_T Hardware_controller_P;

#ifdef __cplusplus

}

#endif

// Block signals (default storage)
#ifdef __cplusplus

extern "C"
{

#endif

  extern struct B_Hardware_controller_T Hardware_controller_B;

#ifdef __cplusplus

}

#endif

// Block states (default storage)
extern struct DW_Hardware_controller_T Hardware_controller_DW;

// External function called from main
#ifdef __cplusplus

extern "C"
{

#endif

  extern void Hardware_controller_SetEventsForThisBaseStep(boolean_T *eventFlags);

#ifdef __cplusplus

}

#endif

#ifdef __cplusplus

extern "C"
{

#endif

  // Model entry point functions
  extern void Hardware_controller_initialize(void);
  extern void Hardware_controller_step0(void);// Sample time: [0.002s, 0.0s]
  extern void Hardware_controller_step1(void);// Sample time: [0.01s, 0.0s]
  extern void Hardware_controller_step(int_T tid);
  extern void Hardware_controller_terminate(void);

#ifdef __cplusplus

}

#endif

// Real-time Model object
#ifdef __cplusplus

extern "C"
{

#endif

  extern RT_MODEL_Hardware_controller_T *const Hardware_controller_M;

#ifdef __cplusplus

}

#endif

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S24>/NOT' : Unused code path elimination
//  Block '<S26>/NOT' : Unused code path elimination
//  Block '<S72>/NOT' : Unused code path elimination
//  Block '<S74>/NOT' : Unused code path elimination
//  Block '<Root>/Data Type Conversion7' : Eliminate redundant data type conversion
//  Block '<S5>/Reshape2' : Reshape block reduction
//  Block '<S9>/Reshape3' : Reshape block reduction
//  Block '<S33>/Reshape' : Reshape block reduction
//  Block '<S33>/Reshape1' : Reshape block reduction
//  Block '<S33>/Reshape2' : Reshape block reduction
//  Block '<S47>/Reshape' : Reshape block reduction
//  Block '<S56>/Reshape' : Reshape block reduction
//  Block '<S67>/Reshape (9) to [3x3] column-major' : Reshape block reduction
//  Block '<S10>/Signal Conversion1' : Eliminate redundant signal conversion block
//  Block '<S10>/Signal Conversion2' : Eliminate redundant signal conversion block
//  Block '<S10>/Signal Conversion3' : Eliminate redundant signal conversion block
//  Block '<S11>/Reshape7' : Reshape block reduction
//  Block '<S12>/Reshape1' : Reshape block reduction


//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'Hardware_controller'
//  '<S1>'   : 'Hardware_controller/AO_Normalised'
//  '<S2>'   : 'Hardware_controller/Attitude controller'
//  '<S3>'   : 'Hardware_controller/Control Allocator '
//  '<S4>'   : 'Hardware_controller/DCM'
//  '<S5>'   : 'Hardware_controller/Des_pos(trajectory)'
//  '<S6>'   : 'Hardware_controller/Force Moment Calculator'
//  '<S7>'   : 'Hardware_controller/MATLAB Function1'
//  '<S8>'   : 'Hardware_controller/Position controller'
//  '<S9>'   : 'Hardware_controller/Sensor_acc'
//  '<S10>'  : 'Hardware_controller/Sensor_rpy'
//  '<S11>'  : 'Hardware_controller/Sensor_rpydot'
//  '<S12>'  : 'Hardware_controller/Sensor_vel,pos'
//  '<S13>'  : 'Hardware_controller/Attitude controller/Attitude commander'
//  '<S14>'  : 'Hardware_controller/Attitude controller/CalculateControlCommand'
//  '<S15>'  : 'Hardware_controller/Attitude controller/Attitude commander/CalculateFixedTiltAttitude'
//  '<S16>'  : 'Hardware_controller/Attitude controller/Attitude commander/CalculateZeroTiltToAttitude'
//  '<S17>'  : 'Hardware_controller/Attitude controller/CalculateControlCommand/MATLAB Function'
//  '<S18>'  : 'Hardware_controller/Attitude controller/CalculateControlCommand/PID'
//  '<S19>'  : 'Hardware_controller/Attitude controller/CalculateControlCommand/filter'
//  '<S20>'  : 'Hardware_controller/Position controller/CalculateControlCommand'
//  '<S21>'  : 'Hardware_controller/Position controller/CalculateControlCommand/ApplyRateLimits'
//  '<S22>'  : 'Hardware_controller/Position controller/CalculateControlCommand/Position controller'
//  '<S23>'  : 'Hardware_controller/Position controller/CalculateControlCommand/Velocity controller'
//  '<S24>'  : 'Hardware_controller/Sensor_acc/PX4 uORB Read1'
//  '<S25>'  : 'Hardware_controller/Sensor_acc/PX4 uORB Read1/Enabled Subsystem'
//  '<S26>'  : 'Hardware_controller/Sensor_rpy/PX4 uORB Read2'
//  '<S27>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles'
//  '<S28>'  : 'Hardware_controller/Sensor_rpy/PX4 uORB Read2/Enabled Subsystem'
//  '<S29>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles'
//  '<S30>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix'
//  '<S31>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotDefault'
//  '<S32>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotZeroR3'
//  '<S33>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Get DCM Values'
//  '<S34>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM'
//  '<S35>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotDefault/Protect asincos input'
//  '<S36>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotDefault/Protect asincos input/If Action Subsystem'
//  '<S37>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotDefault/Protect asincos input/If Action Subsystem1'
//  '<S38>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotDefault/Protect asincos input/If Action Subsystem2'
//  '<S39>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotZeroR3/Protect asincos input'
//  '<S40>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotZeroR3/Protect asincos input/If Action Subsystem'
//  '<S41>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotZeroR3/Protect asincos input/If Action Subsystem1'
//  '<S42>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/AxisRotZeroR3/Protect asincos input/If Action Subsystem2'
//  '<S43>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error'
//  '<S44>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/Else If Not Orthogonal'
//  '<S45>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/Else No Action'
//  '<S46>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/If Not Proper'
//  '<S47>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/isNotOrthogonal'
//  '<S48>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/isNotProper'
//  '<S49>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/Else If Not Orthogonal/Error'
//  '<S50>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/Else If Not Orthogonal/None'
//  '<S51>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/Else If Not Orthogonal/Warning'
//  '<S52>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/If Not Proper/Error'
//  '<S53>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/If Not Proper/None'
//  '<S54>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/If Not Proper/Warning'
//  '<S55>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/isNotOrthogonal/transpose*dcm ~= eye(3)'
//  '<S56>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/isNotProper/Determinant of 3x3 Matrix'
//  '<S57>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Direction Cosine Matrix to Rotation Angles/Validate DCM/If Warning//Error/isNotProper/determinant does not equal 1'
//  '<S58>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A11'
//  '<S59>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A12'
//  '<S60>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A13'
//  '<S61>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A21'
//  '<S62>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A22'
//  '<S63>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A23'
//  '<S64>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A31'
//  '<S65>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A32'
//  '<S66>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/A33'
//  '<S67>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/Create 3x3 Matrix'
//  '<S68>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/Quaternion Normalize'
//  '<S69>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/Quaternion Normalize/Quaternion Modulus'
//  '<S70>'  : 'Hardware_controller/Sensor_rpy/Quaternions to Rotation Angles/Quaternions to  Direction Cosine Matrix/Quaternion Normalize/Quaternion Modulus/Quaternion Norm'
//  '<S71>'  : 'Hardware_controller/Sensor_rpydot/Gyroscope'
//  '<S72>'  : 'Hardware_controller/Sensor_rpydot/Gyroscope/PX4 uORB Read'
//  '<S73>'  : 'Hardware_controller/Sensor_rpydot/Gyroscope/PX4 uORB Read/Enabled Subsystem'
//  '<S74>'  : 'Hardware_controller/Sensor_vel,pos/PX4 uORB Read3'
//  '<S75>'  : 'Hardware_controller/Sensor_vel,pos/PX4 uORB Read3/Enabled Subsystem'

#endif                                 // Hardware_controller_h_

//
// File trailer for generated code.
//
// [EOF]
//
