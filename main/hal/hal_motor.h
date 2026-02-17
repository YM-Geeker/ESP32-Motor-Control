#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void hal_motor_init(void);
void hal_motor_set_speed(int motor_id, float speed); 
float motor_get_speed_feedback(int idx);
// speed: 0.0 ~ 1.0

#ifdef __cplusplus
}
#endif
