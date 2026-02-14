# analyse_logs.py

from collections import defaultdict

# Lire les logs
with open("c_version/network_log.txt", "r") as f:
    lines = f.readlines()

total = 0
succes = 0
echec = 0
port_counter = defaultdict(int)
ip_fail_counter = defaultdict(lambda: defaultdict(int))

for line in lines:
    total += 1
    date, heure, ip, port, protocole, etat = line.strip().split(";")
    port = int(port)
    if etat == "SUCCES":
        succes += 1
    else:
        echec += 1
        ip_fail_counter[ip][port] += 1
    port_counter[port] += 1

# Port le plus utilisé
port_max = max(port_counter, key=port_counter.get)

# Détection des IP suspectes
ips_suspectes = []
for ip, ports in ip_fail_counter.items():
    for port, count in ports.items():
        if count > 5:
            ips_suspectes.append((ip, port))

# Génération du rapport
with open("rapport_analyse_python.txt", "w") as f:
    f.write(f"Total connexions: {total}\n")
    f.write(f"Succès: {succes}\n")
    f.write(f"Échec: {echec}\n")
    f.write(f"Port le plus utilisé: {port_max}\n")
    f.write("IPs suspectes (plus de 5 échecs sur le même port):\n")
    for ip, port in ips_suspectes:
        f.write(f"{ip} sur port {port}\n")

print("Analyse Python terminée, rapport généré: rapport_analyse_python.txt")