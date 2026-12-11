# Crash Tech  -  Préing2 MI3 Groupe J  -  Fahami Boina,  Oumar Diarra,   Axel Can

### Programme d'analyse de données d'accidents de voitures




## ----- COMPILATION -----

Pour compiler ou recompiler le programme, il faut simplement se positioner sur le terminal dans le dossier du script "compilation.sh", et exécuter la commande suivante :

./compilation.sh



si cela ne fonctionne pas essayer la commande :

bash compilation.sh



si cela ne fonctionne toujours pas, allez dans le dossier "source" et exécuter les commandes :

make

make clean




## ----- EXECUTION -----

Pour exécuter le programme, après compilation, il faut mettre le fichier de données .csv dans le dossier du fichier "crashTech", se placer sur le terminal dans ce même dossier, et exécuter la commande :

./crashTech MODE NOM_FICHIER

avec :

- MODE le mode d'utilisation, YEAR_DATA, AGE_DATA ou CRASH_DATA

- NOM_FICHIER le nom du fichier de données .csv à analyser


exemple : 

./crashTech YEAR_DATA data.csv



## ----- UTILISATION -----

- Le mode YEAR_DATA affiche les statistiques des accidents par année

- Le mode AGE_DATA affiche les statistiques des victimes par rapport à leur âge

- Le mode CRASH_DATA affiche les données d'un accident dont l'année et le numéro sont saisis par l'utilisateur