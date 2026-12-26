#include <chrono>
#include <iostream>
#include <thread>

#include "IbClient.h"
#include "observers/IConnectionObserver.h"

class MyObserver : public observers::DefaultConnectionObserver {
public:
    void onConnectAck(const observers::ConnectAck& ack) override {
        std::cout << "[connect ack] serverVersion=" << ack.serverVersion
                  << " twsTime=" << ack.twsTime << std::endl;
    }

    void onNextValidId(const protobuf::NextValidId& msg) override {
        std::cout << "[nextValidId] orderId="
                  << (msg.has_orderid() ? msg.orderid() : -1) << std::endl;
    }

    void onManagedAccounts(const protobuf::ManagedAccounts& msg) override {
        std::cout << "[managedAccounts] " << msg.accountslist() << std::endl;
    }

    void onError(const protobuf::ErrorMessage& msg) override {
        std::cout << "[error] code=" << (msg.has_errorcode() ? msg.errorcode() : 0)
                  << " msg=" << msg.errormsg() << std::endl;
    }

    void onConnectionClosed() override {
        std::cout << "[connection closed]" << std::endl;
    }
};

int main() {
    IbClient client;
    auto observer = std::make_shared<MyObserver>();
    client.addObserver(observer);

    ConnectionOptions options;
    options.host = "127.0.0.1";
    options.port = 4001;
    options.clientId = 0;

    if (!client.connect(options)) {
        return 1;
    }

    // Keep running briefly to receive TWS startup notifications.
    std::this_thread::sleep_for(std::chrono::seconds(5));
    client.disconnect();
    return 0;
}
