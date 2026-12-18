// gestion des clients de la banque (Mouna)
// un client ne connait pas ses comptes : c'est la banque qui fait le lien


/*================================================================================*/


#ifndef __TITULAIRE_H__
#define __TITULAIRE_H__

#include <stdbool.h>
#include "erreur.h"
#include "chiffrement.h"

// un client : id, nom, prenom, adresse, telephone, mot de passe chiffre
typedef struct s_titulaire *titulaire;

// l'id est donné automatiquement, mdp est chiffré avant d'etre stocké
titulaire creer_titulaire(const char *nom, 
                          const char *prenom,
                          const char *adresse, 
                          const char *telephone, 
                          const char *mdp);
                          
// pour importer_json : on garde l'id et le mot de passe deja chiffré du fichier
titulaire charger_titulaire(int id, 
                            const char *nom, 
                            const char *prenom, 
                            const char *adresse,
                            const char *telephone, 
                            const char *mdp_chiffre);
int liberer_titulaire(titulaire t);

// on ne peut changer que l'adresse et le telephone, pas le nom
int modifier_titulaire(titulaire t, const char *adresse, const char *telephone);
int afficher_titulaire(titulaire t);

// mot de passe du client (stocké chiffré)
int verifier_mdp_titulaire(titulaire t, const char *mdp);   // SUCCES ou ERR_MDP

// ERR_MDP si l'ancien mot de passe est faux
int changer_mdp_client(titulaire t, const char *ancien_mdp, const char *nouveau_mdp);

// pour lire les champs depuis les autres fichiers
int titulaire_id(titulaire t);
const char *titulaire_nom(titulaire t);
const char *titulaire_prenom(titulaire t);
const char *titulaire_adresse(titulaire t);
const char *titulaire_telephone(titulaire t);
const char *titulaire_mdp_chiffre(titulaire t);   // pour exporter_json

#endif
