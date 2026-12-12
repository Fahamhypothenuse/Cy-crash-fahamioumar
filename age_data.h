#ifndef AGE_DATA_H

    #define AGE_DATA_H
    #define TAILLE_LIGNE 1024
    

    // STRUCTURES

    typedef struct _chainonage {

        int age;

        int nb_hommes;
        int nb_femmes;

        int nb_conducteurs;
        int nb_passagers;
        int nb_pietons;

        int hommes_conducteurs;
        int hommes_passagers;
        int hommes_pietons;

        int femmes_conductrices;
        int femmes_passageres;
        int femmes_pietonnes;

        struct _chainonage *suivant;

    } ChainonAge;

    

    // PROTOTYPES

    ChainonAge *creationChainonAge(int age);
    ChainonAge *rechercheAge(ChainonAge *liste, int age);
    void actualiserStatsAge(ChainonAge *p, int genre, int type_usager);
    ChainonAge *insertionAge(ChainonAge *liste, int age);
    ChainonAge *chargerAgeData(char *nom_fichier);
    int effectifAge(ChainonAge *p, int genre, int type_usager);
    int effectifTotal(ChainonAge *liste, int genre, int type_usager);
    void afficherPyramide(ChainonAge *liste, int genre, int type_usager);
    void menuAgeData(ChainonAge *liste);
    void libererListeAge(ChainonAge *liste);
    void afficherBarre(float pourcentage);
    void comparerGenres(ChainonAge *liste, int type_usager);
    void comparerUsagers(ChainonAge *liste, int genre);

#endif
