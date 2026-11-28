#include "display.h"

#include <iostream>
#include <map>

// Imprime as interfaces agrupadas pelo nome.
void printNetworkInterfacesGrouped(const std::vector<NetworkInterface>& interfaces) {

    // Agrupa as interfaces pelo nome.
    std::map<std::string, std::vector<NetworkInterface>> grouped;

    for (const auto& iface : interfaces) {
        grouped[iface.name].push_back(iface);
    }

    // Percorre os grupos.
    for (const auto& [name, items] : grouped) {

        std::cout << "\nInterface: " << name << "\n-------------------------\n";

        // Imprime os endereços da interface.
        for (const auto& iface : items) {

            std::cout << "IP: " << iface.ip << "\nTipo: " << iface.type
                      << "\nAtiva: " << (iface.active ? "Sim" : "Nao")
                      << "\nLoopback: " << (iface.loopback ? "Sim" : "Nao") << "\n\n";
        }

        std::cout << "================================\n";
    }
}
