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

// Minimum
int min(int a, int b){

    if(a < b){
        return a;
    }

    return b;
}


// Maximum
int max(int a, int b){

    if(a > b){
        return a;
    }

    return b;
}


// Rotation gauche
pArbre rotationGauche(pArbre a){

    pArbre pivot;
    int eq_a, eq_p;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max(eq_p, 0) - 1;

    pivot->equilibre = min(min(eq_a - 2,
                         eq_a + eq_p - 2), eq_p - 1);

    a = pivot;

    return a;
}


// Rotation droite
pArbre rotationDroite(pArbre a){

    pArbre pivot;
    int eq_a, eq_p;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min(eq_p, 0) + 1;

    pivot->equilibre = max(max(eq_a + 2,
                         eq_a + eq_p + 2), eq_p + 1);

    a = pivot;

    return a;
}


// Double rotation gauche
pArbre doubleRotationGauche(pArbre a){

    a->fd = rotationDroite(a->fd);

    return rotationGauche(a);
}


// Double rotation droite
pArbre doubleRotationDroite(pArbre a){

    a->fg = rotationGauche(a->fg);

    return rotationDroite(a);
}


// Equilibrage AVL
pArbre equilibrerAVL(pArbre a){

    if(a->equilibre >= 2){

        if(a->fd->equilibre >= 0){
            return rotationGauche(a);
        }

        else{
            return doubleRotationGauche(a);
        }
    }

    else if(a->equilibre <= -2){

        if(a->fg->equilibre <= 0){
            return rotationDroite(a);
        }

        else{
            return doubleRotationDroite(a);
        }
    }

    return a;
}


// Insertion AVL
pArbre insertionAVL(pArbre a, int annee, int id_accident, int *h){

    long long e = annee * 100000000LL + id_accident;

    if(a == NULL){

        *h = 1;

        return creerArbre(annee, id_accident);
    }

    else if(e < a->elmt){

        a->fg = insertionAVL(a->fg, annee, id_accident, h);

        *h = -*h;
    }

    else if(e > a->elmt){

        a->fd = insertionAVL(a->fd, annee, id_accident, h);
    }

    else{

        *h = 0;

        return a;
    }

    if(*h != 0){

        a->equilibre = a->equilibre + *h;

        a = equilibrerAVL(a);

        if(a->equilibre == 0){
            *h = 0;
        }

        else{
            *h = 1;
        }
    }

    return a;
}


// Recherche d'un accident
pArbre rechercheAccident(pArbre a, int annee, int id_accident){

    long long e = annee * 100000000LL + id_accident;

    while(a != NULL){

        if(e == a->elmt){
            return a;
        }

        else if(e < a->elmt){
            a = a->fg;
        }

        else{
            a = a->fd;
        }
    }

    return NULL;
}
