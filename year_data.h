#ifndef YEAR_DATA_H

    #define YEAR_DATA_H
    #define NB_ANNEES 20
    #define ANNEE_MIN 2005
    #define ANNEE_MAX 2024
    #define TAILLE_LIGNE 1024



    // STRUCTURES

    typedef struct {

        int nb_accidents;
        int nb_indemnes;
        int nb_morts;
        int nb_blesses_graves;
        int nb_blesses_legers;

    } StatAnnee;


    typedef struct {

        int annee;
        int id_accident;

    } Accident;



    // PROTOTYPES

    void initialiserStats(StatAnnee tab[NB_ANNEES]);
    int chargerYearData(char *fichier, StatAnnee tab[NB_ANNEES]);
    void afficherStatsAnnee(StatAnnee tab[NB_ANNEES], int annee);
    void menuYearData(StatAnnee tab[NB_ANNEES]);
    void fusion(Accident *tab, int debut, int milieu, int fin);
    void triFusion(Accident *tab, int debut, int fin);

#endif
