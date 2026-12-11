#include <stdio.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"



//CODE PRINCIPAL

int main(int argc, char *argv[]) {
    printf("\033[H\033[2J\n\n\n");

    if (argc != 3) {
        printf("Erreur : nombre d'arguments incorrect.\n");
        return 1;
    }

    printf("Mode choisi : %s\n", argv[1]);
    printf("Fichier choisi : %s\n", argv[2]);

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        StatAnnee statistiques[NB_ANNEES];
        initialiserStats(statistiques);

        if (chargerYearData(argv[2], statistiques) != 0) {
            return 1;
        }

        menuYearData(statistiques);
    }

    else if (strcmp(argv[1], "AGE_DATA") == 0) {
        ChainonAge *liste = chargerAgeData(argv[2]);
        menuAgeData(liste);
        libererListeAge(liste);
    }

    else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        pArbre a = chargerCrashData(argv[2]);
        menuCrashData(a);
        libererAVL(a);
    }

    else {
        printf("Erreur : mode de traitement inconnu.\n");
        return 1;
    }

    printf("FIN DU PROGRAMME.\n");
    return 0;
}
