#include "cli.h"

#include <CLI/CLI.hpp>
#include <cstdlib>

AppConfig parse_arguments(int argc, char* argv[]) {

    CLI::App app{"infoip - Local and external IP information utility"};

    AppConfig config;

    // Command-line options.
    bool interfaces = false;
    bool external = false;

    app.add_flag("-i,--interfaces", interfaces, "Display local network interfaces");

    app.add_flag("-e,--external", external, "Display external IP information");

    app.add_flag("-j,--json", config.json, "Export information as JSON");

    app.add_option("-o,--output", config.output, "JSON output file");

    // Parse arguments.
    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError& e) {
        std::exit(app.exit(e));
    }

    // Check which display options were specified.
    const bool interfacesSpecified = app.count("--interfaces") > 0;
    const bool externalSpecified = app.count("--external") > 0;

    // If no display option was specified, enable both.
    if (interfacesSpecified || externalSpecified) {
        config.show_interfaces = interfacesSpecified;
        config.show_external = externalSpecified;
    }

    // Specifying an output file automatically enables JSON mode.
    if (app.count("--output") > 0) {
        config.json = true;
    }

    return config;
}
