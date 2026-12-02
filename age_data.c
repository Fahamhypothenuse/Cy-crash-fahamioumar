#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

ChainonAge *creationChainonAge(int age){

    ChainonAge *p = malloc(sizeof(ChainonAge));

    if(p == NULL){
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    p->age = age;

    p->nb_hommes = 0;
    p->nb_femmes = 0;

    p->nb_conducteurs = 0;
    p->nb_passagers = 0;
    p->nb_pietons = 0;

    p->hommes_conducteurs = 0;
    p->hommes_passagers = 0;
    p->hommes_pietons = 0;

    p->femmes_conductrices = 0;
    p->femmes_passageres = 0;
    p->femmes_pietonnes = 0;

    p->suivant = NULL;

    return p;
}
ChainonAge *rechercheAge(ChainonAge *liste, int age){

    while(liste != NULL){

        if(liste->age == age){
            return liste;
        }

        liste = liste->suivant;
    }

    return NULL;
}

ChainonAge *insertionAge(ChainonAge *liste, int age){

    ChainonAge *p = creationChainonAge(age);

    if(liste == NULL || age < liste->age){

        p->suivant = liste;

        return p;
    }

    ChainonAge *courant = liste;

    while(courant->suivant != NULL &&
          courant->suivant->age < age){

        courant = courant->suivant;
    }

    p->suivant = courant->suivant;

    courant->suivant = p;

    return liste;
}

void actualiserStatsAge(ChainonAge *p, int genre, int type_usager){

    if(genre == 1){
        p->nb_hommes++;
    }
    else if(genre == 2){
        p->nb_femmes++;
    }

    if(type_usager == 1){
        p->nb_conducteurs++;

        if(genre == 1){
            p->hommes_conducteurs++;
        }
        else if(genre == 2){
            p->femmes_conductrices++;
        }
    }

    else if(type_usager == 2){
        p->nb_passagers++;

        if(genre == 1){
            p->hommes_passagers++;
        }
        else if(genre == 2){
            p->femmes_passageres++;
        }
    }

    else if(type_usager == 3){
        p->nb_pietons++;

        if(genre == 1){
            p->hommes_pietons++;
        }
        else if(genre == 2){
            p->femmes_pietonnes++;
        }
    }
}

ChainonAge *chargerAgeData(char *nom_fichier){

    FILE *fichier = fopen(nom_fichier, "r");

    if(fichier == NULL){
        printf("Erreur ouverture du fichier.\n");
        exit(1);
    }

    ChainonAge *liste = NULL;

    char ligne[1024];

    fgets(ligne, sizeof(ligne), fichier);

    while(fgets(ligne, sizeof(ligne), fichier) != NULL){

        int annee;
        int id_accident;
        int id_vehicule;
        int position;
        int type_usager;
        int gravite;
        int genre;
        int annee_naissance;
        int motif;

        if(sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                  &annee, &id_accident, &id_vehicule,
                  &position, &type_usager, &gravite,
                  &genre, &annee_naissance, &motif) != 9){

            printf("Erreur de lecture : %s\n", ligne);
            fclose(fichier);
            exit(1);
        }

        if(annee_naissance == 0){
            continue;
        }
        if(annee_naissance < 0 || annee_naissance > annee){
            printf("Erreur : annee de naissance invalde.\n");
            fclose(fichier);
            exit(1);
        }

        int age = annee - annee_naissance;

        ChainonAge *p = rechercheAge(liste, age);

        if(p == NULL){

            liste = insertionAge(liste, age);

            p = rechercheAge(liste, age);
        }

        actualiserStatsAge(p, genre, type_usager);
    }

    fclose(fichier);

    return liste;


}

int effectifAge(ChainonAge *p, int genre, int type_usager){

    if(genre == 1){

        if(type_usager == 1){
            return p->hommes_conducteurs;
        }
        if(type_usager == 2){
            return p->hommes_passagers;
        }
        if(type_usager == 3){
            return p->hommes_pietons;
        }

        return p->nb_hommes;
    }

    if(genre == 2){

        if(type_usager == 1){
            return p->femmes_conductrices;
        }
        if(type_usager == 2){
            return p->femmes_passageres;
        }
        if(type_usager == 3){
            return p->femmes_pietonnes;
        }

        return p->nb_femmes;
    }

    if(type_usager == 1){
        return p->nb_conducteurs;
    }
    if(type_usager == 2){
        return p->nb_passagers;
    }
    if(type_usager == 3){
        return p->nb_pietons;
    }

    return p->nb_conducteurs + p->nb_passagers + p->nb_pietons;
}


int effectifTotal(ChainonAge *liste, int genre, int type_usager){

    int total = 0;

    while(liste != NULL){

        total += effectifAge(liste, genre, type_usager);

        liste = liste->suivant;
    }

    return total;
}

void afficherPyramide(ChainonAge *liste, int genre, int type_usager){

    int total = effectifTotal(liste, genre, type_usager);

    if(total == 0){
        printf("Aucune personne ne correspond aux filtres.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES =====\n");

    while(liste != NULL){

        int effectif = effectifAge(liste, genre, type_usager);

        float pourcentage = (effectif * 100.0) / total;

        printf("%3d ans | ", liste->age);

        for(int i = 0; i < (int)(pourcentage * 5); i++){
            printf("*");
        }

        printf(" %.2f %%\n", pourcentage);

        liste = liste->suivant;
    }
}

void menuAgeData(ChainonAge *liste){

    int choix = 1;
    int genre;
    int type_usager;

    while(choix == 1){

        printf("\n===== AGE_DATA =====\n");

        printf("\nChoisissez un genre :\n");
        printf("0 - Tous\n");
        printf("1 - Hommes\n");
        printf("2 - Femmes\n");

        if(scanf("%d", &genre) != 1 || genre < 0 || genre > 2){
            printf("Erreur : genre invalide.\n");
            return;
        }

        printf("\nChoisissez un type d'usager :\n");
        printf("0 - Tous\n");
        printf("1 - Conducteurs\n");
        printf("2 - Passagers\n");
        printf("3 - Pietons\n");

        if(scanf("%d", &type_usager) != 1 ||
           type_usager < 0 || type_usager > 3){
            printf("Erreur : type d'usager invalide.\n");
            return;
        }

        afficherPyramide(liste, genre, type_usager);

        printf("\nVoulez-vous consulter d'autres statistiques ?\n");
        printf("1 - Oui\n");
        printf("0 - Non\n");

        if(scanf("%d", &choix) != 1 || choix < 0 || choix > 1){
            printf("Erreur : choix invalide.\n");
            return;
        }
    }
}

void libererListeAge(ChainonAge *liste){

    ChainonAge *tmp;

    while(liste != NULL){

        tmp = liste;

        liste = liste->suivant;

        free(tmp);
    }
}

int min(int a, int b){
    if(a < b){
        return a;
    }
    return b;
}

int max(int a, int b){
    if(a > b){
        return a;
    }
    return b;
}

pArbre rotationgauche(pArbre a){
    int ea, eq;
    pArbre pivot;

    pivot= a->fd
    a->fd= pivot->fg
    pivot->fg = a

    ea= a->equilibre
    ep=pivot->equilibre

    a->equilibre = ea -max(0,ep)-1
    


}