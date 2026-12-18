/* Campagne SI.4.4 - Tests unitaires des composants du cuiseur FFE.
 * Les echecs constates sont conserves volontairement : les corrections
 * correspondantes seront traitees en SI.4.5.
 */
#include <stdio.h>
#include <math.h>
#include "types.h"
#include "hal.h"
#include "securite.h"
#include "temperature.h"
#include "cycle.h"
#include "minuterie.h"
#include "signal_sonore.h"

extern void sim_reset(void);
extern void sim_set_temp(float t);
extern bool sim_chauffe(void);
extern bool sim_buzzer(void);
extern bool sim_marmite;

static int total = 0, reussis = 0, echecs = 0;
#define TEST(nom, condition) do { \
    total++; \
    if (condition) { reussis++; printf("[PASS] %s\n", nom); } \
    else { echecs++; printf("[FAIL] %s\n", nom); } \
} while (0)

static Temperature temp(float valeur, bool valide)
{ Temperature t = { valeur, valide }; return t; }

int main(void)
{
    /* TU-01 : une mesure NaN doit etre reconnue comme incoherente (ENF-05). */
    sim_reset();
    TEST("TU-01 - securite : rejet d'une temperature NaN (ENF-05)",
         securite_situation_anormale(temp(NAN, true)) == true);

    /* TU-02 : une mesure non numerique doit couper le chauffage. */
    sim_reset();
    hal_chauffage(true);
    temperature_reguler(temp(NAN, true), 72.0f);
    TEST("TU-02 - regulation : coupure du chauffage si temperature NaN (ENF-05)",
         sim_chauffe() == false);

    /* TU-03 : la detection doit conduire le cycle a l'etat sur. */
    sim_reset();
    cycle_init();
    cycle_commande(CMD_MODE_NORMAL);
    cycle_commande(CMD_DEMARRER);
    sim_set_temp(NAN);
    cycle_tick();
    TEST("TU-03 - cycle : passage en etat securite si temperature NaN (ENF-05)",
         cycle_etat() == ETAT_SECURITE && sim_chauffe() == false);

    /* TU-04 : la limite de 140 degres est detectee. */
    sim_reset();
    TEST("TU-04 - securite : detection a 140 degres (EF-03)",
         securite_situation_anormale(temp(140.0f, true)) == true);

    /* TU-05 : le signal sonore dure au moins trois secondes. */
    sim_reset();
    signal_declencher();
    signal_tick();
    int actif_apres_1s = sim_buzzer();
    signal_tick();
    int actif_apres_2s = sim_buzzer();
    signal_tick();
    TEST("TU-05 - signal sonore : actif 3 secondes puis arret (EF-09)",
         actif_apres_1s && actif_apres_2s && !sim_buzzer());

    /* TU-06 : la minuterie termine exactement a la duree demandee. */
    minuterie_demarrer(2);
    minuterie_tick();
    int pas_terminee_avant_echeance = !minuterie_terminee();
    minuterie_tick();
    TEST("TU-06 - minuterie : echeance de deux secondes", 
         pas_terminee_avant_echeance && minuterie_terminee());

    printf("\nBILAN : %d tests, %d reussis, %d echecs\n", total, reussis, echecs);
    return echecs == 0 ? 0 : 1;
}
