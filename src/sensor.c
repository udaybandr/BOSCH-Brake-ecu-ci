#include "brake.h"

bool sensor_is_valid(uint16_t raw)
{
    return (raw <= SENSOR_MAX);
}
