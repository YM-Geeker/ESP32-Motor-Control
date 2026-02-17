#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include "motor_ctrl.h"
#include "motor_log.h"

motion_planner_t planner = {
    .target_speed = 0.0f,
    .planned_speed = 0.0f,
    .max_accel = 2.5f,
    .max_decel = 0.8f
};


int main(void)
{
    printf("=== Drone motor test (PC) ===\n");

    motor_log_init();
    motor_ctrl_init();

    float dt = 0.01f; // 100Hz控制周期
    planner.target_speed = 2.0f;

    for (int i = 0; i < 200; i++) {
        motion_planner_update(&planner, dt); // 规划速度
        motor_ctrl_update(&planner, dt);     // PID闭环控制
      //float motor_actual_speed = motor_get_speed_feedback(0);
      //printf("Step %d: Planned %.3f, Motor0 %.3f\n", i, planner.planned_speed, motor_actual_speed);
        usleep(10*1000); // 10ms
    }

    return 0;
}
