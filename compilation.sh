#!/bin/bash


# Recompilation du programme C avec make

clear
echo "Recompilation du programme C.."

rm -f crashTech
  
if [ -d "source" ] ; then
  cd source

else
  clear
  echo "Erreur : le dossier source n'est pas présent"
  exit 1
fi
  
if [ -e "Makefile" ] ; then
  make -s
  make clean -s

else
  clear
  echo "Erreur : le fichier Makefile n'est pas présent"
  exit 1
fi

if [ ! -x "crashTech" ] ; then
  clear
  echo "Erreur : les fichiers pour la compilation du programme C ne sont pas tous présents"
  exit 1
fi

mv "crashTech" ../

cd ..
echo "Recompilation réussie"