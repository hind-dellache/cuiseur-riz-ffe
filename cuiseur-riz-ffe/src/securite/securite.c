/* Gestion de la securite (Conception 1.1.5) */
#include "securite.h"
#include "hal.h"
#include <math.h>

/* A CONFIRMER : definition d'une valeur "incoherente" du capteur (ENF-05) */
#define TEMP_PLAUSIBLE_MIN_C (-20.0f)
#define TEMP_PLAUSIBLE_MAX_C (200.0f)

bool securite_demarrage_autorise(void) { return hal_marmite_presente(); }

bool securite_situation_anormale(Temperature t)
{
    if (!hal_marmite_presente()) return true;               /* EF-13 */
    if (!t.valide) return true;                             /* ENF-05 */
    if (!isfinite(t.mesuree)) return true;                  /* ENF-05 : NaN / +/-inf */
    if (t.mesuree < TEMP_PLAUSIBLE_MIN_C ||
        t.mesuree > TEMP_PLAUSIBLE_MAX_C) return true;      /* ENF-05 */
    if (t.mesuree >= TEMP_MAX_C) return true;               /* EF-03  */
    return false;
}
