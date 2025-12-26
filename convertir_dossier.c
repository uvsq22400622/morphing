#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>  // pour parcourir les dossiers
#include "convertir.h"

int est_image(const char *nom) {
    return strstr(nom, ".png") != NULL || strstr(nom, ".jpg") != NULL;
}

int main() {
	
	//creation du dossier de sortie 
	system("mkdir -p images_ppm");
					//-p evite une erreur si il existe déjà
	
	DIR *dossier = opendir("images_src"); //ouverture du dossier à parcourir
	if (dossier == NULL) {
		fprintf(stderr, "Erreur : impossible d'ouvrir le dossier images_src\n");
		return 1;
	}
	
    struct dirent *fichier;
    while ((fichier = readdir(dossier)) != NULL) {
        // ignorer "." et ".."
        if (strcmp(fichier->d_name, ".") == 0 || strcmp(fichier->d_name, "..") == 0)
            continue;

        // vérifier si c'est une image
        if (est_image(fichier->d_name)) {
            char chemin_complet[512]; //taille du buffer
            snprintf(chemin_complet, sizeof(chemin_complet), "images_src/%s", fichier->d_name);


            int ret = convertir_image(chemin_complet);
            if (ret != 0) {
                fprintf(stderr, "Erreur lors de la conversion : %s\n", chemin_complet);
            } else {
                printf("Image convertie : %s\n", fichier->d_name);
            }
        }
    }

    closedir(dossier);
    return 0;
}
