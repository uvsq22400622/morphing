//###
//###
// Nom : afficher.h
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#include "afficher.h"
#include "uvsqgraphics_2.h"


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

void afficher_deux_images (struct image A, struct image B) {
	int largeur_fenetre = A.largeur + B.largeur;
	int hauteur_fenetre = (A.hauteur > B.hauteur) ? A.hauteur : B.hauteur;


	for (int i = 0; i<A.hauteur; i++) {
		for (int j =0; j<A.largeur; j++) {
			draw_pixel((POINT){j, i}, A.tab[i][j]);
		}
	}
	
	// remplissage zone vide si A.hauteur < hauteur_fenetre
	for (int i = A.hauteur; i < hauteur_fenetre; i++) {
        for (int j = 0; j < A.largeur; j++) {
            draw_pixel((POINT){j, i}, blanc);
        }
    }
	
	for (int i = 0; i < B.hauteur; i++) {
		for (int j = 0; j < B.largeur; j++) { // boucle sur les pixels de l'image 
			draw_pixel((POINT){j + A.largeur, i}, B.tab[i][j]);
				// i j / x y par rapport à la fenetre_graphique
		}
	}
	
	//remplissage "
	for (int i = B.hauteur; i < hauteur_fenetre; i++) {
        for (int j = 0; j < B.largeur; j++) {
            draw_pixel((POINT){j + A.largeur, i}, blanc);
        }
    }
    
}
