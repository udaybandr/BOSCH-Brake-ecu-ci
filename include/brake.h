#ifndef BRAKE_H
#define BRAKE_H

#include <stdint.h>
#include <stdbool.h>

/* Wheel-speed sensor: valid raw range 0..SENSOR_MAX (km/h x 10) */
#define SENSOR_MAX 3000U

/* ABS decision */
typedef enum { ABS_APPLY = 0, ABS_HOLD = 1, ABS_RELEASE = 2 } abs_cmd_t;

bool      sensor_is_valid(uint16_t raw);
uint8_t   slip_percent(uint16_t vehicle_speed, uint16_t wheel_speed);
abs_cmd_t abs_decide(uint16_t vehicle_speed, uint16_t wheel_speed);

#ifdef VARIANT_PREMIUM
/* ESP (stability control) - PREMIUM variant only */
bool esp_intervene(int16_t yaw_rate, int16_t target_yaw);
#endif

const char *variant_name(void);

#endif /* BRAKE_H */
