/*
 * hellowatt_client.c
 * Menu dynamique : écran connexion/inscription au départ,
 * puis menu complet une fois connecté (sans rubrique compte)
 */

#include "hellowatt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== IDs AUTO-INCRÉMENTÉS ===== */
static int id_logement_counter = 1;
static int id_conso_counter    = 1;
static int id_alerte_counter   = 1;

/* ===== ÉTAT DE CONNEXION ===== */
static char email_connecte[100] = "";
static int  est_connecte        = 0;

/* =========================================== */
/*           ÉCRAN INITIAL : ACCUEIL           */
/* =========================================== */

void ecran_accueil(CLIENT *clnt)
{
    int choix;
    char email[100], mdp[100], nom[100], prenom[100];
    int *result;

    do {
        printf("\n=============================\n");
        printf("     BIENVENUE SUR HELLO WATT\n");
        printf("=============================\n");
        printf("1. Se connecter\n");
        printf("2. Créer un compte\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        if (choix == 1) {

            compte arg;
            printf("\n-- Connexion --\n");
            printf("Email        : "); scanf("%s", email);
            printf("Mot de passe : "); scanf("%s", mdp);

            arg.email  = email;
            arg.mdp    = mdp;
            arg.nom    = "";
            arg.prenom = "";

            result = se_connecter_1(&arg, clnt);
            if (result == (int *) NULL) {
                clnt_perror(clnt, "call failed");
            } else if (*result == 0) {
                strcpy(email_connecte, email);
                est_connecte = 1;
                printf("[CLIENT] Connexion réussie ! Bienvenue %s.\n", email);
            } else {
                printf("[CLIENT] Erreur : email ou mot de passe incorrect.\n");
            }

        } else if (choix == 2) {
            /* --- CRÉER UN COMPTE --- */
            compte arg;
            printf("\n-- Création d'un compte --\n");
            printf("Nom          : "); scanf("%s", nom);
            printf("Prénom       : "); scanf("%s", prenom);
            printf("Email        : "); scanf("%s", email);
            printf("Mot de passe : "); scanf("%s", mdp);

            arg.nom    = nom;
            arg.prenom = prenom;
            arg.email  = email;
            arg.mdp    = mdp;

            result = creer_compte_1(&arg, clnt);
            if (result == (int *) NULL) {
                clnt_perror(clnt, "call failed");
            } else if (*result == 0) {
                printf("[CLIENT] Compte créé avec succès pour %s %s.\n", prenom, nom);
                printf("[CLIENT] Vous pouvez maintenant vous connecter.\n");
            } else if (*result == -1) {
                printf("[CLIENT] Erreur : ce compte existe déjà.\n");
            } else {
                printf("[CLIENT] Erreur lors de la création (code=%d).\n", *result);
            }

        } else if (choix == 0) {
            printf("[CLIENT] Au revoir !\n");
            exit(0);
        } else {
            printf("[CLIENT] Choix invalide.\n");
        }

    } while (!est_connecte); /* boucle jusqu'à connexion réussie */
}

/* =========================================== */
/*             MENU LOGEMENT                   */
/* =========================================== */

void menu_logement(CLIENT *clnt)
{
    int choix;
    int *result;

    printf("\n=== LOGEMENT ===\n");
    printf("1. Ajouter un logement\n");
    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix == 1) {
        logement arg;
        char adresse[100];
        int surface, nb_habitants;

        printf("\n-- Ajout d'un logement --\n");
        printf("Adresse          : "); scanf(" %[^\n]", adresse);
        printf("Surface (m²)     : "); scanf("%d", &surface);
        printf("Nombre habitants : "); scanf("%d", &nb_habitants);

        arg.id_logement  = id_logement_counter;
        arg.adresse      = adresse;
        arg.surface      = surface;
        arg.nb_habitants = nb_habitants;
        arg.email        = email_connecte;

        result = ajouter_logement_1(&arg, clnt);
        if (result == (int *) NULL) {
            clnt_perror(clnt, "call failed");
        } else if (*result == 0) {
            printf("[CLIENT] Logement ajouté (ID=%d) : %s (%d m², %d habitants).\n",
                   id_logement_counter, adresse, surface, nb_habitants);
            id_logement_counter++;
        } else {
            printf("[CLIENT] Erreur lors de l'ajout du logement (code=%d).\n", *result);
        }

    } else {
        printf("[CLIENT] Choix invalide.\n");
    }
}

/* =========================================== */
/*           MENU CONSOMMATION                 */
/* =========================================== */

void menu_consommation(CLIENT *clnt)
{
    int choix;

    printf("\n=== CONSOMMATION ===\n");
    printf("1. Ajouter une consommation\n");
    printf("2. Consulter la consommation d'un logement\n");
    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix == 1) {
        consommation arg;
        int mois, annee, id_log;
        long kwh, euros, co2;
        int *result;

        printf("\n-- Ajout d'une consommation --\n");
        printf("Mois (1-12)  : "); scanf("%d", &mois);
        printf("Année        : "); scanf("%d", &annee);
        printf("kWh          : "); scanf("%ld", &kwh);
        printf("Euros        : "); scanf("%ld", &euros);
        printf("CO2 (kg)     : "); scanf("%ld", &co2);
        printf("ID logement  : "); scanf("%d", &id_log);

        arg.id_consommation = id_conso_counter;
        arg.mois            = mois;
        arg.annee           = annee;
        arg.kwh             = kwh;
        arg.euros           = euros;
        arg.co2             = co2;
        arg.id_logement     = id_log;

        result = ajouter_consommation_1(&arg, clnt);
        if (result == (int *) NULL) {
            clnt_perror(clnt, "call failed");
        } else if (*result == 0) {
            printf("[CLIENT] Consommation ajoutée (ID=%d) : %02d/%d -> %ld kWh, %ld euros, %ld kgCO2.\n",
                   id_conso_counter, mois, annee, kwh, euros, co2);
            id_conso_counter++;
        } else {
            printf("[CLIENT] Erreur lors de l'ajout (code=%d).\n", *result);
        }

    } else if (choix == 2) {
        int id_log;
        long *result;

        printf("\n-- Consultation de la consommation --\n");
        printf("ID logement à consulter : "); scanf("%d", &id_log);

        result = consulter_consommation_1(&id_log, clnt);
        if (result == (long *) NULL) {
            clnt_perror(clnt, "call failed");
        } else if (*result >= 0) {
            printf("[CLIENT] Consommation totale du logement %d : %ld kWh.\n", id_log, *result);
        } else {
            printf("[CLIENT] Erreur lors de la consultation (code=%ld).\n", *result);
        }

    } else {
        printf("[CLIENT] Choix invalide.\n");
    }
}

/* =========================================== */
/*              MENU ALERTES                   */
/* =========================================== */

void menu_alerte(CLIENT *clnt)
{
    int choix;
    int *result;

    printf("\n=== ALERTES ===\n");
    printf("1. Paramétrer une alerte\n");
    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix == 1) {
        alerte arg;
        long seuil_mensuel, seuil_journalier;

        printf("\n-- Paramétrage d'une alerte --\n");
        printf("Seuil mensuel (euros)    : "); scanf("%ld", &seuil_mensuel);
        printf("Seuil journalier (euros) : "); scanf("%ld", &seuil_journalier);

        arg.id_alerte        = id_alerte_counter;
        arg.seuil_mensuel    = seuil_mensuel;
        arg.seuil_journalier = seuil_journalier;
        arg.email            = email_connecte;

        result = parametrer_alerte_1(&arg, clnt);
        if (result == (int *) NULL) {
            clnt_perror(clnt, "call failed");
        } else if (*result == 0) {
            printf("[CLIENT] Alerte paramétrée (ID=%d) : mensuel=%ld euros, journalier=%ld euros.\n",
                   id_alerte_counter, seuil_mensuel, seuil_journalier);
            id_alerte_counter++;
        } else {
            printf("[CLIENT] Erreur lors du paramétrage (code=%d).\n", *result);
        }

    } else {
        printf("[CLIENT] Choix invalide.\n");
    }
}

/* =========================================== */
/*            MENU PRINCIPAL (connecté)        */
/* =========================================== */

void menu_principal(CLIENT *clnt)
{
    int choix;

    do {
        printf("\n=============================\n");
        printf("     HELLO WATT\n");
        printf("Connecté : %s\n", email_connecte);
        printf("=============================\n");
        printf("1. Logement\n");
        printf("2. Consommation\n");
        printf("3. Alertes\n");
        printf("0. Se déconnecter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: menu_logement(clnt);     break;
            case 2: menu_consommation(clnt); break;
            case 3: menu_alerte(clnt);       break;
            case 0:
                est_connecte = 0;
                strcpy(email_connecte, "");
                printf("[CLIENT] Déconnexion réussie.\n");
                break;
            default:
                printf("[CLIENT] Choix invalide.\n");
                break;
        }

    } while (choix != 0);
}

/* =========================================== */
/*                    MAIN                     */
/* =========================================== */

void
hellowatt_prog_1(char *host)
{
    CLIENT *clnt;
    void   *result_1;
    char   *initialiser_1_arg;

#ifndef DEBUG
    clnt = clnt_create(host, HELLOWATT_PROG, HELLOWATT_VERS, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror(host);
        exit(1);
    }
#endif /* DEBUG */

    /* Initialisation automatique au démarrage */
    result_1 = initialiser_1((void*)&initialiser_1_arg, clnt);
    if (result_1 == (void *) NULL) {
        clnt_perror(clnt, "call failed");
    }

    /* Boucle principale : accueil -> menu -> accueil si déconnexion */
    while (1) {
        ecran_accueil(clnt);   /* attend connexion réussie */
        menu_principal(clnt);  /* menu complet sans rubrique compte */
    }

#ifndef DEBUG
    clnt_destroy(clnt);
#endif /* DEBUG */
}

int
main(int argc, char *argv[])
{
    char *host;

    if (argc < 2) {
        printf("usage: %s server_host\n", argv[0]);
        exit(1);
    }
    host = argv[1];
    hellowatt_prog_1(host);
    exit(0);
}