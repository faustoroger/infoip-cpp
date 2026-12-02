#include <iostream>

#include "external_ip/external_ip.h"
#include "network/network.h"
#include "utils/display.h"

int main() {

    auto interfaces = getNetworkInterfaces();

    if (interfaces.empty()) {

        std::cerr << "No interfaces found or error getting interfaces.\n";

        return 1;
    }

    printNetworkInterfacesGrouped(interfaces);

    // Gets the external IP
    ExternalIP::IPInfo info{};
    std::string error{};

    if (ExternalIP::getPublicIP(info, error)) {
        printExternalIP(info);
    } else {
        std::cerr << "\nError getting external IP: " << error << "\n";
    }

    return 0;
}
