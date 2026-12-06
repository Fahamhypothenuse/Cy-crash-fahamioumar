#ifndef CRASH_DATA_H
#define CRASH_DATA_H

typedef struct Victime{

    int age;
    int genre;
    int gravite;

    struct Victime *suivant;

} Victime;


typedef struct Vehicule{

    int id_vehicule;
    int motif;

    Victime *victimes;

    struct Vehicule *suivant;

} Vehicule;


typedef struct Arbre{

    long long elmt;

    int annee;
    int id_accident;

    Vehicule *vehicules;

    int equilibre;

    struct Arbre *fg;
    struct Arbre *fd;

} Arbre;

typedef Arbre *pArbre;

Victime *creerVictime(int age, int genre, int gravite);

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

#endif
