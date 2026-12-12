#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"



// FONCTIONS

ChainonAge *creationChainonAge(int age) {
    /*

	entrée :
		- int age : l'âge associé au chainon

	sortie :
		- ChainonAge * : un pointeur vers le nouveau chainon créé

	description :

		Cette fonction alloue dynamiquement un chainon de la liste des âges, initialise 
        son âge, met tous ses compteurs (hommes, femmes, conducteurs, passagers, 
        piétons et leurs croisements) à 0 et son pointeur suivant à NULL. 
        
        Si l'allocation échoue, le programme s'arrête.

	*/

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


// Recherche d'un Age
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
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges (triée par âge croissant)
		- int age : l'âge du chainon à insérer

	sortie :
		- ChainonAge * : la tête de la liste après insertion

	description :

		Cette fonction crée un nouveau chainon pour l'âge donné et l'insère à sa place 
        dans la liste, de façon à conserver l'ordre croissant des âges. 
        
        Elle retourne la tête de la liste, qui change si l'insertion se fait au début.

	*/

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
    /*

	entrée :
		- ChainonAge *p : le chainon de l'âge à mettre à jour
		- int genre : le genre de la personne (1 : homme, 2 : femme)
		- int type_usager : le type d'usager (1 : conducteur, 2 : passager, 3 : piéton)

	sortie :
		- aucune

	description :

		Cette procédure incrémente les compteurs du chainon p en fonction du genre et du 
        type d'usager : 
        
        le compteur du genre, le compteur du type d'usager et le compteur croisant les deux.

	*/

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
    /*

	entrée :
		- char *nom_fichier : le nom du fichier CSV à lire

	sortie :
		- ChainonAge * : la tête de la liste chaînée des âges

	description :

		Cette fonction ouvre le fichier, ignore la ligne d'en-tête puis lit chaque ligne. 
        
        Les lignes sans année de naissance sont ignorées.

		Pour les autres, elle calcule l'âge, crée le chainon correspondant s'il n'existe pas 
        encore dans la liste (triée par âge croissant) et met à jour ses statistiques. 
        
        En cas d'erreur, le programme s'arrête.

	*/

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
    /*

	entrée :
		- ChainonAge *p : le chainon d'un âge
		- int genre : le filtre de genre (1 : hommes, 2 : femmes, autre : tous)
		- int type_usager : le filtre de type d'usager (1 : conducteurs, 2 : passagers, 
          3 : piétons, autre : tous)

	sortie :
		- le nombre de personnes de cet âge correspondant aux filtres

	description :

		Cette fonction retourne le compteur du chainon p correspondant à la combinaison 
        de filtres genre et type_usager.

	*/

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
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges
		- int genre : le filtre de genre (1 : hommes, 2 : femmes, autre : tous)
		- int type_usager : le filtre de type d'usager (1 : conducteurs, 2 : passagers, 
          3 : piétons, autre : tous)

	sortie :
		- le nombre total de personnes correspondant aux filtres, tous âges confondus

	description :

		Cette fonction parcourt la liste et additionne l'effectif de chaque âge pour 
        les filtres donnés.

	*/

    int total = 0;

    while (liste != NULL) {
        total += effectifAge(liste, genre, type_usager);
        liste = liste->suivant;
    }

    return total;
}


void afficherPyramide(ChainonAge *liste, int genre, int type_usager) {
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges
		- int genre : le filtre de genre (1 : hommes, 2 : femmes, 0 : tous)
		- int type_usager : le filtre de type d'usager (1 : conducteurs, 2 : passagers,
          3 : piétons, 0 : tous)

	sortie :
		- aucune

	description :

		Cette procédure affiche la pyramide des âges : pour chaque âge, elle calcule 
        le pourcentage de personnes correspondant aux filtres par rapport au total, 
        puis affiche une barre proportionnelle. 
        
        Si aucune personne ne correspond aux filtres, un message est affiché.

	*/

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


// Affichage barre et pourcentage
void afficherBarre(float pourcentage) {

    int i;

    for(i = 0 ; i < (int)(pourcentage * 5) ; i++) {
        printf("*");
    }

    printf(" %.2f %%", pourcentage);
}


void comparerGenres(ChainonAge *liste, int type_usager) {
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges
		- int type_usager : le filtre de type d'usager (1 : conducteurs, 2 : passagers, 
          3 : piétons, 0 : tous)

	sortie :
		- aucune

	description :
		
        Cette procédure affiche, pour chaque âge, deux barres : le pourcentage d'hommes 
        et le pourcentage de femmes (par rapport au total hommes + femmes) correspondant 
        au type d'usager choisi. 
        
        Si aucune personne ne correspond au filtre, un message est affiché.

	*/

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


void comparerUsagers(ChainonAge *liste, int genre) {
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges
		- int genre : le filtre de genre (1 : hommes, 2 : femmes, 0 : tous)

	sortie :
		- aucune

	description :

		Cette procédure affiche, pour chaque âge, trois barres : le pourcentage de 
        conducteurs, de passagers et de piétons (par rapport au total des trois types) 
        correspondant au genre choisi.
		
        Si aucune personne ne correspond au filtre, un message est affiché.

	*/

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
    /*

	entrée :
		- ChainonAge *liste : la liste chaînée des âges

	sortie :
		- aucune

	description :

		Cette procédure affiche le menu du programme age_data : comparaison des genres, 
        comparaison des types d'usagers ou pyramide avec filtres. 
        
        Selon le mode choisi, elle demande à l'utilisateur le genre et/ou le type d'usager, 
        vérifie les saisies puis appelle l'affichage correspondant. 
        
        Elle se répète jusqu'à ce que l'utilisateur saisisse 0 pour quitter.

	*/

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


// Libération de la liste des Ages
void libererListeAge(ChainonAge *liste) {

    ChainonAge *tmp = NULL;
    while (liste != NULL) {
        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
}
