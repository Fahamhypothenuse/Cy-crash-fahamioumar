#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"



// FONCTIONS

ChainonAge *creationChainonAge(int age) {

    ChainonAge *p = NULL;
    p = malloc(sizeof(ChainonAge));

    if (p == NULL) {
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


ChainonAge *rechercheAge(ChainonAge *liste, int age) {

    while (liste != NULL) {

        if (liste->age == age) {
            return liste;
        }

        liste = liste->suivant;
    }

    return NULL;
}


ChainonAge *insertionAge(ChainonAge *liste, int age) {

    ChainonAge *p = NULL, *courant = NULL;

    p = creationChainonAge(age);

    if (liste == NULL || age < liste->age) {
        p->suivant = liste;
        return p;
    }

    courant = liste;

    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }

    p->suivant = courant->suivant;
    courant->suivant = p;

    return liste;
}


void actualiserStatsAge(ChainonAge *p, int genre, int type_usager) {

    switch (genre) {
        case 1:
            p->nb_hommes++;
            break;

        case 2:
            p->nb_femmes++;
            break;

        default:
            break;
    }

    switch (type_usager) {
        case 1:
            p->nb_conducteurs++;

            switch (genre) {
                case 1:
                    p->hommes_conducteurs++;
                    break;
                
                case 2:
                    p->femmes_conductrices++;
                    break;

                default:
                    break;
            }
            break;


        case 2:
            p->nb_passagers++;

            switch (genre) {
                case 1:
                    p->hommes_passagers++;
                    break;
                
                case 2:
                    p->femmes_passageres++;
                    break;

                default:
                    break;
            }
            break;


        case 3:
            p->nb_pietons++;

            switch (genre) {
                case 1:
                    p->hommes_pietons++;
                    break;

                case 2:
                    p->femmes_pietonnes++;
                    break;

                default:
                    break;
            }
            break;


        default:
            break;
    }
}


ChainonAge *chargerAgeData(char *nom_fichier) {

    FILE *fichier = NULL;
    ChainonAge *liste = NULL, *p = NULL;
    char ligne[TAILLE_LIGNE];
    int annee, id_accident, id_vehicule, position, type_usager, gravite, genre, annee_naissance;
    int motif, age;

    fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur ouverture du fichier.\n");
        exit(1);
    }

    printf("Fichier ouvert avec succes !\n\nVeuillez patienter.\n");
    
    fgets(ligne, sizeof(ligne), fichier);

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id_accident, &id_vehicule,
                  &position, &type_usager, &gravite, &genre, &annee_naissance, &motif) != 9) {

            printf("Erreur de lecture : %s\n", ligne);
            fclose(fichier);
            exit(1);
        }

        if (annee_naissance == 0) {
            continue;
        }

        if (annee_naissance < 0 || annee_naissance > annee) {
            printf("Erreur : annee de naissance invalde.\n");
            fclose(fichier);
            exit(1);
        }

        age = annee - annee_naissance;
        p = rechercheAge(liste, age);

        if (p == NULL) {
            liste = insertionAge(liste, age);
            p = rechercheAge(liste, age);
        }

        actualiserStatsAge(p, genre, type_usager);
    }

    if (ferror(fichier)) {
    printf("Erreur pendant la lecture du fichier.\n");
    fclose(fichier);
    exit(1);
}

printf("Lecture terminee.\n");
fclose(fichier);
return liste;
}


int effectifAge(ChainonAge *p, int genre, int type_usager) {
    
    switch (genre) {
        case 1:
            switch (type_usager) {
                case 1:
                    return p->hommes_conducteurs;

                case 2:
                    return p->hommes_passagers;

                case 3:
                    return p->hommes_pietons;

                default:
                    return p->nb_hommes;
            }
        

        case 2:
            switch (type_usager) {
                case 1:
                    return p->femmes_conductrices;

                case 2:
                    return p->femmes_passageres;

                case 3:
                    return p->femmes_pietonnes;

                default:
                    return p->nb_femmes;
            }
        

        default:
            switch (type_usager) {
                case 1:
                    return p->nb_conducteurs;

                case 2:
                    return p->nb_passagers;

                case 3:
                    return p->nb_pietons;

                default:
                    return p->nb_conducteurs + p->nb_passagers + p->nb_pietons;
            }
    }    
}


int effectifTotal(ChainonAge *liste, int genre, int type_usager) {

    int total = 0;

    while (liste != NULL) {
        total += effectifAge(liste, genre, type_usager);
        liste = liste->suivant;
    }

    return total;
}


void afficherPyramide(ChainonAge *liste, int genre, int type_usager) {

    int total = effectifTotal(liste, genre, type_usager), effectif;
    float pourcentage;

    if (total == 0) {
        printf("Aucune personne ne correspond aux filtres.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES =====\n\n");

    while (liste != NULL) {

        effectif = effectifAge(liste, genre, type_usager);
        pourcentage = (effectif * 100.0) / total;
        
        if (liste->age == 0) {
            printf("Moins d'un an | ");
        }

        else {
            printf("%3d ans | ", liste->age);
        }

        afficherBarre(pourcentage);
        printf("\n");

        if (liste->age == 0) {
            printf("\n");
        }
        
        liste = liste->suivant;
    }
}


void afficherBarre(float pourcentage) {

    int i;

    for(i = 0 ; i < (int)(pourcentage * 5) ; i++) {
        printf("*");
    }

    printf(" %.2f %%", pourcentage);
}


// Comparaison des hommes et des femmes
void comparerGenres(ChainonAge *liste, int type_usager) {

    int total = effectifTotal(liste, 1, type_usager) + effectifTotal(liste, 2, type_usager);
    float hommes, femmes;

    if (total == 0) {
        printf("Aucune personne ne correspond au filtre.\n");
        return;
    }

    printf("\n===== COMPARAISON DES GENRES =====\n\n");

    while (liste != NULL) {

        hommes = effectifAge(liste, 1, type_usager) * 100.0 / total;
        femmes = effectifAge(liste, 2, type_usager) * 100.0 / total;

        if (liste->age == 0) {
            printf("\nMoins d'un an\n");
        }

        else {
            printf("\n%d ans\n", liste->age);
        }

        printf("Hommes : ");
        afficherBarre(hommes);

        printf("\nFemmes : ");
        afficherBarre(femmes);

        printf("\n");
        liste = liste->suivant;
    }
}


// Comparaison des types d'usagers
void comparerUsagers(ChainonAge *liste, int genre) {

    int total = effectifTotal(liste, genre, 1) + effectifTotal(liste, genre, 2)
              + effectifTotal(liste, genre, 3);
    float conducteurs, passagers, pietons;

    if (total == 0) {
        printf("Aucune personne ne correspond au filtre.\n");
        return;
    }

    printf("\n===== COMPARAISON DES USAGERS =====\n");

    while (liste != NULL) {
        conducteurs = effectifAge(liste, genre, 1) * 100.0 / total;
        passagers = effectifAge(liste, genre, 2) * 100.0 / total;
        pietons = effectifAge(liste, genre, 3) * 100.0 / total;

        printf("\n%d ans\n", liste->age);

        printf("Conducteurs : ");
        afficherBarre(conducteurs);

        printf("\nPassagers   : ");
        afficherBarre(passagers);

        printf("\nPietons     : ");
        afficherBarre(pietons);

        printf("\n");

        liste = liste->suivant;
    }
}


void menuAgeData(ChainonAge *liste) {

    int mode = 1, genre, type_usager;

    while (mode != 0) {

        printf("\n\n===== AGE_DATA =====\n\n");
        printf("1 - Comparaison des genres\n");
        printf("2 - Comparaison des types d'usagers\n");
        printf("3 - Pyramide avec filtres\n");
        printf("0 - Quitter le programme\n");

        if (scanf("%d", &mode) != 1 || mode < 0 || mode > 3) {
            while (((mode = getchar()) != '\n') && (mode != EOF)) {}

            if (mode == EOF) {
               return;
            }
            printf("\033[H\033[2J\n\n\n");
            printf("Erreur : mode invalide.\n");
        }

        else if (mode != 0) {
            printf("\033[H\033[2J\n\n\n");

            genre = 0;
            type_usager = 0;

            if (mode == 2 || mode == 3) {

                printf("\nChoisissez un genre :\n");
                printf("0 - Tous\n");
                printf("1 - Hommes\n");
                printf("2 - Femmes\n");

                if (scanf("%d", &genre) != 1 || genre < 0 || genre > 2) {
                    while (((genre = getchar()) != '\n') && (genre != EOF)) {}

                    if (genre == EOF) {
                    return;
                    }
                    printf("\033[H\033[2J\n\n\n");
                    printf("Erreur : genre invalide.\n");
                }

                else if (mode == 2) {
                    printf("\033[H\033[2J\n\n\n");
                    comparerUsagers(liste, genre);
                }
            }

            if (mode == 1 || (mode == 3 && (genre == 0 || genre == 1 || genre == 2))) {

                printf("\nChoisissez un type d'usager :\n");
                printf("0 - Tous\n");
                printf("1 - Conducteurs\n");
                printf("2 - Passagers\n");
                printf("3 - Pietons\n");

                if (scanf("%d", &type_usager) != 1 || type_usager < 0 || type_usager > 3) {
                    while (((type_usager = getchar()) != '\n') && (type_usager != EOF)) {}

                    if (type_usager == EOF) {
                        return;
                    }
                    printf("\033[H\033[2J\n\n\n");
                    printf("Erreur : type d'usager invalide.\n");
                }

                else if (mode == 1) {
                    printf("\033[H\033[2J\n\n\n");
                    comparerGenres(liste, type_usager);
                }

                else if (mode == 3) {
                    printf("\033[H\033[2J\n\n\n");
                    afficherPyramide(liste, genre, type_usager);
                }    
            }
        }
    }

    printf("\033[H\033[2J\n\n\n");
}


void libererListeAge(ChainonAge *liste) {

    ChainonAge *tmp = NULL;
    while (liste != NULL) {
        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
}
