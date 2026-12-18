# Gestion de comptes bancaires

Système de gestion de comptes bancaires en C (Linux), réalisé en binôme par **Mouna Zorgati** et **Hamza MOUSSAOUI--PEREZ** dans le cadre du projet de programmation de 2e année CPI à UPSSITECH (2026-2027).

Le programme gère les clients d'une banque et leurs comptes (compte courant, Livret A, PEL), avec un espace administrateur et un espace client. Les données sont chargées depuis un fichier JSON au lancement et sauvegardées à la fermeture.

## Fonctionnalités

**Espace administrateur** (protégé par mot de passe)
- créer, rechercher, bloquer et supprimer des comptes
- ajouter, modifier et supprimer des clients
- valider ou refuser les demandes des clients
- statistiques (nombre de comptes, total par type de compte)
- changer le mot de passe administrateur

**Espace client** (identifiant + mot de passe)
- consulter ses comptes et leur solde
- dépôt, retrait et virement
- historique des opérations, sur une période donnée
- export des opérations au format CSV
- demander la création, la modification ou la suppression d'un compte
- changer son mot de passe

**Règles gérées**
- compte joint possible seulement pour un compte courant (2 titulaires maximum)
- plafond pour le Livret A et le PEL, découvert autorisé pour le compte courant
- intérêts annuels selon le type de compte
- mots de passe et sauvegarde chiffrés (XOR)

## Organisation du code

Chaque module a son fichier `.h` dans `include/` et son `.c` dans `src/`. Les structures sont opaques : leurs champs ne sont visibles que dans le `.c`, les autres fichiers passent par des fonctions d'accès.

| Fichier | Rôle |
|---|---|
| `erreur.h` | codes de retour communs (`SUCCES`, `ERR_MEMOIRE`, `ERR_SOLDE`...) |
| `chiffrement.h` | chiffrement XOR des mots de passe et de la sauvegarde |
| `titulaire.h` | clients de la banque |
| `compte.h` | comptes bancaires (solde, plafond, découvert, blocage, compte joint) |
| `banque.h` | la banque : comptes, clients, opérations, demandes, sauvegarde JSON |
| `connexion.h` | connexion à l'espace admin ou client |
| `csv.h` | export des opérations et des comptes en CSV |

Les dépendances vont dans un seul sens : la banque connaît les comptes et les clients, mais un client ne connaît pas la banque.

Les fonctions renvoient `SUCCES` (0) ou un code d'erreur négatif défini dans `erreur.h`.

## Compilation

Il faut `gcc` et `make`.

```sh
make        # compile l'executable ./banque
make clean  # supprime les fichiers compiles
```

## Utilisation

```sh
./banque
```

Un menu s'affiche pour choisir l'espace administrateur ou l'espace client.

## Avancement

- [x] Conception : fichiers `.h` (structures et prototypes)
- [ ] Code des modules (`.c`)
- [ ] Menus admin et client
- [ ] Sauvegarde JSON et export CSV
- [ ] Tests

## Auteurs

- **Mouna** : structures, comptes, clients, sauvegarde JSON, menu administrateur
- **Hamza** : opérations, demandes clients, connexion, chiffrement, export CSV, menu client
