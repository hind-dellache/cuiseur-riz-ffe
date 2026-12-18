/* types.h - Constantes et structures de donnees (Conception v1.0, section 2.5)
 * Les valeurs viennent de la specification des exigences v1.7. */
#ifndef TYPES_H
#define TYPES_H
#include <stdbool.h>

#define TEMP_MAX_C        140.0f   /* EF-03  : temperature maximale        */
#define TREMPAGE_S        (60*60)  /* EF-05  : trempage 1 h                */
#define MAINTIEN_S        (4*60*60)/* EF-06  : maintien au chaud 4 h       */
#define MAINTIEN_REF_C    72.0f    /* EF-06  : reference de maintien       */
#define MAINTIEN_TOL_C    5.0f     /* EF-06  : +/- 5 C                     */
#define MAINTIEN_MIN_C    65.0f    /* EF-06  : jamais sous 65 C            */
#define BUZZER_MIN_S      3        /* EF-09  : signal >= 3 s               */
#define COUPURE_MAX_MS    2000     /* EF-13 / ENF-05 : coupure < 2 s       */

typedef enum { MODE_RAPIDE, MODE_NORMAL, MODE_LENT } ModeCuisson;

typedef enum {
    ETAT_ATTENTE, ETAT_TREMPAGE, ETAT_CUISSON,
    ETAT_MAINTIEN, ETAT_FIN, ETAT_SECURITE      /* SECURITE = etat sur */
} EtatCycle;

typedef enum {
    CMD_AUCUNE, CMD_MODE_RAPIDE, CMD_MODE_NORMAL, CMD_MODE_LENT,
    CMD_DEMARRER, CMD_ARRETER
} CommandeUtilisateur;

typedef struct { float mesuree; bool valide; } Temperature;

#endif
