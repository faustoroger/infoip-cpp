#include "network.h"

#include <arpa/inet.h>
#include <array>
#include <ifaddrs.h>
#include <memory>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>

// Converte o endereço IP para texto.
std::string getIPAddress(const struct sockaddr* address) {

    std::array<char, INET6_ADDRSTRLEN> buffer{};

    int family = address->sa_family;

    const void* addr = nullptr;

    if (family == AF_INET) {

        auto* ipv4 = reinterpret_cast<const sockaddr_in*>(address);

        addr = &ipv4->sin_addr;

    } else if (family == AF_INET6) {

        auto* ipv6 = reinterpret_cast<const sockaddr_in6*>(address);

        addr = &ipv6->sin6_addr;

    } else {

        return "";
    }

    if (inet_ntop(family, addr, buffer.data(), buffer.size()) == nullptr) {
        return "";
    }

    return buffer.data();
}

// Identifica IPv4 ou IPv6.
std::string getAddressFamily(int family) {

    if (family == AF_INET) {
        return "IPv4";
    }

    if (family == AF_INET6) {
        return "IPv6";
    }

    return "Desconhecido";
}

// Verifica se a interface está ativa.
bool isInterfaceUp(unsigned int flags) {

    return (flags & IFF_UP) != 0;
}

// Verifica se a interface é loopback.
bool isLoopback(unsigned int flags) {

    return (flags & IFF_LOOPBACK) != 0;
}

// Obtém todas as interfaces de rede.
std::vector<NetworkInterface> getNetworkInterfaces() {

    struct ifaddrs* interfaces = nullptr;

    if (getifaddrs(&interfaces) == -1) {
        return {};
    }

    // Libera automaticamente a memória.
    auto cleanup = std::unique_ptr<struct ifaddrs, decltype(&freeifaddrs)>(interfaces, freeifaddrs);

    std::vector<NetworkInterface> result;

    for (auto* iface = interfaces; iface != nullptr; iface = iface->ifa_next) {

        if (iface->ifa_addr == nullptr) {
            continue;
        }

        int family = iface->ifa_addr->sa_family;

        if (family != AF_INET && family != AF_INET6) {
            continue;
        }

        std::string ip = getIPAddress(iface->ifa_addr);

        if (ip.empty()) {
            continue;
        }

        NetworkInterface networkInterface;

        networkInterface.name = iface->ifa_name;
        networkInterface.ip = ip;
        networkInterface.type = getAddressFamily(family);
        networkInterface.active = isInterfaceUp(iface->ifa_flags);
        networkInterface.loopback = isLoopback(iface->ifa_flags);

        result.push_back(networkInterface);
    }

    return result;
}
