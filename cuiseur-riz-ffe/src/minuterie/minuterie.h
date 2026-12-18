#ifndef MINUTERIE_H
#define MINUTERIE_H
#include <stdbool.h>
/* Minuterie des phases du cycle (Conception 2.5, structure TempsCycle) */
void minuterie_demarrer(int duree_s);   /* demarre une phase de duree_s secondes */
void minuterie_tick(void);              /* appeler 1 fois par seconde */
int  minuterie_ecoulee_s(void);         /* secondes ecoulees dans la phase */
int  minuterie_restante_s(void);        /* secondes restantes (>= 0) */
bool minuterie_terminee(void);          /* vrai quand la duree est atteinte */
int  minuterie_en_minutes(int s);       /* conversion en minutes, arrondi au-dessus (EF-07) */
#endif
