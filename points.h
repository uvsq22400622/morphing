#ifndef POINTS_H
#define POINTS_H

#include "afficher.h" // structure POINT

#define MAX_POINTS 100

struct couple {
    POINT gauche;
    POINT droit;
};

struct point_D {
	double x, y;
};

void sauver_couples( struct couple couples[], int nb_couples, const char *nom_fichier, struct image A, struct image B);
//void supp couple

void calculer_points_intermediaires( struct couple couples[], int nb_couples, int k, int n, int largeur, int hauteur, struct point_D resultat[]);
#endif
