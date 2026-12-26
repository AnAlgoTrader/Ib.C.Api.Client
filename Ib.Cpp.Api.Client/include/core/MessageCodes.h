#pragma once

#include "ErrorMessage.pb.h"

namespace core {
    // IBKR delivers errors, warnings and informational notifications through the same
    // ErrorMessage stream (EWrapper.error). Classification is based on the public code
    // table: https://www.interactivebrokers.com/docs/tws-api/doc/error/codes
    enum class MessageSeverity {
        Notification,
        Warning,
        Error
    };

    inline MessageSeverity classifyMessage(const int errorCode) {
        switch (errorCode) {
            // Expected status notifications on connect and during normal operation
            // ("... connection is OK", "connecting", "inactive but available on demand").
            case 1102:  // Connectivity restored - data maintained
            case 2104:  // Market data farm connection is OK
            case 2106:  // Historical data farm is connected
            case 2107:  // Historical data farm connection is inactive
            case 2108:  // Market data farm connection is inactive
            case 2119:  // Market data farm is connecting
            case 2120:  // HMDS (historical data) farm is connecting
            case 2158:  // Sec-def data farm connection is OK
            case 2159:  // Sec-def data farm is inactive
            case 2160:  // Sec-def data farm is connecting
                return MessageSeverity::Notification;

            // Non-fatal connectivity/system messages that may require action.
            case 1101:  // Connectivity restored - data lost (resubmit subscriptions)
            case 1300:  // TWS socket port has been reset, connection will be dropped
                return MessageSeverity::Warning;

            // Unknown codes are reported as errors (fail-safe).
            default:
                return MessageSeverity::Error;
        }
    }

    inline MessageSeverity classifyMessage(const protobuf::ErrorMessage &msg) {
        return classifyMessage(msg.has_errorcode() ? msg.errorcode() : 0);
    }
}
