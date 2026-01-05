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



//interface : prevoir bouton sauver et quitter
//			  ignorer les clics sur ses zones

void dessiner_interface( struct image A, struct image B, int espace, int nb_couples, struct couple couples[]) {
	// Fond + Images
	fill_screen(blanc);
	afficher_deux_images(A, B, espace);
	
	int depart_liste_y = 50; 
	int offset_B = A.largeur + espace; // clic dans B ?
	
	// Boutons

	int milieu_espace_x = A.largeur + (espace / 2);
	int x_centre_colonne = milieu_espace_x;
	
	POINT b_hg = {milieu_espace_x -40, HEIGHT -50};
	POINT b_bd = {milieu_espace_x + 40, HEIGHT -10};
	draw_fill_rectangle(b_hg, b_bd, rouge);
	
	POINT b_texte = {milieu_espace_x -30, HEIGHT -35};
	aff_pol("QUITTER", 15, b_texte, blanc);
	
	POINT s_hg = {milieu_espace_x - 45, HEIGHT - 100};
	POINT s_bd = {milieu_espace_x + 45, HEIGHT - 60};
	draw_fill_rectangle(s_hg, s_bd, bleu);
	aff_pol("SAUVER", 12, (POINT){milieu_espace_x - 30, HEIGHT - 85}, blanc);
	
	
	// Titre + ligne
	
	POINT p_titre = {x_centre_colonne -80, depart_liste_y};
	aff_pol("LISTE DES POINTS", 20, p_titre,noir);
	draw_line((POINT) {milieu_espace_x -90, depart_liste_y + 30}, 
			  (POINT){milieu_espace_x + 90, depart_liste_y +30}, noir);
	
	// Liste des coordonées
	
	int max_affichage = 12;
	int debut = (nb_couples > max_affichage) ? (nb_couples - max_affichage) : 0;
		
	for (int i=0; i<nb_couples; i++) {
		char str[100];
		int pos_y = depart_liste_y + 35 + ((i-debut) *25); // ecart de 25 pixels chaque ligne
		
		sprintf(str, "#%d: (%d, %d) | (%d, %d)", i+1, couples[i].gauche.x, couples[i].gauche.y,
													  couples[i].droit.x, couples[i].droit.y);
		COULEUR couleur_texte = (i == nb_couples -1) ? rouge : bleu;
		aff_pol(str, 15, (POINT) {milieu_espace_x -55, pos_y}, couleur_texte);
	}
	
	// Cercles
	printf("DEBUG: Je dessine %d couples\n", nb_couples);
	for (int i=0; i<nb_couples; i++) {
		// dessin image A

		draw_fill_circle(couples[i].gauche, 10, rouge);
		
		POINT clic_texte = {couples[i].gauche.x - 4, couples[i].gauche.y - 10};
		aff_int(i+1,15,clic_texte, blanc);
		
		//dessin image B
		
		POINT B_ecran = {couples[i].droit.x + offset_B, couples[i].droit.y};
		draw_fill_circle(B_ecran, 10, bleu);
		
		POINT clic2_texte = {B_ecran.x -4, B_ecran.y -10};
		aff_int(i+1, 15, clic2_texte, blanc);
		
	}
	
}

void selection_points(struct image A, struct image B, int espace, int *nb_couples, struct couple couples[]) {
	int continuer = 1;
	int offset_B = A.largeur + espace;
	int milieu_espace_x = A.largeur + (espace / 2);

	
	POINT b_hg = {milieu_espace_x -40, HEIGHT -50};
	POINT b_bd = {milieu_espace_x + 40, HEIGHT -10};
		
	while (continuer) {
		
		// Affichage standard
		
		dessiner_interface(A, B, espace, *nb_couples, couples);
		affiche_all();
		
		printf("Cliquez sur l'image de gauche\n");
		POINT clic1 = wait_clic();
				
		// Test pour le premier clic
		if (clic1.x >= b_hg.x && clic1.x <= b_bd.x && clic1.y >= b_hg.y && clic1.y <= b_bd.y) {
			continuer = 0;
		} else if (clic1.x >= milieu_espace_x - 45 && clic1.x <= milieu_espace_x + 45 && clic1.y >= HEIGHT - 100 && clic1.y <= HEIGHT - 60) {
			sauver_couples(couples, *nb_couples, "points.txt", A, B);
		}

		else if (clic1.x < A.largeur && clic1.y <A.hauteur) {
			if (*nb_couples < MAX_POINTS) {
				
				dessiner_interface(A, B, espace, *nb_couples, couples);
								
				draw_fill_circle(clic1, 10, vert);
				
				affiche_all();
				
				printf("Point gauche enregistré, cliquez sur l'image de droite \n");
				POINT clic2 = wait_clic();
				
				if (clic2.x >= b_hg.x && clic2.x <= b_bd.x && clic2.y >= b_hg.y && clic2.y <= b_bd.y) {
					continuer = 0;
				} 				
				if (clic2.x >= offset_B && clic2.x < offset_B + B.largeur && clic2.y < B.hauteur) {
					couples[*nb_couples].gauche.x = clic1.x;
					couples[*nb_couples].gauche.y = clic1.y;
					
					couples[*nb_couples].droit.x = clic2.x - offset_B;
					couples[*nb_couples].droit.y = clic2.y;
					
					(*nb_couples)++;
					
					printf("Couple %d enregistré ! \n", *nb_couples);
					printf("Point enregistré en (%d, %d)\n", couples[*nb_couples-1].gauche.x, couples[*nb_couples-1].gauche.y);
					
					dessiner_interface(A, B, espace, *nb_couples, couples);
                    affiche_all();
				} else {
					printf("Clic raté (hors zone B) ! \n");
				}
			}
			
		}
	
	}
}


    // 4. BLOQUER le programme pour observer le résultat
    /*
    printf("Affichage effectue. Cliquez n'importe ou pour quitter le test.\n");
    wait_clic(); 
	*/
