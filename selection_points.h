#ifndef SELECTION_POINTS_H
#define SELECTION_POINTS_H

#include "lire_ecrire.h"
#define MAX_POINTS 100

void selection_points(struct image A, struct image B, int espace, int *nb_couples, struct couple couples[]);
void dessiner_interface(struct image A, struct image B, int espace, int nb_couples, struct couple couples[]);
#endif
