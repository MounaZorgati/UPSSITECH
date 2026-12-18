// la banque regroupe tout : clients, comptes, operations et demandes
// partie admin et sauvegarde : Mouna / operations et demandes client : Hamza
// sauf indication contraire les fonctions int renvoient SUCCES ou un code de erreur.h


/*================================================================================*/


#ifndef __BANQUE_H__
#define __BANQUE_H__

#include <stdbool.h>
#include <time.h>
#include "erreur.h"
#include "titulaire.h"
#include "compte.h"

typedef enum {
    DEPOT,
    RETRAIT,
    VIREMENT
} type_operation;

// demandes faites par un client, a valider par l'admin
typedef enum {
    DEMANDE_CREATION,
    DEMANDE_MODIFICATION,
    DEMANDE_SUPPRESSION
} type_demande;

typedef enum {
    EN_ATTENTE,
    ACCEPTEE,
    REFUSEE
} statut_demande;

// date, type, montant, iban source et iban destinataire (pour un virement)
// on garde les iban et pas des pointeurs : l'historique reste valable si un compte est supprime
typedef struct s_operation *operation;

// id, type, statut, client, compte concerne (NULL si c'est une creation)
typedef struct s_demande *demande;

// listes des clients, comptes, operations, demandes + mot de passe admin chiffre
typedef struct s_banque *banque;

banque creer_banque(void);   // banque vide, NULL si malloc rate
int liberer_banque(banque b);   // libere aussi tout ce qu'elle contient


/* Comptes (menu admin 1) */
int generer_iban(banque b, char *iban);   // iban doit faire TAILLE_IBAN
int ajouter_compte(banque b, compte c);   // l'iban doit venir de generer_iban
int supprimer_compte(banque b, compte c);   // garde ses operations dans l'historique
compte rechercher_compte(banque b, const char *iban);   // NULL si pas trouve
int afficher_comptes_par_type(banque b, type_compte type);   // renvoie le nb de comptes affiches
int afficher_comptes_titulaire(banque b, titulaire t);   // renvoie le nb de comptes du client
int appliquer_interets_banque(banque b);   // a lancer une fois par an

// pour parcourir tous les comptes depuis un autre fichier (csv.c par exemple)
int nombre_comptes_total(banque b);
compte compte_indice(banque b, int i);


/* Clients (menu admin 2) */
int ajouter_titulaire(banque b, titulaire t);
int supprimer_titulaire(banque b, titulaire t);   // refuse s'il a encore un compte
titulaire rechercher_titulaire(banque b, const char *nom, const char *prenom);
titulaire rechercher_titulaire_id(banque b, int id);   // NULL si pas trouve (pareil au dessus)
int afficher_clients(banque b);   // renvoie le nb de clients


/* Statistiques */
double total_par_type(banque b, type_compte type);
int nombre_comptes(banque b, type_compte type);
int nombre_clients(banque b);
int afficher_statistiques(banque b);


/* Demandes des clients */
int afficher_demande(demande d);
int afficher_demandes(banque b);   // seulement celles EN_ATTENTE
demande rechercher_demande(banque b, int id);   // l'admin choisit la demande par son numero
// pour une modification, l'admin fait le changement dans son menu puis valide
int valider_demande(banque b, demande d);   // statut ACCEPTEE (garde dans la liste)
int refuser_demande(banque b, demande d);   // statut REFUSEE


/* Administration (menu admin 3) */
int verifier_mdp_admin(banque b, const char *mdp);   // SUCCES ou ERR_MDP
int changer_mdp_admin(banque b, const char *ancien, const char *nouveau);


/* Sauvegarde */
// appele a la fermeture du programme, ERR_FICHIER si l'ecriture rate
int exporter_json(banque b, const char *chemin);
// appele au lancement, si le fichier n'existe pas on part d'une banque vide
int importer_json(banque b, const char *chemin);   // b doit etre vide


/* Operations */
// date = date de l'operation (time(NULL) pour maintenant, ou la date lue dans le JSON)
operation creer_operation(type_operation type, double montant, time_t date,
                          const char *iban_source, const char *iban_destinataire);
int liberer_operation(operation op);
int ajouter_operation(banque b, operation op);   // range l'operation dans la banque

// verifient le blocage, le plafond et le decouvert avant d'enregistrer l'operation
int effectuer_depot(banque b, compte c, double montant);
int effectuer_retrait(banque b, compte c, double montant);
// virement : si le credit echoue, on recredite la source (rien n'est perdu)
int effectuer_virement(banque b, compte source, compte destinataire, double montant);

int afficher_operation(operation op);
int afficher_operations_compte(banque b, compte c);
int afficher_operations_periode(banque b, compte c, time_t debut, time_t fin);

type_operation operation_type(operation op);
double operation_montant(operation op);
time_t operation_date(operation op);
const char *operation_source(operation op);
const char *operation_destinataire(operation op);   // NULL si ce n'est pas un virement

// pour parcourir les operations depuis un autre fichier (csv.c par exemple)
int nombre_operations(banque b);
operation operation_indice(banque b, int i);


/* Demandes cote client */
// type_c = type du compte voulu (sert seulement pour une demande de creation)
demande creer_demande(type_demande type, titulaire client, compte c,
                      type_compte type_c, const char *details);
int liberer_demande(demande d);
int ajouter_demande(banque b, demande d);   // met la demande en attente

// le client fait une demande, elle attend la validation de l'admin
int soumettre_demande_creation(banque b, titulaire client, type_compte type);
int soumettre_demande_modification(banque b, titulaire client, compte c, const char *details);
int soumettre_demande_suppression(banque b, titulaire client, compte c);

int afficher_mes_demandes(banque b, titulaire client);
int demande_id(demande d);
type_demande demande_type(demande d);
statut_demande demande_statut(demande d);
titulaire demande_titulaire(demande d);
compte demande_compte(demande d);
type_compte demande_type_compte(demande d);
const char *demande_details(demande d);

#endif
