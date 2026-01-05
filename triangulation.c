//###
// Nom : triangulation.c
// stocke et manipule les triangles
// IN304 projet
// 2025/12/23
// Laura Adao
//###

#include "triangulation.h"
#include "points.h"


double determinant( struct point_D a, struct point_D b, struct point_D c) {
	// calcule l'orientation du point P par rapport au segment AB / le point est à gauche ou à droite du segment AB
	return (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
}

int point_dans_triangle( struct point_D p, struct point_D a, struct point_D b, struct point_D c) {
	double d1, d2, d3;
	int a_negatifs, a_positifs;
	
	// teste le point par rapport aux 3 segments du triangles
	
	d1 = determinant(p,a,b);
	d2 = determinant(p,b,c);
	d3 = determinant(p,c,a);
	
	// si signes differents
	a_negatifs = (d1<0) || (d2<0) || (d3<0);
	a_positifs = (d1>0) || (d2>0) || (d3>0);
	
	return !(a_negatifs && a_positifs);

}

int generer_triangulation(struct point_D points[], int nb_points, struct TRIANGLE liste[]) {
	// initialisation 5 premiers triangles
	// 5ème point a l'indice 4 / les coins sont 0,1,2,3
	
	liste[0] = (struct TRIANGLE){4, 0, 1}; // N
	liste[1] = (struct TRIANGLE){4, 1, 3}; // E
	liste[2] = (struct TRIANGLE){4, 3, 2}; // S
	liste[3] = (struct TRIANGLE){4, 2, 0}; // O
	int nb_triangles = 4;
	
	// "casser le triangle"
	
	// on parcourt la liste de points / commencant par 5
	for (int i=5; i<nb_points; i++) {
		// on parcourt les triangles qui existent
		for (int j=0; j<nb_triangles; j++) {
			// on récypère le triangle actuel
			struct TRIANGLE T = liste[j];
			
			// point i dans le triangle formé par T.p1, T.p2, T.p3 ?
			if (point_dans_triangle(points[i], points[T.p1], points[T.p2], points[T.p3])) {
				// memorisation des anciens sommets 
				int A = T.p1;
				int B = T.p2;
				int C = T.p3;
				
				liste[j] = (struct TRIANGLE){i, A, B};
				
				liste[nb_triangles] = (struct TRIANGLE){i, B, C};
				nb_triangles++;
				
				liste[nb_triangles] = (struct TRIANGLE){ i, A, C};
				nb_triangles++;
				
				break; // fini pour le point i
			}
		}
	}
	return nb_triangles;
}

void verifier_triangulation( struct point_D points[], struct TRIANGLE liste[], int nb_triangles) {
	draw_line((POINT){0,0}, (POINT){500,500}, blanc);
	for (int i =0; i<nb_triangles; i++) {
		// recuperation des id des 3 sommets du triangle i
		int id1 = liste[i].p1;
		int id2 = liste[i].p2;
		int id3 = liste[i].p3;
		
		// conversion des coordonnées double en point (int)
		
		POINT a = {(int)points[id1].x, (int)points[id1].y};
		POINT b = {(int)points[id2].x, (int)points[id2].y};
		POINT c = {(int)points[id3].x, (int)points[id3].y};
		
		draw_line(a, b, blanc);
        draw_line(b, c, blanc);
        draw_line(c, a, blanc);
        
        affiche_all();
     }
} 

int calculer_parametres(struct point_D p, struct point_D a, struct point_D b, struct point_D c, double *lambda, double *mu) {
	double det_ABC = determinant(a,b,c);
	
	if (det_ABC == 0) return 0; //triangle plat
	
	// application tègle de cramer
	*lambda = determinant(a,p,c) / det_ABC;
	*mu = determinant(a,b,p) / det_ABC;
	
	if (*lambda >=0 && *mu >= 0 && (*lambda + *mu) <= 1.000001) {
		return 1; // dedans
	}
	return 0;
}

struct point_D calculer_point_source(double L, double M, POINT sA, POINT sB, POINT sC) {
	struct point_D P;
	
	P.x = sA.x + L * (sB.x - sA.x) + M * (sC.x - sA.x);
	P.y = sA.y + L * (sB.y - sA.y) + M * (sC.y - sA.y);
	
	return P;
}

COULEUR melanger_couleurs(COULEUR cA, COULEUR cB, double alpha) {
	int rA = (cA >> 16) & 0xFF;
    int gA = (cA >> 8) & 0xFF;
    int bA = cA & 0xFF;

    int rB = (cB >> 16) & 0xFF;
    int gB = (cB >> 8) & 0xFF;
    int bB = cB & 0xFF;

    int r = (int)((1.0 - alpha) * (double)rA + alpha * (double)rB);
    int g = (int)((1.0 - alpha) * (double)gA + alpha * (double)gB);
    int b = (int)((1.0 - alpha) * (double)bA + alpha * (double)bB);

	return couleur_RGB(r,g,b);	
}

struct TRIANGLE* charger_maillage(const char *nom_fichier, int *nb_triangles) {
    FILE *F = fopen(nom_fichier, "r");
    if (F == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier de maillage %s\n", nom_fichier);
        return NULL;
    }

    // 1. Lire le nombre de triangles
    if (fscanf(F, "%d", nb_triangles) != 1) {
        fprintf(stderr, "Erreur de format dans le fichier de maillage\n");
        fclose(F);
        return NULL;
    }

    // 2. Allouer le tableau de triangles
    struct TRIANGLE *tab = malloc((*nb_triangles) * sizeof(struct TRIANGLE));
    if (tab == NULL) {
        perror("Erreur allocation maillage");
        fclose(F);
        exit(1);
    }

    // 3. Lire chaque triangle (les 3 indices de points)
    for (int i = 0; i < *nb_triangles; i++) {
        if (fscanf(F, "%d %d %d", &tab[i].p1, &tab[i].p2, &tab[i].p3) != 3) {
            fprintf(stderr, "Erreur de lecture du triangle numéro %d\n", i);
            break; 
        }
    }

    fclose(F);
    return tab;
}
