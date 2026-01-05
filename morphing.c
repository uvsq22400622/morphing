//###
// Nom : morphing.c 
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#include "morphing_type.h"
#include "lire_ecrire.h"
#include "afficher.h"
#include "selection_points.h"
#include "triangulation.h"
#include "points.h"

//define max  ?

#define IMAGE_A "/home/laura/L2/IN304/TD/TD05/chat_chien_1.ppm"
#define IMAGE_B "/home/laura/L2/IN304/TD/TD05/chat_chien_2.ppm"

/*
int main() {
    struct image A = lire_fichier(IMAGE_A);
	struct image B = lire_fichier(IMAGE_B);
	
	if (A.tab == NULL || B.tab == NULL) {
        fprintf(stderr, "Erreur : impossible de lire une des images\n");
        return 1;
    }
	
	int espace = 300;
    int largeur_fenetre = A.largeur + B.largeur + espace;
    int hauteur_fenetre = (A.hauteur > B.hauteur) ? A.hauteur : B.hauteur;
	
	init_graphics(largeur_fenetre, hauteur_fenetre); // D'abord initialiser
    affiche_auto_off();
	
	selection_points(A,B,espace);
	
	affiche_all();
	wait_escape();
	liberer_image(A);
	liberer_image(B);
	return 0;
}

*/

int main() {
    // Chargement des images
    struct image A = lire_fichier(IMAGE_A);
    struct image B = lire_fichier(IMAGE_B);
    
    struct couple couples[MAX_POINTS];
    int nb_couples = 0;
    
    if (*nb_couples >= MAX_POINTS) {
		fprintf(stderr, "Nombre maximum de points atteint (%d)\n", MAX_POINTS);
	}
    
    if (A.tab == NULL || B.tab == NULL) {
        fprintf(stderr, "Erreur : impossible de lire une des images\n");
        return 1;
    }

    // Initialisation des variables de fenêtrage
    int espace = 300;
    int largeur_fenetre = A.largeur + B.largeur + espace;
    int hauteur_fenetre = (A.hauteur > B.hauteur) ? A.hauteur : B.hauteur;
    
    init_graphics(largeur_fenetre, hauteur_fenetre);
    affiche_auto_off();

    selection_points(A, B, espace);

    // Points de base
    struct point_D points_inter[MAX_POINTS];
    struct TRIANGLE maillage[1000];
    double alpha = 0.5; 

    for (int i = 0; i < nb_couples; i++) {
        points_inter[i].x = (1.0 - alpha) * couples[i].gauche.x + alpha * couples[i].droit.x;
        points_inter[i].y = (1.0 - alpha) * couples[i].gauche.y + alpha * couples[i].droit.y;
    }

    // Génération du maillage
    int nb_tri = generer_triangulation(points_inter, nb_couples, maillage);

    // On décale les points pour les afficher au centre de la fenêtre (dans l'espace vide)
    for (int i = 0; i < nb_couples; i++) {
        points_inter[i].x += (A.largeur + espace/2) - (A.largeur/2);
    }
    affiche_all();

    printf("Succès : %d triangles générés et affichés.\n", nb_tri);
    wait_clic();
    
    // Libération de la mémoire
    liberer_image(A);
    liberer_image(B);
    
    return 0;
}
