//###
// Nom : morphing_type.h
// IN304 projet
// 2025/11/12
// Laura Adao
//###

//#include <SDL2/SDL.h>
#include "/home/laura/L2/IN304/TD/IN304_Projet/uvsqgraphics_2.h"

#ifndef MORPHING_TYPE_H // si pas déjà defini / equivalent de si déjà lu (1) alors on ne relit pas
#define MORPHING_TYPE_H

struct image {
	int hauteur, largeur;
	int range;
	COULEUR **tab;
};

#endif
