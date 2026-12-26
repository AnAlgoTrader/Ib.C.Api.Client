#pragma once

#include <string>

struct ConnectionOptions {
    std::string host = "127.0.0.1";
    int port = 7497;  // Default port value, change if needed
    int clientId = 0;
    std::string optionalCapabilities;
    std::string connectOptions;
};
