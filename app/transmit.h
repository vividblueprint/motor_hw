/*
 * @Description:
 * @Author: kx zhang
 * @Date: 2022-09-20 11:17:58
 * @LastEditTime: 2022-11-13 17:16:18
 */
#ifndef TRANSMIT_H
#define TRANSMIT_H

// #define SLAVE_NUMBER 3
// #define SLAVE_NUMBER 5

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include "config.h"
#include "sys/time.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
  double pos_, vel_, tau_;
  double pos_des_, vel_des_, kp_, kd_, ff_;
} YKSMotorData;
extern YKSMotorData motorDate_recv[24];

typedef struct
{
  float angle_float[3];
  float gyro_float[3];
  float accel_float[3];
  float mag_float[3];
  float quat_float[4];
} YKSIMUData;
extern YKSIMUData imuData_recv;

////////////////////////////////////////////

#define SLAVE_NUMBER 4

#define MOTORS_PER_SLAVE_0 6
#define MOTORS_PER_SLAVE_1 6
#define MOTORS_PER_SLAVE_2 5
#define MOTORS_PER_SLAVE_3 5

#define TOTAL_MOTORS \
  (MOTORS_PER_SLAVE_0 + MOTORS_PER_SLAVE_1 + \
   MOTORS_PER_SLAVE_2 + MOTORS_PER_SLAVE_3)

/* Global index helpers */
#define MOTOR_START_IDX_0 0
#define MOTOR_START_IDX_1 6
#define MOTOR_START_IDX_2 12
#define MOTOR_START_IDX_3 17

#define MOTOR_START_IDX(slave) \
  ((slave)==0 ? MOTOR_START_IDX_0 : \
  ((slave)==1 ? MOTOR_START_IDX_1 : \
  ((slave)==2 ? MOTOR_START_IDX_2 : \
  ((slave)==3 ? MOTOR_START_IDX_3 : 0))))

static const int motors_per_slave[SLAVE_NUMBER] = {6, 6, 5, 5}; // example for 5 slaves

static const uint8_t kChannelMapLegs[6]     = {1, 2, 3, 4, 5, 6};
static const uint8_t kChannelMapUpper[5]    = {1, 2, 4, 5, 6};
////////////////////////////////////////////

int EtherCAT_Init(char* ifname);
void EtherCAT_Run();
void EtherCAT_Get_State();
void EtherCAT_Command_Set();
void EtherCAT_Get_State_New();
void EtherCAT_Send_Command_New(YKSMotorData* data);
void EtherCAT_Send_Command(YKSMotorData* data);
void EtherCAT_Send_Command_Position(YKSMotorData* data);
void EtherCAT_Send_Command_Speed(float* data);
void Revert_State(YKSMotorData* motor_data);
void startRun();

#ifdef __cplusplus
};
#endif

#endif  // PROJECT_RT_ETHERCAT_H