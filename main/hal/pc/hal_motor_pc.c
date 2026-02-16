#include <stdio.h>
#include "hal_motor.h"
#include "motor_log.h"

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

    printf("[PC] Motor %d speed = %.2f\n", motor_id, speed);
}
