#include "network.h"

#include <arpa/inet.h>
#include <array>
#include <format>
#include <ifaddrs.h>
#include <map>
#include <memory>
#include <net/if.h>
#include <netinet/in.h>
#include <netpacket/packet.h>
#include <sys/socket.h>

// Converts an IP address to text.
std::string getIPAddress(const struct sockaddr* address) {

    if (address == nullptr) {
        return "";
    }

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

// Converts a MAC address to text.
std::string getMacAddress(const struct sockaddr* address) {

    if (address == nullptr || address->sa_family != AF_PACKET) {
        return "";
    }

    auto* mac = reinterpret_cast<const sockaddr_ll*>(address);

    if (mac->sll_halen == 0) {
        return "";
    }

    std::string result;

    for (unsigned int i = 0; i < mac->sll_halen; ++i) {

        if (i > 0) {
            result += ':';
        }

        result += std::format("{:02x}", mac->sll_addr[i]);
    }

    return result;
}

// Identifies the type of address (IPv4 or IPv6).
std::string getAddressFamily(int family) {

    if (family == AF_INET) {
        return "IPv4";
    }

    if (family == AF_INET6) {
        return "IPv6";
    }

    return "Desconhecido";
}

// Checks whether the interface is active.
bool isInterfaceUp(unsigned int flags) {

    return (flags & IFF_UP) != 0;
}

// Checks if the interface is loopback.
bool isLoopback(unsigned int flags) {

    return (flags & IFF_LOOPBACK) != 0;
}

// Gets the network interfaces.
std::vector<NetworkInterface> getNetworkInterfaces() {

    struct ifaddrs* interfaces = nullptr;

    if (getifaddrs(&interfaces) == -1) {
        return {};
    }

    // Automatically frees memory.
    auto cleanup = std::unique_ptr<struct ifaddrs, decltype(&freeifaddrs)>(interfaces, freeifaddrs);

    std::map<std::string, NetworkInterface> grouped;

    // First pass: identifies the interfaces and their MACs.
    for (auto* iface = interfaces; iface != nullptr; iface = iface->ifa_next) {

        if (iface->ifa_addr == nullptr) {
            continue;
        }

        auto& networkInterface = grouped[iface->ifa_name];

        networkInterface.name = iface->ifa_name;
        networkInterface.active = isInterfaceUp(iface->ifa_flags);
        networkInterface.loopback = isLoopback(iface->ifa_flags);

        if (iface->ifa_addr->sa_family == AF_PACKET) {

            std::string mac = getMacAddress(iface->ifa_addr);

            if (!mac.empty()) {
                networkInterface.mac = mac;
            }
        }
    }

    // Second pass: identifies IPv4 and IPv6 addresses.
    for (auto* iface = interfaces; iface != nullptr; iface = iface->ifa_next) {

        if (iface->ifa_addr == nullptr) {
            continue;
        }

        int family = iface->ifa_addr->sa_family;

        if (family != AF_INET && family != AF_INET6) {
            continue;
        }

        std::string ipAddr = getIPAddress(iface->ifa_addr);

        if (ipAddr.empty()) {
            continue;
        }

        IPAddress address;

        address.address = ipAddr;
        address.type = getAddressFamily(family);

        grouped[iface->ifa_name].addresses.push_back(address);
    }

    std::vector<NetworkInterface> result;

    for (auto& [name, networkInterface] : grouped) {

        if (!networkInterface.addresses.empty()) {
            result.push_back(std::move(networkInterface));
        }
    }

    return result;
}
