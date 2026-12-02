#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

Victime *creerVictime(int age, int genre, int gravite){

    Victime *p = malloc(sizeof(Victime));

    if(p == NULL){
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    p->age = age;
    p->genre = genre;
    p->gravite = gravite;
    p->suivant = NULL;

    return p;
}


Vehicule *creerVehicule(int id_vehicule, int motif){

    Vehicule *p = malloc(sizeof(Vehicule));

    if(p == NULL){
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    p->id_vehicule = id_vehicule;
    p->motif = motif;
    p->victimes = NULL;
    p->suivant = NULL;

    return p;
}

pArbre creerArbre(int annee, int id_accident){

    pArbre a = malloc(sizeof(Arbre));

    if(a == NULL){
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    a->elmt = annee * 100000000LL + id_accident;

    a->annee = annee;
    a->id_accident = id_accident;

    a->vehicules = NULL;

    a->equilibre = 0;

    a->fg = NULL;
    a->fd = NULL;

    return a;
}