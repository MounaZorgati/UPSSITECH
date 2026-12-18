// gestion d'un compte bancaire (Mouna)
// sauf indication contraire les fonctions int renvoient SUCCES ou un code de erreur.h


/*================================================================================*/


#ifndef __COMPTE_H__
#define __COMPTE_H__

#include <stdbool.h>
#include "erreur.h"
#include "titulaire.h"

#define TAILLE_IBAN 28     // 27 caracteres + '\0'
#define MAX_TITULAIRES 2   // compte joint

typedef enum {
    COURANT,   // seul type qui peut etre joint
    LIVRET_A,
    PEL
} type_compte;

// iban, type, solde, decouvert, bloque ou non, 1 ou 2 titulaires
typedef struct s_compte *compte;

// l'iban est genere avant par la banque (generer_iban), renvoie NULL si erreur
compte creer_compte(const char *iban, type_compte type, titulaire t, double somme_initiale);
int liberer_compte(compte c);   // ne libere pas les titulaires

// compte joint : seulement pour un compte courant, 2 titulaires max
int ajouter_cotitulaire(compte c, titulaire t);   // ERR_INTERDIT si pas courant ou deja 2
int retirer_cotitulaire(compte c, titulaire t);   // ERR_INTERDIT si c'est le seul titulaire
bool est_titulaire(compte c, titulaire t);

// seules fonctions qui changent le solde (utilisées par les operations)
int crediter_compte(compte c, double montant);   // ERR_INTERDIT si bloque ou plafond depasse
int debiter_compte(compte c, double montant);    // ERR_INTERDIT si bloque, ERR_SOLDE si decouvert depasse

int afficher_compte(compte c);
int afficher_titulaires(compte c);

// regles qui dependent du type de compte (plafond et taux fixes dans compte.c)
// plafond = -1 pour le compte courant (pas de plafond)
double plafond_compte(type_compte type);
double taux_interet(type_compte type);
int definir_decouvert(compte c, double montant);   // courant seulement
int appliquer_interets(compte c);   // ne fait rien sur un compte courant

int bloquer_compte(compte c, bool bloque);   // true = bloquer, false = debloquer
bool est_bloque(compte c);

// lecture des champs (les autres fichiers n'ont pas acces a la structure)
const char *compte_iban(compte c);
type_compte compte_type(compte c);
double compte_solde(compte c);
double compte_decouvert(compte c);
titulaire compte_titulaire(compte c, int i);   // i = 0 ou 1, NULL s'il n'y a pas de 2e titulaire

#endif
