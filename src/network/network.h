#pragma once

#include <string>
#include <vector>

struct NetworkInterface {
    std::string name;
    std::string ip;
    std::string type;

    bool active;
    bool loopback;
};

// Obtém as interfaces de rede.
std::vector<NetworkInterface> getNetworkInterfaces();

// Converte um endereço IP para texto.
std::string getIPAddress(const struct sockaddr* address);

// Identifica o tipo do endereço.
std::string getAddressFamily(int family);

// Verifica se a interface está ativa.
bool isInterfaceUp(unsigned int flags);

// Verifica se a interface é loopback.
bool isLoopback(unsigned int flags);
