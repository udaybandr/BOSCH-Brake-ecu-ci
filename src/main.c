#include <stdio.h>
#include "brake.h"

/* Host simulation of the ECU image: prints the variant and a few ABS decisions. */
int main(void)
{
    static const char *const names[] = { "APPLY", "HOLD", "RELEASE" };
    const uint16_t vehicle = 1000U;
    const uint16_t wheels[] = { 980U, 850U, 600U };
    unsigned int i;

    printf("Brake ECU firmware - variant: %s\n", variant_name());
    for (i = 0U; i < 3U; i++)
    {
        printf("vehicle=%u wheel=%u slip=%u%% -> %s\n", vehicle, wheels[i],
               slip_percent(vehicle, wheels[i]), names[abs_decide(vehicle, wheels[i])]);
    }
#ifdef VARIANT_PREMIUM
    printf("ESP intervene (yaw 120 vs 40): %s\n", esp_intervene(120, 40) ? "yes" : "no");
#endif
    return 0;
}
