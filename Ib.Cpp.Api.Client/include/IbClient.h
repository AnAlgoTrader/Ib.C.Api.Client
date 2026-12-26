#pragma once

#include <memory>

#include "ConnectionOptions.h"
#include "core/MessageDispatcher.h"
#include "core/ObserverRegistry.h"
#include "observers/IIbObserver.h"
#include "session/SessionMessageDecoder.h"
#include "session/SessionService.h"

// Public facade: exposes all API methods to the user and delegates to domain services.
class IbClient {
public:
    IbClient();
    ~IbClient() = default;

    IbClient(const IbClient&) = delete;
    IbClient& operator=(const IbClient&) = delete;

    bool connect(const ConnectionOptions& options = {});
    void disconnect();
    bool isConnected() const;

    void addObserver(observers::ObserverPtr observer);
    void removeObserver(const observers::ObserverPtr& observer);

private:
    core::ObserverRegistry observers_;
    core::MessageDispatcher dispatcher_;
    session::SessionService session_;
};
