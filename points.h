#ifndef POINTS_H
#define POINTS_H

#include "afficher.h" // structure POINT

#define MAX_POINTS 100

struct couple {
    POINT gauche;
    POINT droit;
};

void sauver_couples( struct couple couples[], int nb_couples, const char *nom_fichier, struct image A, struct image B);
#endif
