#pragma once

#include <string>
#include <vector>

// Represents an IP address.
struct IPAddress {
    std::string address;
    std::string type;
};

// Represents a network interface.
struct NetworkInterface {
    std::string name;
    std::string mac;

    bool active;
    bool loopback;

    std::vector<IPAddress> addresses;
};

// Gets the network interfaces.
std::vector<NetworkInterface> getNetworkInterfaces();

// Converts an IP address to text.
std::string getIPAddress(const struct sockaddr* address);

// Converts a MAC address to text.
std::string getMacAddress(const struct sockaddr* address);

// Identifies the type of address.
std::string getAddressFamily(int family);

// Checks whether the interface is active.
bool isInterfaceUp(unsigned int flags);

// Checks if the interface is loopback.
bool isLoopback(unsigned int flags);
