#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"



// FONCTIONS

Victime *creerVictime(int age, int genre, int gravite, int type) {
    Victime *p = NULL;
    p = malloc(sizeof(Victime));

    if (p == NULL) {
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    p->age = age;
    p->genre = genre;
    p->gravite = gravite;
    p->type = type;
    p->suivant = NULL;

    return p;
}


Vehicule *creerVehicule(int id_vehicule, int motif) {

    Vehicule *p = NULL;
    p = malloc(sizeof(Vehicule));

    if (p == NULL) {
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    p->id_vehicule = id_vehicule;
    p->motif = motif;
    p->victimes = NULL;
    p->suivant = NULL;

    return p;
}

pArbre creerArbre(int annee, int id_accident) {
    pArbre a = NULL;
    a = malloc(sizeof(Arbre));

    if (a == NULL) {
        printf("Erreur allocation memoire.\n");
        exit(1);
    }

    a->elmt = annee * ID_MAX + id_accident;
    a->annee = annee;
    a->id_accident = id_accident;
    a->vehicules = NULL;
    a->equilibre = 0;

    a->fg = NULL;
    a->fd = NULL;
    return a;
}


// Minimum
int min(int a, int b) {

    if (a < b) {
        return a;
    }
    return b;
}


// Maximum
int max(int a, int b) {

    if (a > b) {
        return a;
    }
    return b;
}


// Rotation gauche
pArbre rotationGauche(pArbre a) {

    pArbre pivot = NULL;
    int eq_a, eq_p;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max(eq_p, 0) - 1;
    pivot->equilibre = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

    a = pivot;
    return a;
}


// Rotation droite
pArbre rotationDroite(pArbre a) {

    pArbre pivot = NULL;
    int eq_a, eq_p;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min(eq_p, 0) + 1;

    pivot->equilibre = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);

    a = pivot;
    return a;
}


// Double rotation gauche
pArbre doubleRotationGauche(pArbre a) {

    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}


// Double rotation droite
pArbre doubleRotationDroite(pArbre a){

    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}


// Equilibrage AVL
pArbre equilibrerAVL(pArbre a) {

    if (a->equilibre >= 2) {

        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }

        else {
            return doubleRotationGauche(a);
        }
    }

    else if (a->equilibre <= -2) {

        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }

        else {
            return doubleRotationDroite(a);
        }
    }

    return a;
}


// Insertion AVL
pArbre insertionAVL(pArbre a, int annee, int id_accident, int *h) {

    long long e = annee * ID_MAX + id_accident;

    if (a == NULL) {
        *h = 1;
        return creerArbre(annee, id_accident);
    }

    else if (e < a->elmt) {
        a->fg = insertionAVL(a->fg, annee, id_accident, h);
        *h = -*h;
    }

    else if (e > a->elmt) {
        a->fd = insertionAVL(a->fd, annee, id_accident, h);
    }

    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {

        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);

        if (a->equilibre == 0) {
            *h = 0;
        }

        else {
            *h = 1;
        }
    }

    return a;
}


// Recherche d'un accident
pArbre rechercheAccident(pArbre a, int annee, int id_accident) {

    long long e = annee * ID_MAX + id_accident;

    while (a != NULL) {

        if (e == a->elmt) {
            return a;
        }

        else if (e < a->elmt) {
            a = a->fg;
        }

        else {
            a = a->fd;
        }
    }

    return NULL;
}


// Recherche d'un vehicule
Vehicule *rechercheVehicule(Vehicule *liste, int id_vehicule) {

    while (liste != NULL) {

        if (liste->id_vehicule == id_vehicule) {
            return liste;
        }

        liste = liste->suivant;
    }

    return NULL;
}


// Ajout d'un vehicule en debut de liste
Vehicule *ajouterVehicule(Vehicule *liste, int id_vehicule, int motif) {

    Vehicule *p = NULL;
    p = creerVehicule(id_vehicule, motif);
    p->suivant = liste;
    return p;
}


// Ajout d'une victime en debut de liste
Victime *ajouterVictime(Victime *liste, int age, int genre, int gravite, int type) {

    Victime *p = NULL;
    p = creerVictime(age, genre, gravite, type);
    p->suivant = liste;
    return p;
}


// Chargement des accidents
pArbre chargerCrashData(char *nom_fichier) {

    FILE *fichier = NULL;
    Vehicule *v = NULL;
    pArbre a = NULL, accident = NULL;
    char ligne[TAILLE_LIGNE];
    int annee, id_accident, id_vehicule, position, type, gravite, genre, annee_naissance;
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
                  &position, &type, &gravite, &genre, &annee_naissance, &motif) != 9) {

            printf("Erreur de lecture : %s\n", ligne);
            fclose(fichier);
            exit(1);
        }

        if (annee < ANNEE_MIN || annee > ANNEE_MAX || id_accident < 0 || id_accident >= ID_MAX) {
            printf("Erreur : identifiant ou annee invalide.\n");
            fclose(fichier);
            exit(1);
        }

        if (annee_naissance < 0 || annee_naissance > annee) {
            printf("Erreur : annee de naissance invalide.\n");
            fclose(fichier);
            exit(1);
        }

        if (annee_naissance == 0) {
            age = -1;
        }

        else {
            age = annee - annee_naissance;
        }

        accident = rechercheAccident(a, annee, id_accident);

        if (accident == NULL) {
            int h = 0;
            a = insertionAVL(a, annee, id_accident, &h);
            accident = rechercheAccident(a, annee, id_accident);
        }

        v = rechercheVehicule(accident->vehicules, id_vehicule);

        if (v == NULL) {
            accident->vehicules = ajouterVehicule(accident->vehicules, id_vehicule, motif);
            v = accident->vehicules;
        }

        v->victimes = ajouterVictime(v->victimes, age, genre, gravite, type);
    }

    if (ferror(fichier)) {
        printf("Erreur pendant la lecture du fichier.\n");
        fclose(fichier);
        exit(1);
    }

    fclose(fichier);
    printf("Chargement des accidents termine.\n");
    return a;
}


// Affichage du genre
void afficherGenre (int genre) {

    switch (genre) {
        case 1:
            printf("Homme");
            break;

        case 2:
            printf("Femme");
            break;

        default:
            printf("Non renseigne");
            break;
    }
}


// Affichage de la gravite
void afficherGravite(int gravite) {

    switch (gravite) {
        case 1:
            printf("Indemne");
            break;
        
        case 2:
            printf("Decede");
            break;
        
        case 3:
            printf("Blesse grave");
            break;
        
        case 4:
            printf("Blesse leger");
            break;
        
        default:
            printf("Non renseigne");
            break;
    }
}


// Affichage du motif du trajet

void afficherMotif(int motif) {

    switch (motif) {
        case 1:
            printf("Domicile - Travail");
            break;

        case 2:
            printf("Domicile - Ecole");
            break;

        case 3:
            printf("Courses");
            break;

        case 4:
            printf("Deplacement professionnel");
            break;

        case 5:
            printf("Loisirs");
            break;

        default:
            if (motif >= 6) {
                printf("Autre");
            }
            else {
                printf("Non renseigne");
            }
            break;
    }
}



// Affichage du type de victime
void afficherType(int type) {

    switch (type) {
        case 1:
            printf("Conducteur");
            break;
        
        case 2:
            printf("Passager");
            break;

        case 3:
            printf("Piéton");
            break;
        
        default:
            printf("Non relevé");
            break;
    }
}


// Affichage d'un accident
void afficherAccident(pArbre a) {
    Vehicule *v = NULL;
    int tid, tmotif, numero;
    Victime *tvictimes = NULL, *p = NULL;

    if (a == NULL) {
        printf("Accident introuvable.\n");
        return;
    }

    printf("\n===== INFORMATIONS ACCIDENT =====\n\n");
    printf("Annee : %d\n", a->annee);
    printf("Identifiant : %08d\n", a->id_accident);

    v = a->vehicules;

    while (v != NULL) {
        if (v->suivant != NULL) {
            if (v->id_vehicule > (v->suivant)->id_vehicule) {
                tid = v->id_vehicule;
                tmotif = v->motif;
                tvictimes = v->victimes;

                v->id_vehicule = (v->suivant)->id_vehicule;
                v->motif = (v->suivant)->motif;
                v->victimes = (v->suivant)->victimes;

                (v->suivant)->id_vehicule = tid;
                (v->suivant)->motif = tmotif;
                (v->suivant)->victimes = tvictimes;

                v = a->vehicules;
            }

            else {
                v = v->suivant;
            }
        }

        else {
            v = v->suivant;
        }
    }

    v = a->vehicules;
    
    while (v != NULL) {

        printf("\n------------------------------\n\n");
        printf("Identifiant vehicule : %d\n", v->id_vehicule);
        printf("Motif du trajet : ");
        afficherMotif(v->motif);
        printf("\n");

        p = v->victimes;
        numero = 1;

        while (p != NULL) {
            printf("\nVictime %d\n", numero);

            switch (p->age) {
                case -1:
                    printf("Age : Non renseigne\n");
                    break;
                
                case 0:
                    printf("Age : Moins d'un an\n");
                    break;
                
                default:
                    printf("Age : %d ans\n", p->age);
                    break;
            }

            printf("Genre : ");
            afficherGenre(p->genre);
            printf("\nGravite : ");
            afficherGravite(p->gravite);
            printf("\nType : ");
            afficherType(p->type);
            printf("\n");

            numero++;
            p = p->suivant;
        }
        
        v = v->suivant;
    }
}


void menuCrashData(pArbre a) {

    int annee = ANNEE_MIN, id_accident;
    pArbre accident = NULL;

    while (annee != 0) {

        printf("\n\n\n===== CRASH_DATA =====\n\n");
        printf("Saisissez l'Annee de l'accident (%d-%d)\n", ANNEE_MIN, ANNEE_MAX);
        printf("Ou bien 0 pour quitter le programme.\n\n");

        if (scanf("%d", &annee) != 1 || (annee < ANNEE_MIN && annee != 0) || annee > ANNEE_MAX) {
            while (((annee = getchar()) != '\n') && (annee != EOF)) {}

            if (annee == EOF) {
                return;
            }
            printf("\033[H\033[2J\n\n\n");
            printf("Erreur : annee invalide.\n");
        }

        else if (annee != 0) {
            printf("Identifiant de l'accident : ");

            if (scanf("%d", &id_accident) != 1 || id_accident < 0 || id_accident >= ID_MAX) {
               while (((id_accident = getchar()) != '\n') && (id_accident != EOF)) {}

               if (id_accident == EOF) {
                   return;
               }
                }
                printf("\033[H\033[2J\n\n\n");
                printf("Erreur : identifiant invalide.\n");
            }

            else {
                printf("\033[H\033[2J\n\n\n");
                accident = rechercheAccident(a, annee, id_accident);
                afficherAccident(accident);
            }
        }
    }

    printf("\033[H\033[2J\n\n\n");
}


// Liberation des victimes
void libererVictimes(Victime *liste) {

    Victime *tmp = NULL;

    while (liste != NULL) {

        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
}


// Liberation des vehicules
void libererVehicules(Vehicule *liste) {

    Vehicule *tmp = NULL;

    while (liste != NULL) {

        tmp = liste;
        liste = liste->suivant;
        libererVictimes(tmp->victimes);
        free(tmp);
    }
}


// Liberation de l'AVL
void libererAVL(pArbre a) {

    if (a != NULL) {
        libererAVL(a->fg);
        libererAVL(a->fd);
        libererVehicules(a->vehicules);
        free(a);
    }
}
