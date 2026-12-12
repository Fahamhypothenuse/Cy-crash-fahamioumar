#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"



// FONCTIONS

Victime *creerVictime(int age, int genre, int gravite, int type) {
    /*

	entrée :
		- int age : l'âge de la victime (-1 si non renseigné)
		- int genre : le genre de la victime (1 : homme, 2 : femme)
		- int gravite : la gravité des blessures (1 à 4)
		- int type : le type d'usager (1 : conducteur, 2 : passager, 3 : piéton)

	sortie :
		- Victime * : un pointeur vers la nouvelle victime créée

	description :

		Cette fonction alloue dynamiquement une structure Victime, initialise ses champs
        avec les valeurs passées en paramètre et met son pointeur suivant à NULL. 
        
        Si l'allocation échoue, le programme s'arrête.

	*/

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
    /*

	entrée :
		- int id_vehicule : l'identifiant du véhicule
		- int motif : le motif du trajet (1 à 6)

	sortie :
		- Vehicule * : un pointeur vers le nouveau véhicule créé

	description :

		Cette fonction alloue dynamiquement une structure Vehicule, initialise son 
        identifiant et son motif, et met sa liste de victimes ainsi que son pointeur 
        suivant à NULL. 
        
        Si l'allocation échoue, le programme s'arrête.

	*/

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
    /*

	entrée :
		- int annee : l'année de l'accident
		- int id_accident : l'identifiant de l'accident

	sortie :
		- pArbre : un pointeur vers le nouveau noeud créé

	description :

		Cette fonction alloue dynamiquement un noeud de l'arbre AVL. 
        
        La clé du noeud (elmt) est calculée à partir de l'année et de l'identifiant de 
        l'accident (annee * ID_MAX + id_accident). 
        
        La liste de véhicules est vide, l'équilibre vaut 0 et les deux fils sont à NULL. 
        
        Si l'allocation échoue, le programme s'arrête.

	*/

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


pArbre insertionAVL(pArbre a, int annee, int id_accident, int *h) {
    /*

	entrée :
		- pArbre a : la racine de l'arbre dans lequel insérer
		- int annee : l'année de l'accident à insérer
		- int id_accident : l'identifiant de l'accident à insérer
		- int *h : un pointeur vers la variation de hauteur de l'arbre 
          (modifié par la fonction)

	sortie :
		- pArbre : la racine de l'arbre après insertion et rééquilibrage

	description :

		Cette fonction insère récursivement un accident dans l'arbre AVL, ordonné 
        selon la clé annee * ID_MAX + id_accident. 
        
        Si la clé existe déjà, rien n'est inséré et *h vaut 0. 
        
        Au retour de chaque appel récursif, le facteur d'équilibre est mis à jour, le 
        noeud est rééquilibré si nécessaire, et *h est actualisé pour indiquer si la 
        hauteur du sous-arbre a changé.

	*/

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


pArbre rechercheAccident(pArbre a, int annee, int id_accident) {
    /*

	entrée :
		- pArbre a : la racine de l'arbre dans lequel chercher
		- int annee : l'année de l'accident recherché
		- int id_accident : l'identifiant de l'accident recherché

	sortie :
		- pArbre : le noeud correspondant à l'accident, ou NULL s'il n'existe pas

	description :

		Cette fonction parcourt l'arbre AVL de façon itérative en comparant la clé 
        recherchée (annee * ID_MAX + id_accident) à celle de chaque noeud, et descend 
        à gauche ou à droite jusqu'à trouver l'accident ou atteindre une feuille.

	*/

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


pArbre chargerCrashData(char *nom_fichier) {
    /*

	entrée :
		- char *nom_fichier : le nom du fichier CSV à lire

	sortie :
		- pArbre : la racine de l'arbre AVL contenant tous les accidents

	description :

		Cette fonction ouvre le fichier, ignore la ligne d'en-tête puis lit chaque 
        ligne et vérifie la validité des données (format, année, identifiant, année 
        de naissance). 
        
        Elle calcule l'âge de la victime (-1 si l'année de naissance n'est pas renseignée). 
        
        Si l'accident n'existe pas encore dans l'arbre, il y est inséré ; 
        si le véhicule n'existe pas encore dans l'accident, il est ajouté ; 
        enfin la victime est ajoutée au véhicule. 
        
        En cas d'erreur, le programme s'arrête.

	*/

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
        case -1:
            printf("Non renseigne");
            break;

        case 0:
            printf("Non renseigne");
            break;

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
            printf("Autre");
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


void afficherAccident(pArbre a) {
    /*

	entrée :
		- pArbre a : le noeud de l'accident à afficher

	sortie :
		- aucune

	description :

		Cette procédure affiche les informations d'un accident. 
        
        Si a vaut NULL, elle affiche "Accident introuvable". 
        
        Sinon, elle commence par trier la liste des véhicules par identifiant 
        croissant (en échangeant le contenu des chainons), puis affiche l'année, 
        l'identifiant de l'accident et, pour chaque véhicule, son identifiant, 
        son motif et la liste de ses victimes (âge, genre, gravité et type).

	*/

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
    /*

	entrée :
		- pArbre a : la racine de l'arbre AVL des accidents

	sortie :
		- aucune

	description :

		Cette procédure affiche un menu qui demande à l'utilisateur l'année puis 
        l'identifiant d'un accident, vérifie les saisies, recherche l'accident 
        dans l'arbre et l'affiche. 
        
        Elle se répète jusqu'à ce que l'utilisateur saisisse 0 pour quitter.

	*/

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
