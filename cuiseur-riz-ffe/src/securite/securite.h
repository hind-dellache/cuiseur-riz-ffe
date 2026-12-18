#ifndef SECURITE_H
#define SECURITE_H
#include "types.h"
bool securite_demarrage_autorise(void);          /* EF-04  */
bool securite_situation_anormale(Temperature t); /* EF-03, EF-13, ENF-02, ENF-05 */
#endif
