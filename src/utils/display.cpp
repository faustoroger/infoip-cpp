#include "display.h"

#include <format>
#include <iostream>

// Prints the grouped network interfaces.
void printNetworkInterfacesGrouped(const std::vector<NetworkInterface>& interfaces) {

    for (const auto& iface : interfaces) {

        std::cout << std::format("\nInterface: {}\n"
                                 "-------------------------\n"
                                 "MAC: {}\n"
                                 "Active: {}\n"
                                 "Loopback: {}\n\n",
                                 iface.name,
                                 iface.mac.empty() ? "N/A" : iface.mac,
                                 iface.active ? "Yes" : "No",
                                 iface.loopback ? "Yes" : "No");

        // Prints the interface IP addresses.
        for (const auto& address : iface.addresses) {

            std::cout << std::format("IP: {}\n"
                                     "Type: {}\n\n",
                                     address.address,
                                     address.type);
        }

        std::cout << "================================\n";
    }
}

// Prints the external IP information.
void printExternalIP(const ExternalIP::IPInfo& info) {

    std::cout << std::format("\n========== EXTERNAL IP ==========\n"
                             "IP: {}\n"
                             "Country: {}\n"
                             "Region: {}\n"
                             "City: {}\n"
                             "ISP: {}\n"
                             "================================\n",
                             info.ip,
                             info.country,
                             info.region,
                             info.city,
                             info.isp);
}
