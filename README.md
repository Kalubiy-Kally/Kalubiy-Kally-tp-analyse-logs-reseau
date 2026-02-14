  Travail Pratique N°2 Analyseur de Logs Réseau 

Description

Ce programme dispose pratiquement deux outils d'analyse de fichiers de logs réseau pour : lire des logs réseau, fair des statistiques simples, détecter des IP suspectes, et créer un raport automatique.

Fichiers du projet
- "network_log.txt" : Le fichier contenant les traces réseau.
- "analyse_logs.py" : Script d'analyse en Python
- "analyse_logs.c" : Programme d'analyse en C 
- "rapport_analyse.txt" : Rapport généré automatiquement après analyse.


Comment utilser ces fichiers ?

Utilisation du projet:

1.  En Python
Lancer l'analyse avec la commande :
"Gith bash"

python analyse_logs.py

2. En C
  a. Compilation 
gcc analyse_logs.c -o analyse_logs

b. Exécution
./analyse_logs