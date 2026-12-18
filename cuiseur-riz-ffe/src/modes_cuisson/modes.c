/* Gestion des modes de cuisson (Conception 1.1.2)
 * Courbes de cuisson : figure 1 du SOW (en degres C, Q4 tranchee le 08-12-2026).
 * ATTENTION : les points ci-dessous sont LUS A LA MAIN sur le graphique
 * (precision d'environ +/- 3 C). A faire valider par l'equipe / FFE.
 * Le logiciel interpole lineairement entre les points. */
#include "modes.h"

typedef struct { int s; float c; } Point;   /* temps (s), temperature (C) */

static const Point RAPIDE[] = {
    {0,0},{120,17},{240,48},{420,70},{600,90},{720,110},{840,100},
    {960,85},{1080,84},{1160,82},{1230,80},{1440,76} };
static const Point NORMAL[] = {
    {0,0},{120,17},{270,40},{420,58},{570,75},{720,87},{840,100},
    {960,116},{1080,113},{1220,102},{1260,87},{1410,80},{1440,79} };
static const Point LENT[] = {
    {0,0},{120,17},{280,24},{430,40},{560,52},{720,67},{840,86},
    {950,104},{1020,105},{1090,102},{1150,88},{1230,80},{1440,76} };

#define NB(t) ((int)(sizeof(t)/sizeof((t)[0])))

/* Les trois courbes se rejoignent vers 24 min : fin de la phase de cuisson,
 * puis temperature de rechauffement (maintien au chaud). */
int modes_duree_cuisson_s(ModeCuisson m) { (void)m; return 24 * 60; }

float modes_temperature_reference(ModeCuisson m, int s)
{
    const Point *p; int n;
    switch (m) {
    case MODE_RAPIDE: p = RAPIDE; n = NB(RAPIDE); break;
    case MODE_LENT:   p = LENT;   n = NB(LENT);   break;
    default:          p = NORMAL; n = NB(NORMAL); break;
    }
    float r;
    if (s <= p[0].s) r = p[0].c;
    else if (s >= p[n-1].s) r = p[n-1].c;
    else {
        int i = 1;
        while (p[i].s < s) i++;
        r = p[i-1].c + (p[i].c - p[i-1].c) * (float)(s - p[i-1].s) / (float)(p[i].s - p[i-1].s);
    }
    return (r > TEMP_MAX_C) ? TEMP_MAX_C : r;   /* EF-03 */
}
