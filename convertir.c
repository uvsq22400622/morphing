//###
// Nom : convertir.c
// IN304 projet
// 2025/12/23
// Laura Adao
//###

#include <stdio.h>
#include <stdlib.h>


void extraire_nom_sans_extension(const char *chemin, char *nom_sans_ext) {
	const char *nom_fichier = chemin;
	int i = 0;
	int id_slash = -1;
	
	while (chemin[i] != '\0') {
		if (chemin[i] == '/') 
			id_slash = i;
		i++;
	}
	
	nom_fichier = (id_slash != -1) ? chemin + id_slash + 1 : chemin;
	
	//enlever l'extension
	i = 0;
    int id_point = -1;
    while (nom_fichier[i] != '\0') {
        if (nom_fichier[i] == '.')
            id_point = i;
        i++;
    }

    int longueur_nom = (id_point != -1) ? id_point : i;

	//copie dans le tableau de sortie 
	for (int j = 0; j < longueur_nom; j++) {
		nom_sans_ext[j] = nom_fichier[j];
	}
	
    nom_sans_ext[longueur_nom] = '\0';
}

int convertir_image(const char *nom_entree){
	// verif pointeur nul
	if (nom_entree == NULL) {
		fprintf(stderr, "Erreur image\n");
		return -1;
	}
	
	FILE *f = fopen(nom_entree, "r");
	if (f == NULL) {
		fprintf(stderr, "Erreur : le fichier %s n'existe pas ou n'est pas accessible\n", nom_entree);
		return -1;
	}
	fclose(f);
	
	//extraire le nom
	char nom_sans_ext[100];
	extraire_nom_sans_extension(nom_entree, nom_sans_ext);
	
	//construire le chemin de sortie
	char chemin_sortie[255];
	snprintf(chemin_sortie, sizeof(chemin_sortie), "images_ppm/%s.ppm", nom_sans_ext);
	
	char cmd[512];
	snprintf(cmd, sizeof(cmd), "convert %s -compress none %s", nom_entree, chemin_sortie);
		//construit la commande
		
		
	int ret = system(cmd);
				//system execute une commande shell
	if (ret != 0) {
		fprintf(stderr,"Erreur commande système\n");
		return -1;
	}
	
	return 0;	
}

/*
int main() {
	int ret = convertir_image("images_src/cheetah.png");
	
	if (ret != 0) {
		fprintf(stderr, "Erreur lors de la conversion\n");
	}	
	return 0;
}
*/
