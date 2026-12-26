#pragma once

#include <atomic>
#include <mutex>
#include <string>
#include <thread>

#include "ConnectionOptions.h"
#include "core/MessageDispatcher.h"
#include "core/ObserverRegistry.h"
#include "core/SocketTransport.h"

namespace session {
    // Session/connection domain service: v100+ handshake, StartApiRequest and the read loop.
    class SessionService {
    public:
        SessionService(core::ObserverRegistry &observers, core::MessageDispatcher &dispatcher);

        ~SessionService();

        SessionService(const SessionService &) = delete;

        SessionService &operator=(const SessionService &) = delete;

        bool connect(const ConnectionOptions &options);

        void disconnect();

        [[nodiscard]] bool isConnected() const;

    private:
        bool sendStartApi(const ConnectionOptions &options);

        void notifyError(int code, const std::string &message) const;

        void readLoop();

        core::ObserverRegistry &observers_;
        core::MessageDispatcher &dispatcher_;
        core::SocketTransport transport_;

        std::mutex mutex_;
        std::thread readerThread_;
        std::atomic<bool> running_{false};
    };
}
