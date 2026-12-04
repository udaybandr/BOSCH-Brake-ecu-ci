#include "brake.h"

/* Slip = (vehicle - wheel) / vehicle, in percent. 0 when the vehicle is (almost) stopped. */
uint8_t slip_percent(uint16_t vehicle_speed, uint16_t wheel_speed)
{
    uint32_t slip;

    if ((vehicle_speed < 20U) || (wheel_speed >= vehicle_speed))
    {
        return 0U;
    }
    slip = ((uint32_t)(vehicle_speed - wheel_speed) * 100U) / vehicle_speed;
    return (uint8_t)slip;
}

/* Classic 3-state ABS: release above 22% slip, hold 10..22%, apply below 10% */
abs_cmd_t abs_decide(uint16_t vehicle_speed, uint16_t wheel_speed)
{
    uint8_t slip;

    if (!sensor_is_valid(vehicle_speed) || !sensor_is_valid(wheel_speed))
    {
        return ABS_APPLY;   /* sensor fault: fall back to conventional braking */
    }
    slip = slip_percent(vehicle_speed, wheel_speed);
    if (slip > 22U)
    {
        return ABS_RELEASE;
    }
    if (slip >= 10U)
    {
        return ABS_HOLD;
    }
    return ABS_APPLY;
}

const char *variant_name(void)
{
#ifdef VARIANT_PREMIUM
    return "PREMIUM (ABS + ESP)";
#else
    return "BASIC (ABS)";
#endif
}
