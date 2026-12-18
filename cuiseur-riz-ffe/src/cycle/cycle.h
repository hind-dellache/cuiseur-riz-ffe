#ifndef CYCLE_H
#define CYCLE_H
#include "types.h"
void      cycle_init(void);
void      cycle_commande(CommandeUtilisateur c);
void      cycle_tick(void);                 /* appeler 1 fois par seconde */
EtatCycle cycle_etat(void);
int       cycle_minutes_restantes(void);    /* EF-07 */
#endif
