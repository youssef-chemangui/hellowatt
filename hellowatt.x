struct compte {
    string email<100>;
    string mdp<100>;
    string nom<100>;
    string prenom<100>;
};

struct logement {
    int    id_logement;
    string adresse<100>;
    int    surface;
    int    nb_habitants;
    string email<100>;
};

struct consommation {
    int  id_consommation;
    int  mois;
    int  annee;
    long kwh;
    long euros;
    long co2;
    int  id_logement;
};

struct alerte {
    int  id_alerte;
    long seuil_mensuel;
    long seuil_journalier;
    string email<100>;
};

struct requete_logement {
    int id_logement;
    int mois;
    int annee;
};
program HELLOWATT_PROG {
    version HELLOWATT_VERS {
        void INITIALISER(void) = 1;
        int creer_compte(compte) = 2;
        int se_connecter(compte) = 3;
        int ajouter_logement(logement) = 4;
        int ajouter_consommation(consommation) = 5;
        long consulter_consommation(int) = 6;
        int parametrer_alerte(alerte) = 7;

    } = 1;

} = 567890123;