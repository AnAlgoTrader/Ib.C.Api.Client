#pragma once

#include <string>

#include "ErrorMessage.pb.h"
#include "ManagedAccounts.pb.h"
#include "NextValidId.pb.h"

#include "observers/IbObserver.h"

namespace observers {
    struct ConnectAck {
        int serverVersion = 0;
        std::string twsTime;
    };

    // Session/connection domain callbacks. All API payloads are protobuf messages.
    class ConnectionObserver : public IbObserver {
    public:
        // Sent after the v100+ handshake, before StartApiRequest.
        virtual void onConnectAck(const ConnectAck & /*ack*/) {
        }

        // Sent by TWS after StartApiRequest.
        virtual void onNextValidId(const protobuf::NextValidId & /*msg*/) {
        }

        virtual void onManagedAccounts(const protobuf::ManagedAccounts & /*msg*/) {
        }

        // Informational TWS status messages (e.g. farm connection is OK), classified by code.
        virtual void onNotification(const protobuf::ErrorMessage & /*msg*/) {
        }

        // Non-fatal TWS warnings (e.g. connectivity restored with data loss).
        virtual void onWarning(const protobuf::ErrorMessage & /*msg*/) {
        }

        // True TWS errors, local client errors and unrecognized codes.
        virtual void onError(const protobuf::ErrorMessage & /*msg*/) {
        }

        virtual void onConnectionClosed() {
        }
    };
}
