#pragma once

#include <stdio.h>

//-------------------------运动规划器--------------------------//
typedef struct {
    float target_speed;    // 上层命令速度
    float planned_speed;   // 规划输出速度
    float max_accel;       // 加速度限制
    float max_decel;       // 减速度限制
} motion_planner_t;

//-------------------------PID控制器---------------------------//
typedef struct {
    float Kp;
    float Ki;
    float Kd;
    float integral;
    float last_error;
    float out_min;
    float out_max;
} pid_motor;


void motor_ctrl_init(void);
void motor_ctrl_update(motion_planner_t *p, float dt);
void motor_log_init(void);
void motion_planner_update(motion_planner_t *p, float dt);
