#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "logs.h"

Log* lire_logs(const char* nom_fichier, int* taille) {
    FILE* f = fopen(nom_fichier, "r");
    if (!f) {
        printf("Erreur : impossible de lire les logs\n");
        *taille = 0;
        return NULL;
    }

    // compter lignes
    int lines = 0;
    char buffer[200];
    while (fgets(buffer, sizeof(buffer), f)) lines++;
    rewind(f);

    Log* logs = malloc(lines * sizeof(Log));
    int i = 0;
    while (fgets(buffer, sizeof(buffer), f)) {
        buffer[strcspn(buffer, "\n")] = 0; // retirer \n
        sscanf(buffer, "%19[^;];%9[^;];%19[^;];%d;%9[^;];%9s",
               logs[i].date, logs[i].heure, logs[i].ip, &logs[i].port, logs[i].protocole, logs[i].statut);
        i++;
    }

    fclose(f);
    *taille = lines;
    printf("Fichier ouvert avec succès\n");
    return logs;
}

void calculer_statistiques(Log* logs, int taille, int* total, int* succes, int* echec, int* port_max, int top_ports[3]) {
    int port_count[MAX_PORTS] = {0};
    *total = taille;
    *succes = 0;
    *echec = 0;

    for (int i = 0; i < taille; i++) {
        if (strcmp(logs[i].statut, "SUCCES") == 0) (*succes)++;
        else (*echec)++;

        if (logs[i].port < MAX_PORTS) port_count[logs[i].port]++;
    }

    int max = 0;
    *port_max = 0;
    for (int i = 0; i < MAX_PORTS; i++) {
        if (port_count[i] > max) {
            max = port_count[i];
            *port_max = i;
        }
    }

    // Top 3 ports simples
    int top[3] = {0,0,0};
    for(int i=0;i<MAX_PORTS;i++){
        if(port_count[i]>port_count[top[0]]){top[2]=top[1];top[1]=top[0];top[0]=i;}
        else if(port_count[i]>port_count[top[1]]){top[2]=top[1];top[1]=i;}
        else if(port_count[i]>port_count[top[2]]){top[2]=i;}
    }
    for(int i=0;i<3;i++) top_ports[i]=top[i];
}

void detecter_ip_suspectes(Log* logs, int taille) {
    printf("\nIPs suspectes (plus de 5 échecs sur le même port) :\n");
    for(int i=0;i<taille;i++){
        if(strcmp(logs[i].statut,"ECHEC")==0){
            int count=1;
            for(int j=i+1;j<taille;j++){
                if(strcmp(logs[j].ip,logs[i].ip)==0 && logs[j].port==logs[i].port && strcmp(logs[j].statut,"ECHEC")==0)
                    count++;
            }
            if(count>5) printf("IP suspecte: %s sur port %d\n",logs[i].ip,logs[i].port);
        }
    }
}

void generer_rapport(Log* logs, int taille, const char* nom_fichier) {
    FILE* f = fopen(nom_fichier,"w");
    if(!f) { printf("Impossible de créer le rapport\n"); return; }

    int total, succes, echec, port_max, top_ports[3];
    calculer_statistiques(logs, taille, &total, &succes, &echec, &port_max, top_ports);

    fprintf(f,"=== Rapport d'analyse des logs ===\n");
    fprintf(f,"Total connexions: %d\nSucces: %d\nEchec: %d\nPort le plus utilisé: %d\n", total, succes, echec, port_max);
    fprintf(f,"Top 3 ports: %d, %d, %d\n", top_ports[0], top_ports[1], top_ports[2]);
    fprintf(f,"\nIPs suspectes :\n");

    for(int i=0;i<taille;i++){
        if(strcmp(logs[i].statut,"ECHEC")==0){
            int count=1;
            for(int j=i+1;j<taille;j++){
                if(strcmp(logs[j].ip,logs[i].ip)==0 && logs[j].port==logs[i].port && strcmp(logs[j].statut,"ECHEC")==0)
                    count++;
            }
            if(count>5) fprintf(f,"IP suspecte: %s sur port %d\n",logs[i].ip,logs[i].port);
        }
    }

    fclose(f);
    printf("Rapport généré: %s\n", nom_fichier);
}