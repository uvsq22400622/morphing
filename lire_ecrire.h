//###
// Nom : lire_ecrire.h
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#ifndef LIRE_ECRIRE_H
#define LIRE_ECRIRE_H

#include "stdio.h"
#include "stdlib.h"
#include "morphing_type.h"
#include "erreur.h"
#include "triangulation.h"

// define max

struct image lire_fichier (char *nom) ;
void ecrire_fichier (struct image I, char *nom);

struct image fusion(struct image A, struct image B);

COULEUR **allouer_pixels(int hauteur, int largeur);
void lecture_commentaire(FILE *F);
void liberer_image(struct image I);

void generer_image_intermediaire(struct image A, struct image B, struct image *Z,
								 struct TRIANGLE maillage[], int nb_triangle,
								 struct point_D points_inter[], struct couple couples[], double alpha);
#endif

