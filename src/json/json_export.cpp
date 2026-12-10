#include "json_export.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <utility>

using nlohmann::json;

bool exportJSON(const std::string& filename,
                const std::vector<NetworkInterface>& interfaces,
                const ExternalIP::IPInfo* externalIP) {

    json data;

    // Network interfaces.
    data["interfaces"] = json::array();

    for (const auto& iface : interfaces) {

        json interfaceData;

        interfaceData["name"] = iface.name;
        interfaceData["mac"] = iface.mac;
        interfaceData["active"] = iface.active;
        interfaceData["loopback"] = iface.loopback;

        interfaceData["addresses"] = json::array();

        for (const auto& address : iface.addresses) {

            interfaceData["addresses"].push_back({{"ip", address.address}, {"type", address.type}});
        }

        data["interfaces"].push_back(std::move(interfaceData));
    }

    // External IP.
    if (externalIP != nullptr) {

        data["external_ip"] = {{"ip", externalIP->ip},
                               {"country", externalIP->country},
                               {"region", externalIP->region},
                               {"city", externalIP->city},
                               {"isp", externalIP->isp}};

    } else {

        data["external_ip"] = nullptr;
    }

    // Writes JSON to file.
    std::ofstream file(filename, std::ios::out | std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    file << data.dump(4) << '\n';

    return file.good();
}
