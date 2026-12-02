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

#endif