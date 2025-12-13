//###
// Nom : lire_ecrire.c
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#include "lire_ecrire.h"
#include "/home/laura/L2/IN304/TD/IN304_Projet/uvsqgraphics_2.h"

// à verifier si utile dans le code
struct couleur couleur_hex(int hex) {
    struct couleur c;
    c.r = (hex >> 16) & 0xFF;
    c.g = (hex >> 8) & 0xFF;
    c.b = hex & 0xFF;
    return c;
}

COULEUR **allouer_pixels(int hauteur, int largeur)
{
    COULEUR **tab = malloc(hauteur * sizeof(COULEUR *));
    if (!tab) exit(12);

    for (int i = 0; i < hauteur; i++) {
        tab[i] = malloc(largeur * sizeof(COULEUR));
        if (!tab[i]) exit(12);
    }
    return tab;
}


struct image lire_fichier (char *nom) {
	FILE *F;
	struct image I;
	F = fopen(nom,"r");
	if (F == NULL) {
		fprintf(stderr, "Ouverture lecture impossible\n");
		exit(21);
	}
	char format[3];
	if (fscanf(F, "%2s", format) != 1) {
		fprintf(stderr, "Erreur lecture format\n");
		exit(11);
	}	
	if (strcmp(format, "P3") != 0) {
		fprintf(stderr, "Erreur : format non supporté (%s)\n", format);
		exit(12);
	}
	if (fscanf(F, "%d %d", &(I.largeur), &(I.hauteur)) != 2) {
		fprintf(stderr, "Erreur de lecture de la taille de l'image\n");
		exit(13);
	}

	if (fscanf(F, "%d", &(I.range)) != 1) {
		fprintf(stderr, "Erreur de lecture de la valeur max (range)\n");
		exit(14);
	}	
	
	int i,j;
	int R,G,B;
	I.tab = allouer_pixels(I.hauteur, I.largeur);
	for (i=0; i<I.hauteur; i++){
		if (!I.tab[i]) exit(31);
		for (j=0; j<I.largeur; j++) {
			if (fscanf(F, "%d %d %d", &R, &G, &B) != 3) {
				fprintf(stderr, "Erreur lecture pixel\n");
				exit(15);
			}
			I.tab[i][j] = couleur_RGB(R,G,B);
		}
	}
	fclose(F);
	return I;
}

void ecrire_fichier (struct image I, char *nom) {
	FILE *F1;
	F1 = fopen(nom,"w");
	
	if (F1 == NULL) {
		fprintf(stderr,"Ouverture lecture impossible\n");
		exit(21);
	}
	
	fprintf(F1,"P3\n");
	fprintf(F1,"%d %d\n", I.largeur, I.hauteur);
	fprintf(F1,"%d\n",I.range);
	
	int i,j;	
	for (i=0; i<I.hauteur; i++) {
		for (j=0; j<I.largeur; j++) {
			COULEUR c = I.tab[i][j];
			int r = (c>>16) & 0xFF;
			int g = (c>>8) & 0xFF;
			int b = c & 0xFF;
			fprintf(F1, "%d %d %d",r, g, b);		
		}
		fprintf(F1,"\n");
	}	
	fclose(F1);
}

struct image fusion(struct image A, struct image B) {
	struct image I;
	
	//limiter à la zone commune
    I.hauteur = (A.hauteur < B.hauteur) ? A.hauteur : B.hauteur;
    I.largeur = (A.largeur  < B.largeur)  ? A.largeur  : B.largeur;
    I.range = (A.range > B.range) ? A.range : B.range;
    
	I.tab = allouer_pixels(I.hauteur, I.largeur);
	
    for (int i = 0; i < I.hauteur; i++) {
        for (int j = 0; j < I.largeur; j++) {
			COULEUR c1 = A.tab[i][j];
            COULEUR c2 = B.tab[i][j];

            int r1 = (c1 >> 16) & 0xFF;
            int g1 = (c1 >> 8) & 0xFF;
            int b1 = c1 & 0xFF;

            int r2 = (c2 >> 16) & 0xFF;
            int g2 = (c2 >> 8) & 0xFF;
            int b2 = c2 & 0xFF;

            int r = (r1 + r2) / 2;
            int g = (g1 + g2) / 2;
            int b = (b1 + b2) / 2;

            I.tab[i][j] = couleur_RGB(r, g, b);
        }
	}
		
	ecrire_fichier(I, "Fusion");

    printf(" Fusion terminée\n");
    
    return I;
}

void liberer_image(struct image I) {
    if (I.tab == NULL) return; // rien à libérer

    for (int y = 0; y < I.hauteur; y++) {
        if (I.tab[y] != NULL)
            free(I.tab[y]);
    }
    free(I.tab);
    I.tab = NULL; // éviter les pointeurs pendants
}
