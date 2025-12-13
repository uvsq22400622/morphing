//###
// Nom : morphing.c 
// IN304 projet
// 2025/11/12
// Laura Adao
//###

#include "morphing_type.h"
#include "lire_ecrire.h"

// tout les define

#define IMAGE_A "/home/laura/L2/IN304/TD/TD05/chat_chien_1.ppm"
#define IMAGE_B "/home/laura/L2/IN304/TD/TD05/chat_chien_2.ppm"

int main() {
	struct image A = lire_fichier(IMAGE_A);
	struct image B = lire_fichier(IMAGE_B);
	
	struct image Z = fusion(A,B);
	
	ecrire_fichier(Z,"fusion.ppm");
	
	liberer_image(A);
	liberer_image(B);
	liberer_image(Z);
	
	return 0;
}
