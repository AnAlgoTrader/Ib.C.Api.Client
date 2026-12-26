#include "session/SessionMessageDecoder.h"
#include "ErrorMessage.pb.h"
#include "ManagedAccounts.pb.h"
#include "NextValidId.pb.h"
#include "core/MessageCodes.h"
#include "core/Protocol.h"
#include "observers/ConnectionObserver.h"

namespace session {
    SessionMessageDecoder::SessionMessageDecoder(core::ObserverRegistry &observers)
        : observers_(observers) {
    }

    bool SessionMessageDecoder::decode(const int baseMsgId, const std::string_view payload) {
        switch (baseMsgId) {
            case core::kInNextValidId: {
                protobuf::NextValidId msg;
                if (!msg.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) {
                    return true;
                }
                observers_.notify<observers::ConnectionObserver>(
                    [&](observers::ConnectionObserver &observer) { observer.onNextValidId(msg); });
                return true;
            }
            case core::kInManagedAccounts: {
                protobuf::ManagedAccounts msg;
                if (!msg.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) {
                    return true;
                }
                observers_.notify<observers::ConnectionObserver>(
                    [&](observers::ConnectionObserver &observer) { observer.onManagedAccounts(msg); });
                return true;
            }
            case core::kInErrorMsg: {
                protobuf::ErrorMessage msg;
                if (!msg.ParseFromArray(payload.data(), static_cast<int>(payload.size()))) {
                    return true;
                }
                switch (core::classifyMessage(msg)) {
                    case core::MessageSeverity::Notification:
                        observers_.notify<observers::ConnectionObserver>(
                            [&](observers::ConnectionObserver &observer) { observer.onNotification(msg); });
                        break;
                    case core::MessageSeverity::Warning:
                        observers_.notify<observers::ConnectionObserver>(
                            [&](observers::ConnectionObserver &observer) { observer.onWarning(msg); });
                        break;
                    case core::MessageSeverity::Error:
                        observers_.notify<observers::ConnectionObserver>(
                            [&](observers::ConnectionObserver &observer) { observer.onError(msg); });
                        break;
                }
                return true;
            }
            default:
                return false;
        }
    }
}
