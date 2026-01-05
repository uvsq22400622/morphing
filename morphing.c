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

int main() {
    // Chargement des images
    
    struct image A = lire_fichier(IMAGE_A);
    struct image B = lire_fichier(IMAGE_B);
    
    if (A.tab == NULL || B.tab == NULL) {
        fprintf(stderr, "Erreur : impossible de lire une des images\n");
        return 1;
    }
	
	int nb_couples = 5;
    struct couple couples[MAX_POINTS];

    // Initialisation des points de base
    
    couples[0].gauche = (POINT){0,0}; couples[0].droit = (POINT){0,0};
    couples[1].gauche = (POINT){A.largeur-1,0}; couples[1].droit = (POINT){B.largeur-1,0};
    couples[2].gauche = (POINT){0,A.hauteur-1}; couples[2].droit = (POINT){0,B.hauteur-1};
    couples[3].gauche = (POINT){A.largeur-1,A.hauteur-1}; couples[3].droit = (POINT){B.largeur-1,B.hauteur-1};
    couples[4].gauche = (POINT){A.largeur/2,A.hauteur/2}; couples[4].droit = (POINT){B.largeur/2,B.hauteur/2};

    // Initialisation graphique
    
    int espace = 300;
    int largeur_fenetre = A.largeur + B.largeur + espace;
    int hauteur_fenetre = (A.hauteur > B.hauteur) ? A.hauteur : B.hauteur;
    
    init_graphics(largeur_fenetre, hauteur_fenetre);
    affiche_auto_off();

	// Selection utilisateur
	
	printf("Sélection des points (clic image gauche / clic image droite) \n");
    selection_points(A, B, espace, &nb_couples, couples);
	
	// Boucle génération des images intermédiaires 
	
	int n = 30; // nbr d'images total
    printf("Génération de %d images intermédiaires...\n", n + 1);
	
	struct TRIANGLE maillage[2000]; // pourquoi 2000 ?
	
	// conversion des point int en double
	struct point_D points_A[MAX_POINTS];
	for (int i=0; i<nb_couples; i++) {
		points_A[i].x = (double)couples[i].gauche.x;
		points_A[i].y = (double)couples[i].gauche.y;
	}
	
    int nb_triangles = generer_triangulation(points_A, nb_couples, maillage);
	printf("Génération de %d triangles.\n", nb_triangles);
	
    for (int k = 0; k <= n; k++) {
        double alpha = (double)k / n;

        // Calcul de la position points intermédiaires (t alpha)
        
        struct point_D points_inter[MAX_POINTS];
        
        for (int i = 0; i < nb_couples; i++) {
            points_inter[i].x = (1.0 - alpha) * couples[i].gauche.x + alpha * couples[i].droit.x;
            points_inter[i].y = (1.0 - alpha) * couples[i].gauche.y + alpha * couples[i].droit.y;
        }

        // Triangulation
        
		struct image Z;
        Z.largeur = A.largeur;
        Z.hauteur = A.hauteur;    
        Z.range = 255;    
        Z.tab = allouer_pixels(Z.hauteur, Z.largeur);
	
        generer_image_intermediaire(A, B, &Z, maillage, nb_triangles, points_inter, couples, alpha);

        // sauvegarde des fichiers images intermediaires
        
        char nom_fichier[128];
        sprintf(nom_fichier, "images_ppm/etape_%02d.ppm", k);
        ecrire_fichier(Z, nom_fichier);
        printf("Fichier %s enregistré.\n", nom_fichier);

        // affichage evolution
        //fill_screen(noir);
        afficher_image(Z, (WIDTH/2) - (Z.largeur/2), 0);
        affiche_all();
        liberer_image(Z);
    }
    
	printf("Cliquez pour quitter\n");
	wait_clic();
		
	
    // Libération de la mémoire
    
    liberer_image(A);
    liberer_image(B);
    
    return 0;
}
