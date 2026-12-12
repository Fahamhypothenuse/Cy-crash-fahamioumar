#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"



// FONCTIONS

void initialiserStats(StatAnnee tab[NB_ANNEES]) {
    int i;

    for (i = 0 ; i < NB_ANNEES ; i++) {
        tab[i].nb_accidents = 0;
        tab[i].nb_indemnes = 0;
        tab[i].nb_morts = 0;
        tab[i].nb_blesses_graves = 0;
        tab[i].nb_blesses_legers = 0;
    }
}


void afficherStatsAnnee(StatAnnee tab[NB_ANNEES], int annee) {

    int indice;

    if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
        printf("Annee invalide.\n");
        return;
    }

    indice = annee - ANNEE_MIN;

    printf("\nStatistiques pour l'annee %d\n", annee);
    printf("Nombre total d'accidents : %d\n", tab[indice].nb_accidents);
    printf("Nombre d'indemnes : %d\n", tab[indice].nb_indemnes);
    printf("Nombres de morts : %d\n", tab[indice].nb_morts);
    printf("Nombres de blesses graves : %d\n", tab[indice].nb_blesses_graves);
    printf("Nombres de blesses legers : %d\n", tab[indice].nb_blesses_legers);
}


void menuYearData(StatAnnee tab[NB_ANNEES]) {

    int annee = ANNEE_MIN;

    while (annee != 0) {

        printf("\n\nQuelle annee voulez-vous regarder ? (%d-%d)\n", ANNEE_MIN, ANNEE_MAX);
        printf("\nOu bien Saisissez 0 pour quitter le programme.\n");    

        if (scanf("%d", &annee) != 1) {
            while (((annee = getchar()) != '\n') && (annee != EOF)) {}
            if (annee == EOF) {
                return;
            }
            }
            printf("\033[H\033[2J\n\n\n");
            printf("Erreur : saisie invalide.\n");
        }

        else if (annee != 0) {
            if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
                while (((annee = getchar()) != '\n') && (annee != EOF)) {}
                if (annee == EOF) {
                    return;
                }

                }
                printf("\033[H\033[2J\n\n\n");
                printf("Erreur : annee invalide.\n");
            }

            else {
                printf("\033[H\033[2J\n\n\n");
                afficherStatsAnnee(tab, annee);
            }    
        }
    }

    printf("\033[H\033[2J\n\n\n");
}


void fusion(Accident *tab, int debut, int milieu, int fin) {

    int i = debut, j = milieu + 1, k = 0;
    Accident *tmp = NULL;

    tmp = malloc((fin - debut + 1) * sizeof(Accident));

    if (tmp == NULL) {
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    while (i <= milieu && j <= fin) {

        if (tab[i].annee < tab[j].annee || (tab[i].annee == tab[j].annee &&
           tab[i].id_accident <= tab[j].id_accident)) {

            tmp[k] = tab[i];
            i++;
        }

        else {
            tmp[k] = tab[j];
            j++;
        }

        k++;
    }

    while (i <= milieu) {
        tmp[k] = tab[i];
        i++;
        k++;
    }

    while (j <= fin) {
        tmp[k] = tab[j];
        j++;
        k++;
    }

    for (i = 0; i < k; i++) {
        tab[debut + i] = tmp[i];
    }

    free(tmp);
}


void triFusion(Accident *tab, int debut, int fin) {
    int milieu;

    if (debut < fin) {
        milieu = (debut + fin) / 2;
        triFusion(tab, debut, milieu);
        triFusion(tab, milieu + 1, fin);
        fusion(tab, debut, milieu, fin);
    }
}


int chargerYearData(char *nom_fichier, StatAnnee statistiques[NB_ANNEES]){
    
    FILE *fichier = NULL;
    int id_accident, id_vehicule, position, type_usager, gravite, genre, annee_naissance, motif;
    int capacite, nb, annee, indice, i;
    char ligne[TAILLE_LIGNE];
    Accident *accidents = NULL, *tmp = NULL;

    fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("Erreur :  impossible d'ouvrir le fichier.\n");
        return 1;
    }

    printf("Fichier ouvert avec succes !\n\nVeuillez patienter.\n");

    fgets(ligne, sizeof(ligne), fichier);
    capacite = TAILLE_LIGNE;
    nb = 0;

    accidents = malloc(capacite * sizeof(Accident));
    if (accidents == NULL) {
        printf("Erreur d'allocation memoire. \n");
        fclose(fichier);
        return 1;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        
        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id_accident, 
            &id_vehicule, &position, &type_usager, &gravite, &genre, 
            &annee_naissance, &motif) != 9) {

            printf("Erreur de lecture : %s\n",ligne);
            fclose(fichier);
            return 1;
        }

        if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
            printf("Erreur : annee invalide.\n");
            fclose(fichier);
            return 1;
        }

        indice = annee - ANNEE_MIN;

        if (nb == capacite) {
            capacite = capacite * 2;
            tmp = realloc(accidents, capacite * sizeof(Accident));

            if (tmp == NULL) {
                printf("Erreur allocation memoire. \n");
                free(accidents);
                fclose(fichier);
                return 1;
            }

            accidents = tmp;
        }

        accidents[nb].annee = annee;
        accidents[nb].id_accident = id_accident;

        nb++;

        switch (gravite) {
            case 1:
                statistiques[indice].nb_indemnes++;
                break;
            
            case 2:
                statistiques[indice].nb_morts++;
                break;
            
            case 3:
                statistiques[indice].nb_blesses_graves++;
                break;

            case 4:
                statistiques[indice].nb_blesses_legers++;
                break;

            default:
                break;
        }
    }

    if (ferror(fichier)) {
    printf("Erreur pendant la lecture du fichier.\n");
    free(accidents);
    fclose(fichier);
    return 1;
}

fclose(fichier);
triFusion(accidents, 0, nb - 1);

    for (i = 0; i < nb; i++) {
        if (i == 0 || accidents[i].annee != accidents[i-1].annee ||
        accidents[i].id_accident != accidents[i-1].id_accident) {

            indice = accidents[i].annee - ANNEE_MIN;
            statistiques[indice].nb_accidents++;
        }
    }

    free(accidents);

    printf("Lecture finie !\n");
    return 0;
}
