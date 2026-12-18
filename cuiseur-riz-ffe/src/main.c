/* main.c - Boucle principale + scenarios de test simules
 * usage : ./cuiseur normal | marmite | capteur */
#include <stdio.h>
#include <string.h>
#include "hal.h"
#include "cycle.h"
extern bool sim_marmite, sim_capteur_ok;
extern CommandeUtilisateur sim_commande;
void sim_avancer_1s(void); float sim_temp(void); bool sim_chauffe(void);

static const char *nom(EtatCycle e)
{ static const char *n[] = {"ATTENTE","TREMPAGE","CUISSON","MAINTIEN","FIN","SECURITE"}; return n[e]; }

int main(int argc, char **argv)
{
    const char *sc = argc > 1 ? argv[1] : "normal";
    EtatCycle prec = ETAT_FIN;
    cycle_init();
    if (!strcmp(sc, "marmite")) sim_marmite = false;      /* EF-04 */
    cycle_commande(CMD_MODE_NORMAL);
    cycle_commande(CMD_DEMARRER);
    printf("Scenario %s : etat apres demarrage = %s\n", sc, nom(cycle_etat()));
    for (int s = 0; s < 30000 && cycle_etat() != ETAT_FIN
                              && cycle_etat() != ETAT_SECURITE
                              && cycle_etat() != ETAT_ATTENTE; s++) {
        if (!strcmp(sc, "capteur") && s == 5000) sim_capteur_ok = false; /* ENF-05 */
        cycle_commande(hal_lire_commande());
        cycle_tick(); sim_avancer_1s();
        if (cycle_etat() != prec) {
            printf("t=%5ds  %-9s  temp=%.1f  chauffage=%d  restant=%d min\n",
                   s, nom(cycle_etat()), sim_temp(), sim_chauffe(),
                   cycle_minutes_restantes());
            prec = cycle_etat();
        }
    }
    printf("Etat final : %s, chauffage=%d\n", nom(cycle_etat()), sim_chauffe());
    return 0;
}
