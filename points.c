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
	FILE *F = fopen(nom_fichier,"a");
	if (F == NULL) {
		fprintf(stderr, "Erreur ecriture fichier %s\n", nom_fichier);
		return ;
	}
	
	struct couple coin_sup_gauche;
	coin_sup_gauche.gauche = (POINT){0,0};
	coin_sup_gauche.droit = (POINT){0,0};
	
	struct couple coin_sup_droit;
	coin_sup_droit.gauche = (POINT){A.largeur-1,0};
	coin_sup_droit.droit = (POINT){B.largeur-1,0};
	
	struct couple coin_inf_gauche;
	coin_inf_gauche.gauche = (POINT){0,A.hauteur-1};
	coin_inf_gauche.droit = (POINT){0,B.hauteur-1};
	
	struct couple coin_inf_droit;
	coin_inf_droit.gauche = (POINT){A.largeur-1, A.hauteur-1};
	coin_inf_droit.droit = (POINT){B.largeur-1, B.hauteur-1};
		
	
	//ecriture des coins dans le fichier
    fprintf(F, "%d %d %d %d\n", coin_sup_gauche.gauche.x, coin_sup_gauche.gauche.y,
                                coin_sup_gauche.droit.x, coin_sup_gauche.droit.y);
    fprintf(F, "%d %d %d %d\n", coin_sup_droit.gauche.x, coin_sup_droit.gauche.y,
                                coin_sup_droit.droit.x, coin_sup_droit.droit.y);
    fprintf(F, "%d %d %d %d\n", coin_inf_gauche.gauche.x, coin_inf_gauche.gauche.y,
                                coin_inf_gauche.droit.x, coin_inf_gauche.droit.y);
    fprintf(F, "%d %d %d %d\n", coin_inf_droit.gauche.x, coin_inf_droit.gauche.y,
                                coin_inf_droit.droit.x, coin_inf_droit.droit.y);

	
	for (int i = 0; i < nb_couples; i++) {
		fprintf(F, "%d %d %d %d\n", couples[i].gauche.x, couples[i].gauche.y,
									couples[i].droit.x, couples[i].droit.y);
	}
	
	fclose(F);
	printf("Couples sauvegardés dans %s\n", nom_fichier);

}

