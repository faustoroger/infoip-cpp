#pragma once

#include <string>

struct AppConfig {
    bool show_interfaces = true;
    bool show_external = true;
    bool json = false;

    std::string output = "infoip.json";
};

AppConfig parse_arguments(int argc, char* argv[]);
