// codes d'erreur communs a tous les fichiers


/*================================================================================*/


#ifndef __ERREUR_H__
#define __ERREUR_H__

// codes de retour des fonctions (0 = ok, negatif = erreur)
#define SUCCES 0
#define ERR_MEMOIRE -1      // malloc raté
#define ERR_PARAMETRE -2    // pointeur NULL, montant negatif...
#define ERR_INTROUVABLE -3  // compte ou client pas trouvé
#define ERR_INTERDIT -4     // compte bloqué, plafond depassé, deja 2 titulaires
#define ERR_FICHIER -5      // probleme avec un fichier
#define ERR_MDP -6          // mauvais mot de passe
#define ERR_SOLDE -7        // solde insuffisant (retrait, virement)


// renvoie un message a afficher pour un code d'erreur
const char *message_erreur(int code);

#endif
