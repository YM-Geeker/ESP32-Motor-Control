#include "motor_log.h"

FILE *motor_log_fp = NULL;   // ✅ 唯一的定义

void motor_log_init(void)
{
    motor_log_fp = fopen("../data/motor_speed.txt", "w");
    if (!motor_log_fp) {
        perror("fopen failed");
        return;
    }

    // 写表头（Excel 友好）
    fprintf(motor_log_fp, "time,speed\n");
}

void motor_log_close(void)
{
    if (motor_log_fp) {
        fclose(motor_log_fp);
        motor_log_fp = NULL;
    }
}
