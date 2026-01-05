#ifndef SELECTION_POINTS_H
#define SELECTION_POINTS_H

#include "lire_ecrire.h"
#define MAX_POINTS 100

void dessiner_bouton(int x, int y, int w, int h, COULEUR c, char* texte);
void selection_points(struct image A, struct image B, int espace, int *nb_couples, struct couple couples[]);
int clic_boutons(POINT c1, int x_centre, int y_centre, int w, int h);
void dessiner_interface(struct image A, struct image B, int espace, int nb_couples, struct couple couples[]);

#endif
