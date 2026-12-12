#ifndef CRASH_DATA_H
    
    #define CRASH_DATA_H
    #define ANNEE_MIN 2005
    #define ANNEE_MAX 2024
    #define ID_MAX 100000000LL
    #define TAILLE_LIGNE 1024


    // STRUCTURES

    typedef struct _victime{

        int age;
        int genre;
        int gravite;
        int type;

        struct _victime *suivant;

    } Victime;


    typedef struct _vehicule{

        int id_vehicule;
        int motif;

        Victime *victimes;

        struct _vehicule *suivant;

    } Vehicule;


    typedef struct _arbre{

        long long elmt;

        int annee;
        int id_accident;

        Vehicule *vehicules;

        int equilibre;

        struct _arbre *fg;
        struct _arbre *fd;

    } Arbre;


    typedef Arbre *pArbre;

    

    // PROTOTYPES

    Victime *creerVictime(int age, int genre, int gravite, int type);
    Vehicule *creerVehicule(int id_vehicule, int motif);
    pArbre creerArbre(int annee, int id_accident);
    int min(int a, int b);
    int max(int a, int b);
    pArbre rotationGauche(pArbre a);
    pArbre rotationDroite(pArbre a);
    pArbre doubleRotationGauche(pArbre a);
    pArbre doubleRotationDroite(pArbre a);
    pArbre equilibrerAVL(pArbre a);
    pArbre insertionAVL(pArbre a, int annee, int id_accident, int *h);
    pArbre rechercheAccident(pArbre a, int annee, int id_accident);
    Vehicule *rechercheVehicule(Vehicule *liste, int id_vehicule);
    Vehicule *ajouterVehicule(Vehicule *liste, int id_vehicule, int motif);
    Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite, int type);
    pArbre chargerCrashData(char *nom_fichier);
    void afficherGenre(int genre);
    void afficherGravite(int gravite);
    void afficherMotif(int motif);
    void afficherType(int type);
    void afficherAccident(pArbre a);
    void menuCrashData(pArbre a);
    void libererVictimes(Victime *liste);
    void libererVehicules(Vehicule *liste);
    void libererAVL(pArbre a);
    
#endif
