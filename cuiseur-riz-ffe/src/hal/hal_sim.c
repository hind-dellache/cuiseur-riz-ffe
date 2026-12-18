/* hal_sim.c - Materiel SIMULE pour tester le logiciel sans cuiseur. */
#include <stdio.h>
#include "hal.h"
static float temp = 20.0f; static bool chauffe = false; static bool buz = false;
bool sim_marmite = true; bool sim_capteur_ok = true;
CommandeUtilisateur sim_commande = CMD_AUCUNE;

void sim_avancer_1s(void) { temp += chauffe ? 0.25f : -0.03f; if (temp < 20) temp = 20; }
Temperature hal_lire_temperature(void)
{ Temperature t = { temp, sim_capteur_ok }; return t; }
bool hal_marmite_presente(void) { return sim_marmite; }
void hal_chauffage(bool a) { chauffe = a; }
CommandeUtilisateur hal_lire_commande(void)
{ CommandeUtilisateur c = sim_commande; sim_commande = CMD_AUCUNE; return c; }
void hal_afficher(EtatCycle e, int m) { (void)e; (void)m; }
void hal_buzzer(bool a) { buz = a; }
float sim_temp(void) { return temp; }
void  sim_set_temp(float t) { temp = t; }
bool  sim_buzzer(void) { return buz; }
void  sim_reset(void) { temp = 20.0f; chauffe = false; buz = false; sim_marmite = true; sim_capteur_ok = true; sim_commande = CMD_AUCUNE; }
bool  sim_chauffe(void) { return chauffe; }
