# Crash Tech  -  Préing2 MI3 Groupe J  -  Fahami Boina,  Oumar Diarra,  Axel Can

### Programme d'analyse de données d'accidents de voitures




## ----- COMPILATION -----

Pour compiler ou recompiler le programme, se placer sur le terminal dans le répertoire du fichier Makefile, puis exécuter la commande :

make


Pour nettoyer les fichiers de compilation (crashTech inclus), exécuter la commande :

make clean




## ----- EXECUTION -----

Pour exécuter le programme après compilation, se placer sur le terminal dans le même répertoire que crashTech, puis exécuter la commande :

./crashTech MODE FICHIER

avec :

- MODE, le mode d'utilisation, YEAR_DATA, AGE_DATA ou CRASH_DATA

- FICHIER, le chemin entre guillemets menant au fichier de données .csv à analyser, ou bien son nom si celui si ce trouve dans le même répertoire que crashTech


exemple : 

./crashTech YEAR_DATA data.csv



## ----- UTILISATION -----

- Le mode YEAR_DATA affiche les statistiques des accidents par année

- Le mode AGE_DATA affiche les statistiques des victimes par rapport à leur âge

- Le mode CRASH_DATA affiche les données d'un accident dont l'année et l'identifiant sont saisis par l'utilisateur
