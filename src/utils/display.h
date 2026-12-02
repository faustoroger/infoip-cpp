#pragma once

#include <vector>

#include "../external_ip/external_ip.h"
#include "../network/network.h"

void printNetworkInterfacesGrouped(const std::vector<NetworkInterface>& interfaces);

void printExternalIP(const ExternalIP::IPInfo& info);
