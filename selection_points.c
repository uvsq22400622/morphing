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

struct couple couples[MAX_POINTS];
int nb_couples = 0;

//interface : prevoir bouton sauver et quitter
//			  ignorer les clics sur ses zones


void selection_points(struct image A, struct image B, int espace) {
    // 1. Initialisation du tampon
    fill_screen(blanc);
    afficher_deux_images(A, B, espace);
    draw_fill_rectangle((POINT){WIDTH-110, HEIGHT-40}, (POINT){WIDTH-10, HEIGHT-10}, rouge);
    aff_pol("QUITTER", 12, (POINT){WIDTH-100, HEIGHT-30}, blanc);
	affiche_all();
	
	// ---------------------------------------- code fonctionnel ^^^
	
	printf("cliquez sur l'image de gauche\n");
	POINT clic = wait_clic();
	POINT clic_texte = {clic.x - 4, clic.y - 10};
	
	// verif clic sur image de gauche
	if (clic.x < A.largeur && clic.y <A.hauteur) {
		
		fill_screen(blanc);
		afficher_deux_images(A, B, espace);
		draw_fill_rectangle((POINT){WIDTH-110, HEIGHT-40}, (POINT){WIDTH-10, HEIGHT-10}, rouge);
		aff_pol("QUITTER", 12, (POINT){WIDTH-100, HEIGHT-30}, blanc);
		
		draw_fill_circle(clic, 10, rouge);
		aff_int(1,15,clic_texte,noir);
		
		affiche_all();

		
		printf("Point affiché + images !");
	} else {
		printf("clic en dehors de A\n");
	}
	
	
    // 4. BLOQUER le programme pour observer le résultat
    printf("Affichage effectue. Cliquez n'importe ou pour quitter le test.\n");
    wait_clic(); 
}
