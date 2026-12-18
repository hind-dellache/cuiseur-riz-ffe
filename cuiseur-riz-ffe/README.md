# Cuiseur à riz intelligent FFE — logiciel embarqué

Projet **Road Runner** (client FFE) — ISO/CEI TR 29110-5-1-2, profil basique.
Ce dépôt contient les **composants logiciels** (tâche SI.4.3). Le matériel est **simulé** (couche `hal`) tant que les signaux réels ne sont pas définis par la division matérielle.

## Compiler et lancer une simulation
```
make
./cuiseur normal      # cycle complet en mode normal
./cuiseur marmite     # scénario : marmite retirée
./cuiseur capteur     # scénario : capteur en erreur
```

## Correspondance Conception → modules
| Fonction de la Conception | Module |
|---|---|
| Gestion des commandes | `src/cycle/cycle.c` (`cycle_commande`) |
| Gestion des modes de cuisson | `src/modes_cuisson/modes.c` |
| Gestion du cycle de cuisson | `src/cycle/cycle.c` |
| Gestion de la température | `src/regulation_temperature/temperature.c` |
| Gestion de la sécurité | `src/securite/securite.c` |
| Gestion de l'affichage | `src/cycle/cycle.c` (`hal_afficher`), interface IU-02 |
| Gestion du signal sonore | `src/interface_utilisateur/signal_sonore.c` |
| Interfaces IE / IU | `src/hal/hal.h` (+ `hal_sim.c`, matériel simulé) |

## Arborescence
```
src/hal/                       abstraction du matériel + simulation
src/cycle/                     machine à états du cycle
src/modes_cuisson/             modes et courbes de cuisson
src/regulation_temperature/    régulation de la température
src/securite/                  surveillance de la sécurité
src/interface_utilisateur/     signal sonore
src/main.c                     programme principal + scénarios de simulation
```

## Points à confirmer (hypothèses provisoires)
- Courbes de cuisson : points de la figure 1 du SOW lus à la main (± 3 °C), à valider avec FFE.
- Choix du trempage et du maintien au chaud par l'utilisateur.
- Définition exacte de la fin du cycle.
- Seuil de valeur « incohérente » du capteur de température.
- Signaux réels du matériel (`hal.h`).
