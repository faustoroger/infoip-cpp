
#include <iostream>
#include <string>

#include "external_ip/external_ip.h"
#include "json/json_export.h"
#include "network/network.h"
#include "utils/display.h"

int main(int argc, char* argv[]) {

    bool jsonMode = false;
    std::string filename = "infoip.json";

    // Parses command-line arguments.
    if (argc > 1) {

        std::string argument = argv[1];

        if (argument == "--json") {

            jsonMode = true;

            if (argc > 2) {
                filename = argv[2];
            }

        } else {

            std::cerr << "Usage: " << argv[0] << " [--json [filename]]\n";

            return 1;
        }
    }

    // Gets network interfaces.
    auto interfaces = getNetworkInterfaces();

    if (interfaces.empty()) {

        std::cerr << "No interfaces found or error getting interfaces.\n";

        return 1;
    }

    // Gets external IP.
    ExternalIP::IPInfo info{};
    std::string error{};

    bool externalIPAvailable = ExternalIP::getPublicIP(info, error);

    // JSON export.
    if (jsonMode) {

        const ExternalIP::IPInfo* externalIP = externalIPAvailable ? &info : nullptr;

        if (!exportJSON(filename, interfaces, externalIP)) {

            std::cerr << "Error exporting JSON file: " << filename << "\n";

            return 1;
        }

        std::cout << "JSON exported successfully: " << filename << "\n";

        if (!externalIPAvailable) {
            std::cerr << "Warning: " << error << "\n";
        }

        return 0;
    }

    printNetworkInterfacesGrouped(interfaces);

    if (externalIPAvailable) {
        printExternalIP(info);
    } else {
        std::cerr << "\nError getting external IP: " << error << "\n";
    }

    return 0;
}
