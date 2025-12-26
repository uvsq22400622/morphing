//###
// Nom : ex5_1.c
// IN304 TD05 ex n°1
// 2025/11/05
// Laura Adao
//###

#include "stdio.h"
#include "stdlib.h"
#include <string.h>
#include "/home/laura/L2/IN304/PROJET/uvsqgraphic/uvsqgraphics_2.h"


#define IMAGE_A "/home/laura/L2/IN304/TD/TD05/chat_chien_1.ppm"
#define IMAGE_B "/home/laura/L2/IN304/TD/TD05/chat_chien_2.ppm"

//copie de fscanf -> verifie le type de retour
//mettre uvsqgraphic utile dans un fichier uvsqgraphics
//documentation à faire

typedef Uint32 COULEUR;

struct image {
	int hauteur, largeur;
	int range;
	COULEUR **tab;
};

struct position {
	int x;
	int y;
};
/* si on utilise souvent 
struct images {
	3 struct d'images ex
	struct image depart;
	struct image inter;
	struct image arrivee;
};
*/
COULEUR **allouer_pixels(int hauteur, int largeur)
{
    COULEUR **tab = malloc(hauteur * sizeof(COULEUR *));
    if (!tab) exit(12);

    for (int i = 0; i < hauteur; i++) {
        tab[i] = malloc(largeur * sizeof(COULEUR));
        if (!tab[i]) exit(12);
        //verification
			//printf("Ligne %d allouée\n", i);
    }
    return tab;
}
//verif apres ouverture de fichier, allour_p
struct image lire_fichier (char *nom) {
	FILE *F;
	struct image I;
	F = fopen(nom,"r");
	if (F == NULL) {
		fprintf(stderr, "erreur\n");
		exit(1);
	}
	char format[3];
	if (fscanf(F, "%2s", format) != 1) {
		fprintf(stderr, "Erreur lecture format\n");
		exit(1);
	}	
	if (strcmp(format, "P3") != 0) {
		fprintf(stderr, "Erreur : format non supporté (%s)\n", format);
		exit(1);
	}
	if (fscanf(F, "%d %d", &(I.largeur), &(I.hauteur)) != 2) {
		fprintf(stderr, "Erreur de lecture de la taille de l'image\n");
		exit(1);
	}

	if (fscanf(F, "%d", &(I.range)) != 1) {
		fprintf(stderr, "Erreur de lecture de la valeur max (range)\n");
		exit(1);
	}	
	
	int i,j;
	int R,G,B;
	I.tab = allouer_pixels(I.hauteur, I.largeur);
	//int cpt = 0;
	for (i=0; i<I.hauteur; i++){
		if (!I.tab[i]) exit(12);
		
		for (j=0; j<I.largeur; j++) {
			if (fscanf(F, "%d %d %d", &R, &G, &B) != 3) {
				fprintf(stderr, "Erreur lecture pixel\n");
				exit(1);
			}
			I.tab[i][j] = couleur_RGB(R,G,B);
			//stocker la position de l'image
			
			
			/* verification : 
			 * printf("Pixel [%d][%d] = R:%d G:%d B:%d  -> Couleur: %u\n", i, j, R, G, B, I.tab[i][j]);
			cpt++;
			if (cpt <= 10) {
				printf("Pixel %d: R=%d, G=%d, B=%d\n", cpt, R, G, B);
			}*/
		}
	}
	fclose(F);
	return I;
}

void ecrire_fichier (struct image I, char *nom) {
	FILE *F1;
	F1 = fopen(nom,"w");
	
	if (F1 == NULL) {
		fprintf(stderr,"Erreur\n");
		exit(1); // selon le type de la fonction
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
    // la taille de l'image finale doit etre le max de la largeur et de la hauteur des deux 
    // !!!
	I.tab = allouer_pixels(I.hauteur, I.largeur);
	
    for (int i = 0; i < I.hauteur; i++) {
        for (int j = 0; j < I.largeur; j++) {
			// à verifier les cas  en partant du bord
			//si ça appartient à la première, la deuxième => ex choisir de fuisonner avec un pixel blanc
			//ou au deux
			// ou aucune => pixel blanc 
			//inititaliser les r,g,b à l'exterieur de la boucle 
			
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


void afficher_image(struct image I){

	int largeur = I.largeur;
	int hauteur = I.hauteur;
	
	//init_graphics(largeur, hauteur);
	
	for (int i=0; i<hauteur; i++) {
		for(int j=0; j<largeur; j++) {
            draw_pixel((POINT){j,i}, I.tab[i][j]);
            //debug : 
            //printf("Pixel Couleur: %u\n",I.tab[i][j]);   
							//(0,0) == coin inférieur gauche de la fenêtre 
							// -i == l'inversion verticale // image dans le bon sens
		}	
	}
	//affiche_all();
	//wait_escape();
}

void afficher_deux_images (struct image I1, struct image I2) {
	int space = 30;
	//int largeur_fenetre = I1.largeur + I2.largeur + space;
	//int hauteur_fenetre = (I1.hauteur > I2.hauteur) ? I1.hauteur : I2.hauteur;
	
	//init_graphics(largeur_fenetre, hauteur_fenetre);
	
	for (int i = 0; i<I1.hauteur; i++) {
		for (int j =0; j<I1.largeur; j++) {
			draw_pixel((POINT){j, i}, I1.tab[i][j]);
		}
	}
	
	for (int i = 0; i<I2.hauteur; i++) {
		for (int j =0; j<I2.largeur; j++) {
			draw_pixel((POINT){j + I1.largeur + space, i}, I2.tab[i][j]);
		}
	}	
	
	//affiche_all();
	//wait_escape();
	
}


// ex5.3 = 3) utiliser un struct position pos, dans struct image 

int main() {
	struct image A = lire_fichier(IMAGE_A);
	struct image B = lire_fichier(IMAGE_B);
	
	//afficher_deux_images(A,B);	
	struct image Z = fusion(A,B);

	//ecrire_fichier(Z,"fusion.ppm");
	affiche_auto_off();
	
	init_graphics(Z.largeur, Z.hauteur);
	afficher_image(Z);
	
	
	affiche_all();
	wait_escape();
	
	liberer_image(A);
	liberer_image(B);
	liberer_image(Z);
	
	return 0;
}

//un fichier ppm : stocke une image, hauteur, largeur et range
