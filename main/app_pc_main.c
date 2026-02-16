#include <stdio.h>
#include <unistd.h>
#include "motor_ctrl.h"
#include "motor_log.h"

int main(void)
{
    printf("=== Drone motor test (PC) ===\n");

    motor_log_init();
    motor_ctrl_init();

    float target = 4.0f;
    float dt = 0.02f; // 100Hz

    for (int i = 0; i < 200; i++) {
        motor_ctrl_update(target, dt);
        usleep(10 * 1000);
    }

    return 0;
}
