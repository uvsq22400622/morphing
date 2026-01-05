//###
// Nom : selection_points.c
// interface graphique, boucle clic + affichage boutons et cercles
// rôle interaction utilisateur
// IN304 projet
// 2025/12/23
// Laura Adao
//###

#include <stdio.h>
#include <stdlib.h>
#include "points.h"
#include "selection_points.h"
#include "afficher.h"
#include <stdbool.h>
#include "uvsqgraphics_2.h"

void dessiner_bouton(int x, int y, int w, int h, COULEUR c, char* texte) {
	POINT sup_gauche = {x -w/2, y -h/2};
	POINT inf_droit = {x + w/2, y + h/2};
	draw_fill_rectangle(sup_gauche, inf_droit, c);
	aff_pol_centre(texte, 15, (POINT){x,y}, blanc);
}
	

void dessiner_interface(struct image A, struct image B, int espace, int nb_couples, struct couple couples[]) {
	// Fonction principale de l'interface, elle gère l'affichage des deux images, des boutons ainsi que la liste des points
	
	// Initialisation
	
	fill_screen(blanc);
	afficher_deux_images(A, B, espace);
	
	int centre_x = A.largeur + (espace/2);
	int offset_B = A.largeur + espace; 
	
	// Boutons

	dessiner_bouton(centre_x, HEIGHT - 30, 100, 40, rouge, "QUITTER");
	dessiner_bouton(centre_x, HEIGHT - 80, 120, 40, bleu, "SAUVEGARDER");
	
	aff_pol_centre( "LISTE DES POINTS", 20, (POINT){centre_x, 50}, noir);
	
	// Liste des coordonées
	
	int max_affichage = 12;
	int debut = (nb_couples > max_affichage) ? (nb_couples - max_affichage) : 0;
		
	for (int i=0; i<nb_couples; i++) {
		if (i>=debut) {
			char str[100];
			int pos_y = 100 + ((i-debut) * 25);
		
			sprintf(str, "#%d: (%d, %d) | (%d, %d)", i+1, couples[i].gauche.x, couples[i].gauche.y,
													  couples[i].droit.x, couples[i].droit.y);
			COULEUR couleur_texte = (i == nb_couples -1) ? rouge : bleu;
			aff_pol(str, 15, (POINT) {centre_x -60, pos_y}, couleur_texte);
		}
	}
	// Cercles
	
	for (int i=0; i<nb_couples; i++) {
		char num[20];
		sprintf(num, "%d", i+1);
		// sur A
		draw_fill_circle(couples[i].gauche, 10, rouge);
		aff_pol_centre(num, 12, couples[i].gauche, blanc);
		
		// sur B
		POINT B_ecran = {couples[i].droit.x + offset_B, couples[i].droit.y};
		draw_fill_circle(B_ecran, 10, bleu);
		aff_pol_centre(num, 12, B_ecran, blanc);
		
	}
	
}

int clic_boutons(POINT c1, int x_centre, int y_centre, int w, int h) {
	return (c1.x >= x_centre -w/2 && c1.x <= x_centre + w/2 && c1.y >= y_centre - h/2 && c1.y <= y_centre +h /2);
}

void selection_points(struct image A, struct image B, int espace, int *nb_couples, struct couple couples[]) {
	int continuer = 1;
	int offset_B = A.largeur + espace;
	int centre_x = A.largeur + (espace / 2);
		
	while (continuer) {
		// Affichage standard
		
		dessiner_interface(A, B, espace, *nb_couples, couples);
		affiche_all();
		
		printf("Cliquez sur l'image de gauche\n");
		POINT c1 = wait_clic();
				
		if (clic_boutons(c1, centre_x, HEIGHT - 30, 100, 40)) {
			continuer = 0;
			continue;
		}
		if (clic_boutons(c1, centre_x, HEIGHT - 80, 120, 40)) {
			sauver_couples(couples, *nb_couples, "points.txt", A, B);
			continue;
		}
		if (c1.x < A.largeur && c1.y <A.hauteur && *nb_couples < MAX_POINTS) {				
			dessiner_interface(A, B, espace, *nb_couples, couples);
								
			draw_fill_circle(c1, 10, vert); // attente du deuxième point
			affiche_all();
				
			printf("Point gauche enregistré, cliquez sur l'image de droite \n");
			POINT c2 = wait_clic();
				
			if (c2.x >= offset_B && c2.x <= offset_B + B.largeur && c2.y < B.hauteur) {
				couples[*nb_couples].gauche.x = c1.x;
				couples[*nb_couples].gauche.y = c1.y;
					
				couples[*nb_couples].droit.x = c2.x - offset_B;
				couples[*nb_couples].droit.y = c2.y;
				
				(*nb_couples)++;
					
				printf("Couple %d enregistré ! \n", *nb_couples);
					
				dessiner_interface(A, B, espace, *nb_couples, couples);
                 affiche_all();
			} else {
					printf("Clic B hors zone = annulation du couple de points. \n");		
			}
		}
	}
}
