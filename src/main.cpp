#include <arpa/inet.h>
#include <array>
#include <ifaddrs.h>
#include <iostream>
#include <memory>
#include <net/if.h>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>

int main() {
    struct ifaddrs* interfaces = nullptr;

    if (getifaddrs(&interfaces) == -1) {
        std::cerr << "Erro ao obter interfaces de rede\n";
        return 1;
    }

    // Libera automaticamente a lista ao sair do escopo.
    auto cleanup = std::unique_ptr<struct ifaddrs, decltype(&freeifaddrs)>(interfaces, freeifaddrs);

    for (auto* iface = interfaces; iface != nullptr; iface = iface->ifa_next) {
        if (iface->ifa_addr == nullptr) {
            continue;
        }

        int family = iface->ifa_addr->sa_family;

        if (family != AF_INET && family != AF_INET6) {
            continue;
        }

        std::array<char, INET6_ADDRSTRLEN> address{};

        const void* addr = nullptr;

        if (family == AF_INET) {
            auto* ipv4 = reinterpret_cast<sockaddr_in*>(iface->ifa_addr);

            addr = &ipv4->sin_addr;
        } else {
            auto* ipv6 = reinterpret_cast<sockaddr_in6*>(iface->ifa_addr);

            addr = &ipv6->sin6_addr;
        }

        if (inet_ntop(family, addr, address.data(), address.size()) == nullptr) {
            continue;
        }

        std::cout << "Interface: " << iface->ifa_name << "\nIP: " << address.data()
                  << "\nTipo: " << (family == AF_INET ? "IPv4" : "IPv6")
                  << "\nAtiva: " << ((iface->ifa_flags & IFF_UP) ? "Sim" : "Nao")
                  << "\nLoopback: " << ((iface->ifa_flags & IFF_LOOPBACK) ? "Sim" : "Nao")
                  << "\n-------------------------\n";
    }

    return 0;
}
