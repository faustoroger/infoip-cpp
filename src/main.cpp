#include <iostream>

#include "network/network.h"
#include "utils/display.h"

int main() {

    auto interfaces = getNetworkInterfaces();

    if (interfaces.empty()) {

        std::cerr << "Nenhuma interface encontrada ou erro ao obter interfaces.\n";

        return 1;
    }

    printNetworkInterfacesGrouped(interfaces);

    return 0;
}
