// connexion au menu admin ou au menu client (Hamza)


/*================================================================================*/


#ifndef __CONNEXION_H__
#define __CONNEXION_H__

#include "erreur.h"
#include "titulaire.h"
#include "banque.h"

// verifie l'id et le mot de passe du client, renvoie NULL si refuse
titulaire connecter_client(banque b, int id_client, const char *mdp);

// verifie le mot de passe administrateur
int connecter_admin(banque b, const char *mdp);

#endif
