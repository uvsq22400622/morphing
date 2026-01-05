//###
// Nom : points.c
// stocke et manipule les couples
// IN304 projet
// 2025/12/23
// Laura Adao
//###

#include <stdio.h>
#include <stdlib.h>

#include "points.h"


void sauver_couples( struct couple couples[], int nb_couples, const char *nom_fichier, struct image A, struct image B) {
	FILE *F = fopen(nom_fichier,"w");
	if (F == NULL) {
		fprintf(stderr, "Erreur ecriture fichier %s\n", nom_fichier);
		return ;
	}
	
	//nb total de couples
	fprintf(F, "%d\n", nb_couples + 4);

    // Coin HG (0,0)
    fprintf(F, "0 0 0 0\n");
    // Coin HD
    fprintf(F, "%d 0 %d 0\n", A.largeur - 1, B.largeur - 1);
    // Coin BG
    fprintf(F, "0 %d 0 %d\n", A.hauteur - 1, B.hauteur - 1);
    // Coin BD
    fprintf(F, "%d %d %d %d\n", A.largeur - 1, A.hauteur - 1, B.largeur - 1, B.hauteur - 1);	
	
	for (int i = 0; i < nb_couples; i++) {
		fprintf(F, "%d %d %d %d\n", couples[i].gauche.x, couples[i].gauche.y,
									couples[i].droit.x, couples[i].droit.y);
	}
	
	fclose(F);
	printf("Sauvegarde réussie : %d couples + 4 coins dans %s\n", nb_couples, nom_fichier);

}

void calculer_points_intermediaires( struct couple couples[], int nb_couples, int k, int N, int largeur, int hauteur, struct point_D res[]) {
	// calcule les positions des points pour l'image k parmi N images dont les coins de l'image 
	
	//calculer alpha
	double alpha = (double)k / (double)N;
	
	// calcul de la position des coins
	res[0] = (struct point_D){0.0,0.0};
	res[1] = (struct point_D){(double)largeur -1, 0.0};
	res[2] = (struct point_D){0.0, (double)hauteur -1};
	res[3] = (struct point_D){(double)largeur -1, (double)hauteur -1};
	
	// point central obligatoire pour éviter zone morte
	res[4] = (struct point_D){(double)largeur /2.0, (double)hauteur /2.0};
	
	for (int i=0; i<nb_couples; i++) {
		// IMAGE A
		double dx = couples[i].gauche.x;
		double dy = couples[i].gauche.y;
		
		// IMAGE B
		double ax = couples[i].droit.x;
		double ay = couples[i].droit.y;
		
		res[i+5].x = (1-alpha) * dx + alpha*ax;
		res[i+5].y = (1-alpha) * dy + alpha*ay;
	}		
};

