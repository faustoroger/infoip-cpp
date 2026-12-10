#include <iostream>
#include <string>
#include <vector>

#include "cli/cli.h"
#include "external_ip/external_ip.h"
#include "json/json_export.h"
#include "network/network.h"
#include "utils/display.h"

int main(int argc, char* argv[]) {

    // Parse command-line arguments.
    const AppConfig config = parse_arguments(argc, argv);

    std::vector<NetworkInterface> interfaces;

    ExternalIP::IPInfo info{};
    std::string error;

    bool externalIPAvailable = false;

    // Gets network interfaces.
    if (config.show_interfaces) {

        interfaces = getNetworkInterfaces();

        if (interfaces.empty()) {

            std::cerr << "No interfaces found or error getting interfaces.\n";

            return 1;
        }
    }

    // Gets external IP.
    if (config.show_external) {

        externalIPAvailable = ExternalIP::getPublicIP(info, error);
    }

    // JSON export.
    if (config.json) {

        const ExternalIP::IPInfo* externalIP = externalIPAvailable ? &info : nullptr;

        if (!exportJSON(config.output, interfaces, externalIP)) {

            std::cerr << "Error exporting JSON file: " << config.output << "\n";

            return 1;
        }

        std::cout << "JSON exported successfully: " << config.output << "\n";

        if (config.show_external && !externalIPAvailable) {
            std::cerr << "Warning: " << error << "\n";
        }

        return 0;
    }

    // Display network interfaces.
    if (config.show_interfaces) {
        printNetworkInterfacesGrouped(interfaces);
    }

    // Display external IP.
    if (config.show_external) {

        if (externalIPAvailable) {
            printExternalIP(info);
        } else {
            std::cerr << "\nError getting external IP: " << error << "\n";
        }
    }

    return 0;
}
