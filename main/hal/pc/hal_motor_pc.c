#include <stdio.h>
#include "hal_motor.h"
#include "motor_log.h"

#define MOTOR_NUM 1

//-------------------------模拟电机反馈-------------------------//
float motor_actual_speed[MOTOR_NUM] = {0};

void hal_motor_init(void)
{
    printf("[PC] Motor system init\n");
}

void hal_motor_set_speed(int motor_id, float speed)
{
    static float sim_time = 0.0f;

    if (speed < 0) speed = 0;
    if (speed > 1) speed = 1;

    //motor write log
    if (motor_log_fp) {
        fprintf(motor_log_fp, "%.3f,%.3f\n", sim_time, speed);
        fflush(motor_log_fp);  // 立即写盘，防止异常退出丢数据
    }
    sim_time += 0.01f; // 10ms

    // 简单模拟：油门=速度目标
    float inertia = 0.01f;  // 惯性
    motor_actual_speed[motor_id] += (speed - motor_actual_speed[motor_id]) * inertia;
    // 实际应用中，这里是PWM/FOC输出

    printf("[PC] Motor %d speed = %.2f\n", motor_id, speed);
}

float motor_get_speed_feedback(int idx)
{
    return motor_actual_speed[idx]; // 实际速度反馈
}