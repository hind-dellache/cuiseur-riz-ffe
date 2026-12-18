/* Minuterie des phases du cycle (Conception 1.1.3 et 2.5 : TempsCycle)
 * Compte les secondes de la phase en cours et indique quand sa duree est atteinte. */
#include "minuterie.h"

static int ecoulee = 0;
static int duree = 0;

void minuterie_demarrer(int duree_s) { ecoulee = 0; duree = duree_s; }
void minuterie_tick(void)            { ecoulee++; }
int  minuterie_ecoulee_s(void)       { return ecoulee; }
int  minuterie_restante_s(void)      { int r = duree - ecoulee; return r > 0 ? r : 0; }
bool minuterie_terminee(void)        { return ecoulee >= duree; }
int  minuterie_en_minutes(int s)     { return (s + 59) / 60; }
