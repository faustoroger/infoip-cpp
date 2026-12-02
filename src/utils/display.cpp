#include "display.h"

#include <format>
#include <iostream>
#include <map>

// Prints interfaces grouped by name.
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

            std::cout << std::format("IP: {}\n"
                                     "Type: {}\n"
                                     "Active: {}\n"
                                     "Loopback: {}\n\n",
                                     iface.ip,
                                     iface.type,
                                     iface.active ? "Yes" : "No",
                                     iface.loopback ? "Yes" : "No");
        }

        std::cout << "================================\n";
    }
}

// Prints the external IP information.
void printExternalIP(const ExternalIP::IPInfo& info) {

    std::cout << std::format("\n========== EXTERNAL IP ==========\n"
                             "IP: {}\n"
                             "País: {}\n"
                             "Região: {}\n"
                             "Cidade: {}\n"
                             "ISP: {}\n"
                             "================================\n",
                             info.ip,
                             info.country,
                             info.region,
                             info.city,
                             info.isp);
}
