#include "core/SocketTransport.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include "core/MessageFramer.h"
#include "core/Protocol.h"

namespace core {
    static void closeFd(std::atomic<int> &fd) {
        if (const int old = fd.exchange(-1); old >= 0) {
            shutdown(old, SHUT_RDWR);
            close(old);
        }
    }

    SocketTransport::~SocketTransport() {
        disconnect();
    }

    bool SocketTransport::connect(const std::string &host, const int port, std::string &error) {
        if (isConnected()) {
            error = "Already connected";
            return false;
        }

        addrinfo hints{};
        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;

        addrinfo *result = nullptr;
        if (const int rc = getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &result); rc != 0) {
            error = std::string("Host resolution failed: ") + gai_strerror(rc);
            return false;
        }

        int socketFd = -1;
        for (const auto *entry = result; entry != nullptr; entry = entry->ai_next) {
            socketFd = socket(entry->ai_family, entry->ai_socktype, entry->ai_protocol);
            if (socketFd < 0) {
                continue;
            }
            if (::connect(socketFd, entry->ai_addr, entry->ai_addrlen) == 0) {
                break;
            }
            close(socketFd);
            socketFd = -1;
        }
        freeaddrinfo(result);

        if (socketFd < 0) {
            error = std::string("Could not connect to ") + host + ":" + std::to_string(port) + " (" +
                    std::strerror(errno) + ")";
            return false;
        }

        fd_.store(socketFd);
        return true;
    }

    void SocketTransport::disconnect() {
        closeFd(fd_);
    }

    bool SocketTransport::isConnected() const {
        return fd_.load() >= 0;
    }

    bool SocketTransport::sendAll(const std::string_view data, std::string &error) {
        const int socketFd = fd_.load();
        if (socketFd < 0) {
            error = "Socket is not connected";
            return false;
        }

        size_t sent = 0;
        while (sent < data.size()) {
            ssize_t n;
            do {
                n = send(socketFd, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
            } while (n < 0 && errno == EINTR);

            if (n > 0) {
                sent += static_cast<size_t>(n);
            } else {
                error = std::string("Send failed: ") + (n == 0 ? "connection closed" : std::strerror(errno));
                disconnect();
                return false;
            }
        }
        return true;
    }

    bool SocketTransport::receiveExact(char *buffer, const size_t size, std::string &error) {
        size_t received = 0;
        while (received < size) {
            const int socketFd = fd_.load();
            if (socketFd < 0) {
                error = "Connection closed";
                return false;
            }
            ssize_t n;
            do {
                n = recv(socketFd, buffer + received, size - received, 0);
            } while (n < 0 && errno == EINTR);

            if (n > 0) {
                received += static_cast<size_t>(n);
            } else if (n == 0) {
                error = "Connection closed by peer";
                disconnect();
                return false;
            } else {
                error = std::string("Receive failed: ") + std::strerror(errno);
                disconnect();
                return false;
            }
        }
        return true;
    }

    bool SocketTransport::receiveFrame(std::string &body, std::string &error) {
        char header[kHeaderLen];
        if (!receiveExact(header, sizeof(header), error)) {
            return false;
        }

        int length = 0;
        if (!MessageFramer::readLength(std::string_view(header, sizeof(header)), length)) {
            error = "Invalid message length";
            disconnect();
            return false;
        }

        body.resize(static_cast<size_t>(length));
        if (!receiveExact(body.data(), body.size(), error)) {
            return false;
        }
        return true;
    }
}
