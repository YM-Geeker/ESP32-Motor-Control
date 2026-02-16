#ifndef MOTOR_LOG_H
#define MOTOR_LOG_H

#include <stdio.h>

extern FILE *motor_log_fp;   // ✅ 声明，不分配空间

void motor_log_init(void);
void motor_log_close(void);

#endif
