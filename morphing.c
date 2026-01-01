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

//define max  ?

#define IMAGE_A "/home/laura/L2/IN304/TD/TD05/chat_chien_1.ppm"
#define IMAGE_B "/home/laura/L2/IN304/TD/TD05/chat_chien_2.ppm"

int main() {
	struct image A = lire_fichier(IMAGE_A);
	struct image B = lire_fichier(IMAGE_B);
	
	if (A.tab == NULL || B.tab == NULL) {
        fprintf(stderr, "Erreur : impossible de lire une des images\n");
        return 1;
    }
	
	int espace = 10;
    int largeur_fenetre = A.largeur + B.largeur + espace;
    int hauteur_fenetre = (A.hauteur > B.hauteur) ? A.hauteur : B.hauteur;
	
	init_graphics(largeur_fenetre, hauteur_fenetre); // D'abord initialiser
    affiche_auto_off();
	
	selection_points(A,B,espace);
    //afficher_deux_images(A, B, espace);

	//affiche_all();
    //wait_escape();
	
	/*
    // Initialiser la fenêtre graphique
    affiche_auto_off();          // désactive l'affichage automatique
    init_graphics(largeur_fenetre, hauteur_fenetre);

    // Afficher les deux images côte à côte
    afficher_deux_images(A, B, espace);

    // Mettre à jour l'affichage et attendre que l'utilisateur appuie sur Échap
    affiche_all();
    wait_escape();

	
    // Créer l'image fusionnée
    struct image Z = fusion(A, B);
	
    int largeur_fusion = Z.largeur;
    int hauteur_fusion = Z.hauteur;

    init_graphics(largeur_fusion, hauteur_fusion);

    // Afficher l'image fusionnée
    afficher_image(Z);

    // Mise à jour de l'affichage
    affiche_all();
    wait_escape();
	*/
    // Libérer la mémoire
    
    liberer_image(A);
    liberer_image(B);
    //liberer_image(Z);
    
	return 0;
}
