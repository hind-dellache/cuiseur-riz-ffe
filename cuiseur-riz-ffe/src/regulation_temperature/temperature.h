#ifndef TEMPERATURE_H
#define TEMPERATURE_H
#include "types.h"
void temperature_reguler(Temperature t, float reference_c);  /* EF-01, EF-06 */
void temperature_couper(void);                                /* priorite securite */
#endif
