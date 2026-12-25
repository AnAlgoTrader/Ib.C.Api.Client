#include "Ib.C.Api.Client/Client.hpp"

#include <iostream>

int main() {
    const ib::c::api::client::Client client;
    std::cout << "IBKR example app using " << client.name() << '\n';
    return 0;
}
