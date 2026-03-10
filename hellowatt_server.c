/*
 * hellowatt_server.c
 * Implémentation des fonctions du service RPC HelloWatt
 * Stockage en mémoire via tableaux statiques
 */

#include "hellowatt.h"
#include <stdio.h>
#include <string.h>

/* ========== STOCKAGE EN MÉMOIRE ========== */

#define MAX_COMPTES       50
#define MAX_LOGEMENTS     50
#define MAX_CONSOMMATIONS 200
#define MAX_ALERTES       50

static compte       comptes[MAX_COMPTES];
static int          nb_comptes = 0;

static logement     logements[MAX_LOGEMENTS];
static int          nb_logements = 0;

static consommation consommations[MAX_CONSOMMATIONS];
static int          nb_consommations = 0;

static alerte       alertes[MAX_ALERTES];
static int          nb_alertes = 0;

static int          connecte = 0;  /* 1 si un utilisateur est connecté */
static char         email_connecte[100] = "";

/* ========== F1 - INITIALISER ========== */

void *
initialiser_1_svc(void *argp, struct svc_req *rqstp)
{
    static char *result = "OK";

    nb_comptes       = 0;
    nb_logements     = 0;
    nb_consommations = 0;
    nb_alertes       = 0;
    connecte         = 0;
    strcpy(email_connecte, "");

    printf("[SERVEUR] Initialisation effectuée.\n");

    return (void *) &result;
}

/* ========== F2 - CRÉER UN COMPTE ========== */

int *
creer_compte_1_svc(compte *argp, struct svc_req *rqstp)
{
    static int result;
    int i;

    /* Vérifier si le compte existe déjà */
    for (i = 0; i < nb_comptes; i++) {
        if (strcmp(comptes[i].email, argp->email) == 0) {
            printf("[SERVEUR] Compte déjà existant : %s\n", argp->email);
            result = -1;
            return &result;
        }
    }

    /* Vérifier la capacité */
    if (nb_comptes >= MAX_COMPTES) {
        printf("[SERVEUR] Capacité maximale de comptes atteinte.\n");
        result = -2;
        return &result;
    }

    /* Ajouter le compte */
    comptes[nb_comptes].email   = strdup(argp->email);
    comptes[nb_comptes].mdp     = strdup(argp->mdp);
    comptes[nb_comptes].nom     = strdup(argp->nom);
    comptes[nb_comptes].prenom  = strdup(argp->prenom);
    nb_comptes++;

    printf("[SERVEUR] Compte créé : %s %s (%s)\n",
           argp->prenom, argp->nom, argp->email);

    result = 0;
    return &result;
}

/* ========== F3 - SE CONNECTER ========== */

int *
se_connecter_1_svc(compte *argp, struct svc_req *rqstp)
{
    static int result;
    int i;

    for (i = 0; i < nb_comptes; i++) {
        if (strcmp(comptes[i].email, argp->email) == 0 &&
            strcmp(comptes[i].mdp,   argp->mdp)   == 0) {

            connecte = 1;
            strcpy(email_connecte, argp->email);
            printf("[SERVEUR] Connexion réussie : %s\n", argp->email);
            result = 0;
            return &result;
        }
    }

    printf("[SERVEUR] Échec de connexion : %s\n", argp->email);
    result = -1;
    return &result;
}

/* ========== F4 - AJOUTER UN LOGEMENT ========== */

int *
ajouter_logement_1_svc(logement *argp, struct svc_req *rqstp)
{
    static int result;
    int i;

    if (!connecte) {
        printf("[SERVEUR] Non connecté.\n");
        result = -1;
        return &result;
    }

    /* Mise à jour si le logement existe déjà */
    for (i = 0; i < nb_logements; i++) {
        if (logements[i].id_logement == argp->id_logement) {
            logements[i].adresse      = strdup(argp->adresse);
            logements[i].surface      = argp->surface;
            logements[i].nb_habitants = argp->nb_habitants;
            logements[i].email        = strdup(argp->email);
            printf("[SERVEUR] Logement mis à jour : id=%d\n", argp->id_logement);
            result = 0;
            return &result;
        }
    }

    /* Ajout nouveau logement */
    if (nb_logements >= MAX_LOGEMENTS) {
        printf("[SERVEUR] Capacité maximale de logements atteinte.\n");
        result = -2;
        return &result;
    }

    logements[nb_logements].id_logement  = argp->id_logement;
    logements[nb_logements].adresse      = strdup(argp->adresse);
    logements[nb_logements].surface      = argp->surface;
    logements[nb_logements].nb_habitants = argp->nb_habitants;
    logements[nb_logements].email        = strdup(argp->email);
    nb_logements++;

    printf("[SERVEUR] Logement ajouté : id=%d, adresse=%s\n",
           argp->id_logement, argp->adresse);

    result = 0;
    return &result;
}

/* ========== F5 - AJOUTER UNE CONSOMMATION ========== */

int *
ajouter_consommation_1_svc(consommation *argp, struct svc_req *rqstp)
{
    static int result;

    if (!connecte) {
        printf("[SERVEUR] Non connecté.\n");
        result = -1;
        return &result;
    }

    if (nb_consommations >= MAX_CONSOMMATIONS) {
        printf("[SERVEUR] Capacité maximale de consommations atteinte.\n");
        result = -2;
        return &result;
    }

    consommations[nb_consommations].id_consommation = argp->id_consommation;
    consommations[nb_consommations].mois            = argp->mois;
    consommations[nb_consommations].annee           = argp->annee;
    consommations[nb_consommations].kwh             = argp->kwh;
    consommations[nb_consommations].euros           = argp->euros;
    consommations[nb_consommations].co2             = argp->co2;
    consommations[nb_consommations].id_logement     = argp->id_logement;
    nb_consommations++;

    printf("[SERVEUR] Consommation ajoutée : logement=%d, %02d/%d, %ld kWh, %ld euros\n",
           argp->id_logement, argp->mois, argp->annee, argp->kwh, argp->euros);

    result = 0;
    return &result;
}

/* ========== F6 - CONSULTER LA CONSOMMATION ========== */

long *
consulter_consommation_1_svc(int *argp, struct svc_req *rqstp)
{
    static long result;
    int i;
    long total_kwh = 0;

    if (!connecte) {
        printf("[SERVEUR] Non connecté.\n");
        result = -1;
        return &result;
    }

    /* Additionner tous les kwh du logement demandé */
    for (i = 0; i < nb_consommations; i++) {
        if (consommations[i].id_logement == *argp) {
            total_kwh += consommations[i].kwh;
        }
    }

    printf("[SERVEUR] Consommation totale logement %d : %ld kWh\n",
           *argp, total_kwh);

    result = total_kwh;
    return &result;
}

/* ========== F7 - PARAMÉTRER UNE ALERTE ========== */

int *
parametrer_alerte_1_svc(alerte *argp, struct svc_req *rqstp)
{
    static int result;
    int i;

    if (!connecte) {
        printf("[SERVEUR] Non connecté.\n");
        result = -1;
        return &result;
    }

    /* Mise à jour si l'alerte existe déjà pour cet utilisateur */
    for (i = 0; i < nb_alertes; i++) {
        if (strcmp(alertes[i].email, argp->email) == 0) {
            alertes[i].seuil_mensuel    = argp->seuil_mensuel;
            alertes[i].seuil_journalier = argp->seuil_journalier;
            printf("[SERVEUR] Alerte mise à jour : %s, mensuel=%ld, journalier=%ld\n",
                   argp->email, argp->seuil_mensuel, argp->seuil_journalier);
            result = 0;
            return &result;
        }
    }

    /* Nouvelle alerte */
    if (nb_alertes >= MAX_ALERTES) {
        printf("[SERVEUR] Capacité maximale d'alertes atteinte.\n");
        result = -2;
        return &result;
    }

    alertes[nb_alertes].id_alerte        = argp->id_alerte;
    alertes[nb_alertes].seuil_mensuel    = argp->seuil_mensuel;
    alertes[nb_alertes].seuil_journalier = argp->seuil_journalier;
    alertes[nb_alertes].email            = strdup(argp->email);
    nb_alertes++;

    printf("[SERVEUR] Alerte paramétrée : %s, mensuel=%ld€, journalier=%ld€\n",
           argp->email, argp->seuil_mensuel, argp->seuil_journalier);

    result = 0;
    return &result;
}