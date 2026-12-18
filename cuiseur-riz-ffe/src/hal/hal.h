/* hal.h - Couche d'abstraction du materiel (interfaces IE-01..IE-03, IU-01..IU-03)
 * Les formats reels des signaux ne sont PAS encore definis (division materielle).
 * Le reste du code ne depend que de ces fonctions. */
#ifndef HAL_H
#define HAL_H
#include "types.h"

Temperature         hal_lire_temperature(void);      /* IE-01 */
bool                hal_marmite_presente(void);      /* IE-02 */
void                hal_chauffage(bool actif);       /* IE-03 */
CommandeUtilisateur hal_lire_commande(void);         /* IU-01 */
void                hal_afficher(EtatCycle e, int minutes_restantes); /* IU-02 */
void                hal_buzzer(bool actif);          /* IU-03 */
#endif
