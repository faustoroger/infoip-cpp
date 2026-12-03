#pragma once

#include <string>
#include <vector>

#include "../external_ip/external_ip.h"
#include "../network/network.h"

bool exportJSON(const std::string& filename,
                const std::vector<NetworkInterface>& interfaces,
                const ExternalIP::IPInfo* externalIP);
