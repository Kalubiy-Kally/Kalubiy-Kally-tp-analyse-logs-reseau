#include <stdio.h>
#include <stdlib.h>
#include "logs.h"

int main() {
    int count;
    Log* logs = lire_logs("network_log.txt", &count);
    if(!logs) return 1;

    int total, succes, echec, port_max, top_ports[3];
    calculer_statistiques(logs, count, &total, &succes, &echec, &port_max, top_ports);

    printf("Nombre total de connexions: %d\n", total);
    printf("Nombre de succes: %d\n", succes);
    printf("Nombre d'echec: %d\n", echec);
    printf("Port le plus utilise: %d\n", port_max);

    detecter_ip_suspectes(logs, count);
    generer_rapport(logs, count, "rapport_analyse.txt");

    free(logs);
    return 0;
}