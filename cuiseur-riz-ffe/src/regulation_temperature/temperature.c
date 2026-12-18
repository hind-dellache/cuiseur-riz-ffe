/* Gestion de la temperature (Conception 1.1.4) : regulation tout-ou-rien */
#include "temperature.h"
#include "hal.h"
#include <math.h>

#define HYSTERESIS_C 1.0f

void temperature_couper(void) { hal_chauffage(false); }

void temperature_reguler(Temperature t, float ref)
{
    if (!t.valide || !isfinite(t.mesuree) || t.mesuree >= TEMP_MAX_C) {
        hal_chauffage(false);
        return;
    }
    if (t.mesuree < ref - HYSTERESIS_C)       hal_chauffage(true);
    else if (t.mesuree > ref + HYSTERESIS_C)  hal_chauffage(false);
}
