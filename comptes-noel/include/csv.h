// export au format CSV, separateur ';', une ligne par operation (Hamza)
// renvoient SUCCES, ERR_FICHIER si le fichier ne s'ouvre pas, ERR_PARAMETRE si debut > fin


/*================================================================================*/


#ifndef __CSV_H__
#define __CSV_H__

#include <time.h>
#include "erreur.h"
#include "titulaire.h"
#include "compte.h"
#include "banque.h"

// toutes les operations d'un compte
int exporter_operations_csv(banque b, compte c, const char *chemin_csv);

// operations d'un compte entre debut et fin
int exporter_operations_periode_csv(banque b, 
                                    compte c, 
                                    time_t debut, 
                                    time_t fin,
                                    const char *chemin_csv);

// liste des comptes d'un client
int exporter_comptes_client_csv(banque b, titulaire client, const char *chemin_csv);

#endif
