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
	
	int n = 12; 
    printf("Génération de %d images intermédiaires...\n", n + 1);
	printf("DEBUG : Triangulation lancée avec %d points au total.\n", nb_couples);
	
    for (int k = 0; k <= n; k++) {
        // Le ratio alpha va de 0.0 (image A) à 1.0 (image B)
        double alpha = (double)k / n;

        // a. Calcul des points intermédiaires pour cette étape
        struct point_D points_inter[MAX_POINTS];
        for (int i = 0; i < nb_couples; i++) {
            points_inter[i].x = (1.0 - alpha) * couples[i].gauche.x + alpha * couples[i].droit.x;
            points_inter[i].y = (1.0 - alpha) * couples[i].gauche.y + alpha * couples[i].droit.y;
        }

        // b. Triangulation (le maillage s'adapte aux nouveaux points)
        struct TRIANGLE maillage[2000];
        int nb_triangles = generer_triangulation(points_inter, nb_couples, maillage); // !!
		
		struct image Z;
        Z.largeur = A.largeur;
        Z.hauteur = A.hauteur;
		/*
		// Ajoute ça temporairement dans le main après generer_triangulation
		for(int i=0; i<nb_triangles; i++) {
			struct point_D p1 = points_inter[maillage[i].p1];
			struct point_D p2 = points_inter[maillage[i].p2];
			struct point_D p3 = points_inter[maillage[i].p3];

			POINT a = {(int)p1.x, (int)p1.y};
			POINT b = {(int)p2.x, (int)p2.y};
			POINT c = {(int)p3.x, (int)p3.y};
			int offset_x = (largeur_fenetre/2) - (Z.largeur/2);
   
			POINT A_aff = {a.x + offset_x, a.y};
			POINT B_aff = {b.x + offset_x, b.y};
			POINT C_aff = {c.x + offset_x, c.y};
			draw_line(A_aff, B_aff, rouge);
			draw_line(B_aff, C_aff, rouge);
			draw_line(C_aff, A_aff, rouge);
		}
		affiche_all();
		*/
        // c. Création et rendu de l'image Z
        
        Z.tab = allouer_pixels(Z.hauteur, Z.largeur);
	
        generer_image_intermediaire(A, B, &Z, maillage, nb_triangles, points_inter, couples, alpha);

        // d. Sauvegarde automatique de l'étape
        char nom_fichier[128];
        sprintf(nom_fichier, "images_ppm/etape_%02d.ppm", k);
        ecrire_fichier(Z, nom_fichier);
        printf("Fichier %s enregistré.\n", nom_fichier);

        // e. Affichage optionnel pour voir l'évolution
        //fill_screen(noir);
        afficher_image(Z, (WIDTH/2) - (Z.largeur/2), 0);
        affiche_all();

        // f. LIBÉRATION CRUCIALE pour éviter le "corrupted double-linked list"
        liberer_image(Z);
    }
    
	printf("Cliquez pour quitter\n");
	wait_clic();
		
	
    // Libération de la mémoire
    
    liberer_image(A);
    liberer_image(B);
    
    return 0;
}
