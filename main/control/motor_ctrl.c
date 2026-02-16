#include <stdio.h>
#include "motor_ctrl.h"
#include "hal_motor.h"

#define MOTOR_NUM 1
static float current_throttle = 0.0f;

void motor_ctrl_init(void)
{
    hal_motor_init();
}

void motor_ctrl_update(float target, float dt)
{
   const float max_rate = 0.5f; // 每秒最大变化 0.5

   //-------------------------斜坡处理-----------------------------//
    // float diff = target - current_throttle;
    // float step = max_rate * dt;
    // //printf("Step 1: Current diff = %.3f, Current step = %.3f\n", diff, step);

    // if (diff > step) {
    //     diff = step;
    //     //printf("Current diff = %.3f, Current step = %.3f\n", diff, step);
    // }
    // else if (diff < -step) {
    //     diff = -step;
    // }

    //----------------------阶梯处理------------------------------//
    float diff =  1.0f/20;

    current_throttle += diff;

    for (int i = 0; i < MOTOR_NUM; i++) {
        hal_motor_set_speed(i, current_throttle);
    }
}
