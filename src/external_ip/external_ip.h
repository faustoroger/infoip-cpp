#pragma once

#include <string>

namespace ExternalIP {

struct IPInfo {
    std::string ip;
    std::string country;
    std::string region;
    std::string city;
    std::string isp;
};

bool getPublicIP(IPInfo& info, std::string& error);

}; // namespace ExternalIP
