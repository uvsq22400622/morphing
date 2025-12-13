//###
// Nom : afficher.h
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#include "afficher.h"
#include "uvsqgraphics.h"
#include "/home/laura/L2/IN304/TD/IN304_Projet/uvsqgraphics_2.h"

void afficher_image(struct image I){

	int largeur = I.largeur;
	int hauteur = I.hauteur;
		
	for (int i=0; i<hauteur; i++) {
		for(int j=0; j<largeur; j++) {
            draw_pixel((POINT){j,i}, I.tab[i][j]);
		}	
	}
}
