// chiffrement XOR des mots de passe et du fichier de sauvegarde (Hamza)


/*================================================================================*/


#ifndef __CHIFFREMENT_H__
#define __CHIFFREMENT_H__

#include <stddef.h>
#include "erreur.h"

#define CLE_CHIFFREMENT 0x5A   // cle XOR utilisee partout dans le programme

// chiffre ou dechiffre un tampon en place avec une cle XOR
// (le resultat peut contenir '\0' : on l'ecrit en hexadecimal dans le JSON)
int chiffrer_xor(char *donnees, size_t taille, char cle);
int dechiffrer_xor(char *donnees, size_t taille, char cle);

// compare un mot de passe tape en clair avec le mot de passe chiffre stocke
int verifier_mdp_chiffre(const char *mdp_clair, const char *mdp_chiffre, char cle);

#endif
