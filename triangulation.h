#ifndef TRIANGULATION_H
#define TRIANGULATION_H

#include "points.h"

struct TRIANGLE {
    int p1, p2, p3;
};

// Fonction principale qui remplit le tableau de triangles
int generer_triangulation(struct point_D points[], int nb_points, struct TRIANGLE liste[]);
double determinant( struct point_D p, struct point_D a, struct point_D b);
int points_dans_triangle( struct point_D p, struct point_D a, struct point_D b, struct point_D c);

void verifier_triangulation( struct point_D points[], struct TRIANGLE liste[], int nb_triangles);

int calculer_parametres(struct point_D p, struct point_D a, struct point_D b, struct point_D c, double *lambda, double *mu) ;
struct point_D calculer_point_source(double L, double M, POINT sA, POINT sB, POINT sc);

COULEUR melanger_couleurs(COULEUR cA, COULEUR cB, double alpha);
struct TRIANGLE* charger_maillage(const char *nom_fichier, int *nb_tri);
#endif
