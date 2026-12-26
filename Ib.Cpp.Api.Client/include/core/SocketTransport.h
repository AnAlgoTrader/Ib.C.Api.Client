#pragma once

#include <atomic>
#include <string>
#include <string_view>

namespace core {
    // POSIX TCP transport with v100+ 4-byte length-prefixed framing.
    class SocketTransport {
    public:
        SocketTransport() = default;

        ~SocketTransport();

        SocketTransport(const SocketTransport &) = delete;

        SocketTransport &operator=(const SocketTransport &) = delete;

        bool connect(const std::string &host, int port, std::string &error);

        void disconnect();

        [[nodiscard]] bool isConnected() const;

        bool sendAll(std::string_view data, std::string &error);

        bool receiveFrame(std::string &body, std::string &error);

    private:
        bool receiveExact(char *buffer, size_t size, std::string &error);

        std::atomic<int> fd_{-1};
    };
}
