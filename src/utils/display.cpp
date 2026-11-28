#include "display.h"

#include <iostream>

// Exibe uma interface.
void printNetworkInterface(const NetworkInterface& iface) {

    std::cout << "Interface: " << iface.name << "\nIP: " << iface.ip << "\nTipo: " << iface.type
              << "\nAtiva: " << (iface.active ? "Sim" : "Nao")
              << "\nLoopback: " << (iface.loopback ? "Sim" : "Nao") << "\n-------------------------\n";
}

// Exibe todas as interfaces.
void printNetworkInterfaces(const std::vector<NetworkInterface>& interfaces) {

    for (const auto& iface : interfaces) {
        printNetworkInterface(iface);
    }
}
