/* Gestion du cycle de cuisson + commandes + affichage (Conception 1.1.1, 1.1.3, 1.1.6)
 * Machine a etats : ATTENTE -> [TREMPAGE] -> CUISSON -> [MAINTIEN] -> FIN
 * POINTS OUVERTS (rapport SI.3.6, section 7.1) : choix du trempage / maintien
 * (ici : options dans cycle.c), definition exacte de la fin du cycle. */
#include "cycle.h"
#include "hal.h"
#include "modes.h"
#include "securite.h"
#include "temperature.h"
#include "signal_sonore.h"
#include "minuterie.h"

/* A CONFIRMER : comment l'utilisateur choisit trempage / maintien (point ouvert 1) */
static bool avec_trempage = true;
static bool avec_maintien = true;

static EtatCycle   etat = ETAT_ATTENTE;
static ModeCuisson mode = MODE_NORMAL;

void cycle_init(void) { etat = ETAT_ATTENTE; minuterie_demarrer(0); temperature_couper(); }
EtatCycle cycle_etat(void) { return etat; }

static void entrer(EtatCycle e)
{
    etat = e;
    switch (e) {                             /* duree de la phase (minuterie) */
    case ETAT_TREMPAGE: minuterie_demarrer(TREMPAGE_S); break;
    case ETAT_CUISSON:  minuterie_demarrer(modes_duree_cuisson_s(mode)); break;
    case ETAT_MAINTIEN: minuterie_demarrer(MAINTIEN_S); break;
    default:            minuterie_demarrer(0); break;
    }
}

static void arreter(EtatCycle fin)
{
    temperature_couper();                    /* EF-02 / EF-11 */
    entrer(fin);
    if (fin == ETAT_FIN) signal_declencher();/* EF-09 / EF-14 */
}

void cycle_commande(CommandeUtilisateur c)
{
    switch (c) {                             /* EF-10 */
    case CMD_MODE_RAPIDE: if (etat == ETAT_ATTENTE) mode = MODE_RAPIDE; break;
    case CMD_MODE_NORMAL: if (etat == ETAT_ATTENTE) mode = MODE_NORMAL; break;
    case CMD_MODE_LENT:   if (etat == ETAT_ATTENTE) mode = MODE_LENT;   break;
    case CMD_DEMARRER:
        if (etat == ETAT_ATTENTE || etat == ETAT_FIN) {
            if (securite_demarrage_autorise())             /* EF-04 */
                entrer(avec_trempage ? ETAT_TREMPAGE : ETAT_CUISSON);
        }
        break;
    case CMD_ARRETER:                                      /* EF-11 */
        if (etat != ETAT_ATTENTE) arreter(ETAT_ATTENTE);
        break;
    default: break;
    }
}

int cycle_minutes_restantes(void)
{
    int s = 0;
    switch (etat) {
    case ETAT_TREMPAGE:
        s = minuterie_restante_s() + modes_duree_cuisson_s(mode)
            + (avec_maintien ? MAINTIEN_S : 0); break;
    case ETAT_CUISSON:
        s = minuterie_restante_s()
            + (avec_maintien ? MAINTIEN_S : 0); break;
    case ETAT_MAINTIEN: s = minuterie_restante_s(); break;
    default: s = 0;
    }
    return minuterie_en_minutes(s);          /* en minutes (EF-07) */
}

void cycle_tick(void)
{
    Temperature t = hal_lire_temperature();
    signal_tick();

    /* la securite est prioritaire sur toute commande de chauffage */
    if (etat != ETAT_ATTENTE && etat != ETAT_FIN && etat != ETAT_SECURITE
        && securite_situation_anormale(t)) {
        arreter(ETAT_SECURITE);
        hal_afficher(etat, 0);
        return;
    }

    minuterie_tick();
    switch (etat) {
    case ETAT_TREMPAGE:                       /* trempage a temperature basse */
        if (minuterie_terminee()) entrer(ETAT_CUISSON);   /* EF-12 */
        break;
    case ETAT_CUISSON:
        temperature_reguler(t, modes_temperature_reference(mode, minuterie_ecoulee_s()));
        if (minuterie_terminee()) {
            if (avec_maintien) entrer(ETAT_MAINTIEN);       /* EF-15 */
            else arreter(ETAT_FIN);
        }
        break;
    case ETAT_MAINTIEN:
        temperature_reguler(t, MAINTIEN_REF_C);              /* EF-06 */
        if (minuterie_terminee()) arreter(ETAT_FIN);
        break;
    default: break;
    }
    hal_afficher(etat, cycle_minutes_restantes());           /* EF-07, EF-08 */
}
