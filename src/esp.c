#include "brake.h"

#ifdef VARIANT_PREMIUM
/* Intervene when the yaw-rate error is larger than 5 deg/s (values in 0.1 deg/s) */
bool esp_intervene(int16_t yaw_rate, int16_t target_yaw)
{
    int32_t err = (int32_t)yaw_rate - (int32_t)target_yaw;

    if (err < 0)
    {
        err = -err;
    }
    return (err > 50);
}
#endif
