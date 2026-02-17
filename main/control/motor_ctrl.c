#include <stdio.h>
#include <math.h>
#include "motor_ctrl.h"
#include "hal_motor.h"

#define MOTOR_NUM 1
static float current_throttle = 0.0f;
//-------------------------电机控制层--------------------------//
pid_motor speed_pid = { .Kp = 1.0f, .Ki = 0.1f, .Kd = 0.0f, .out_min = 0.0f, .out_max = 5.0f };

float pid_calc(pid_motor *pid, float error, float dt)
{
    pid->integral += error * dt;
    float derivative = (error - pid->last_error) / dt;
    pid->last_error = error;

    float out = pid->Kp * error + pid->Ki * pid->integral + pid->Kd * derivative;

    // 限幅
    if (out > pid->out_max) out = pid->out_max;
    if (out < pid->out_min) out = pid->out_min;

    return out;
}

void motor_ctrl_init(void)
{
    hal_motor_init();
}

void motion_planner_update(motion_planner_t *p, float dt)
{
    float diff = p->target_speed - p->planned_speed;
    float step = (diff > 0) ? (p->max_accel * dt) : (p->max_decel * dt);

    if (fabs(diff) < fabs(step)) {
        p->planned_speed = p->target_speed;
    } else {
        p->planned_speed += (diff > 0 ? step : -step);
    }
}

void motor_ctrl_update(motion_planner_t *p, float dt)
{
    for (int i = 0; i < MOTOR_NUM; i++) {
        float real_speed = motor_get_speed_feedback(i);
        printf("[PC] Motor %d speed_feedback = %.2f\n", i, real_speed);
        float error = p->planned_speed - real_speed;
        float throttle = pid_calc(&speed_pid, error, dt);
        hal_motor_set_speed(i, throttle);
    }
}
