#ifndef LOGS_H
#define LOGS_H

#define MAX_PORTS 100

typedef struct {
    char date[20];
    char heure[10];
    char ip[20];
    int port;
    char protocole[10];
    char statut[10];
} Log;

Log* lire_logs(const char* nom_fichier, int* taille);
void calculer_statistiques(Log* logs, int taille, int* total, int* succes, int* echec, int* port_max, int top_ports[3]);
void detecter_ip_suspectes(Log* logs, int taille);
void generer_rapport(Log* logs, int taille, const char* nom_fichier);

#endif