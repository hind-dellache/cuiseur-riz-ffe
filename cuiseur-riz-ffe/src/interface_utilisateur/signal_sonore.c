/* Gestion du signal sonore (Conception 1.1.7) */
#include "signal_sonore.h"
#include "hal.h"
static int restant_s = 0;
void signal_declencher(void) { restant_s = BUZZER_MIN_S; hal_buzzer(true); }
void signal_tick(void)
{
    if (restant_s > 0 && --restant_s == 0) hal_buzzer(false);
}
