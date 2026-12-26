#pragma once

#include <string>

#include "ErrorMessage.pb.h"
#include "ManagedAccounts.pb.h"
#include "NextValidId.pb.h"

#include "observers/IIbObserver.h"

namespace observers {

struct ConnectAck {
    int serverVersion = 0;
    std::string twsTime;
};

// Session/connection domain callbacks. All API payloads are protobuf messages.
class IConnectionObserver : public IIbObserver {
public:
    // Sent after the v100+ handshake, before StartApiRequest.
    virtual void onConnectAck(const ConnectAck& /*ack*/) {}

    // Sent by TWS after StartApiRequest.
    virtual void onNextValidId(const protobuf::NextValidId& /*msg*/) {}
    virtual void onManagedAccounts(const protobuf::ManagedAccounts& /*msg*/) {}

    // TWS errors and local client errors (delivered as protobuf::ErrorMessage).
    virtual void onError(const protobuf::ErrorMessage& /*msg*/) {}
    virtual void onConnectionClosed() {}
};

// Convenience base with no-op implementations, so users override only what they need.
class DefaultConnectionObserver : public IConnectionObserver {};

}  // namespace observers
