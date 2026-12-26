#include "session/SessionService.h"

#include <chrono>

#include "ErrorMessage.pb.h"
#include "StartApiRequest.pb.h"

#include "core/MessageFramer.h"
#include "core/Protocol.h"
#include "observers/ConnectionObserver.h"

namespace session {
    static long long nowMillis() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                .count();
    }

    SessionService::SessionService(core::ObserverRegistry &observers, core::MessageDispatcher &dispatcher)
        : observers_(observers), dispatcher_(dispatcher) {
    }

    SessionService::~SessionService() {
        disconnect();
    }

    bool SessionService::connect(const ConnectionOptions &options) {
        std::lock_guard lock(mutex_);
        if (transport_.isConnected() || running_.load()) {
            notifyError(core::kErrAlreadyConnected, "Already connected");
            return false;
        }

        std::string error;
        if (!transport_.connect(options.host, options.port, error)) {
            notifyError(core::kErrConnectFail, error);
            return false;
        }

        const std::string handshake = core::MessageFramer::buildHandshake(options.connectOptions);
        if (!transport_.sendAll(handshake, error)) {
            notifyError(core::kErrSocketException, error);
            transport_.disconnect();
            return false;
        }

        std::string body;
        if (!transport_.receiveFrame(body, error)) {
            notifyError(core::kErrSocketException, error);
            transport_.disconnect();
            return false;
        }

        observers::ConnectAck ack;
        if (!core::MessageFramer::parseConnectAck(body, ack)) {
            notifyError(core::kErrBadMessage, "Malformed connect ack");
            transport_.disconnect();
            return false;
        }

        observers_.notify<observers::ConnectionObserver>(
            [&](observers::ConnectionObserver &observer) { observer.onConnectAck(ack); });

        if (ack.serverVersion < core::kMinClientVer || ack.serverVersion > core::kMaxClientVer ||
            ack.serverVersion < core::kMinProtobufServerVer) {
            notifyError(core::kErrUnsupportedVersion,
                        "TWS/Gateway server version " + std::to_string(ack.serverVersion) +
                        " does not support protobuf messages (requires >= " +
                        std::to_string(core::kMinProtobufServerVer) + ")");
            transport_.disconnect();
            return false;
        }

        if (!sendStartApi(options)) {
            notifyError(core::kErrSocketException, "Failed to send StartApiRequest");
            transport_.disconnect();
            return false;
        }

        running_.store(true);
        readerThread_ = std::thread(&SessionService::readLoop, this);
        return true;
    }

    void SessionService::disconnect() {
        std::lock_guard<std::mutex> lock(mutex_);
        const bool wasConnected = transport_.isConnected() || running_.load();
        running_.store(false);
        transport_.disconnect();

        if (readerThread_.joinable() && readerThread_.get_id() != std::this_thread::get_id()) {
            readerThread_.join();
        }

        if (wasConnected) {
            observers_.notify<observers::ConnectionObserver>(
                [](observers::ConnectionObserver &observer) { observer.onConnectionClosed(); });
        }
    }

    bool SessionService::isConnected() const {
        return transport_.isConnected() && running_.load();
    }

    bool SessionService::sendStartApi(const ConnectionOptions &options) {
        protobuf::StartApiRequest request;
        if (options.clientId >= 0) {
            request.set_clientid(options.clientId);
        }
        if (!options.optionalCapabilities.empty()) {
            request.set_optionalcapabilities(options.optionalCapabilities);
        }

        std::string serialized;
        if (!request.SerializeToString(&serialized)) {
            return false;
        }

        const std::string frame = core::MessageFramer::buildProtobufRequest(core::kOutStartApi, serialized);
        std::string error;
        return transport_.sendAll(frame, error);
    }

    void SessionService::notifyError(const int code, const std::string &message) const {
        protobuf::ErrorMessage msg;
        msg.set_id(core::kNoValidId);
        msg.set_errortime(nowMillis());
        msg.set_errorcode(code);
        msg.set_errormsg(message);
        observers_.notify<observers::ConnectionObserver>(
            [&](observers::ConnectionObserver &observer) { observer.onError(msg); });
    }

    void SessionService::readLoop() {
        std::string error;
        while (running_.load()) {
            std::string body;
            if (!transport_.receiveFrame(body, error)) {
                break;
            }

            int msgId = 0;
            if (!core::MessageFramer::readMsgId(body, msgId)) {
                notifyError(core::kErrBadMessage, "Missing message id");
                continue;
            }

            if (!core::isProtobufMsgId(msgId)) {
                // Protobuf-only client: ignore legacy string-format messages.
                continue;
            }

            const std::string_view payload(body.data() + core::kRawIntLen, body.size() - core::kRawIntLen);
            dispatcher_.dispatch(core::fromProtobufMsgId(msgId), payload);
        }

        if (error.empty()) {
            error = "Connection closed";
        }
        if (running_.exchange(false)) {
            transport_.disconnect();
            notifyError(core::kErrSocketException, error);
            observers_.notify<observers::ConnectionObserver>(
                [](observers::ConnectionObserver &observer) { observer.onConnectionClosed(); });
        }
    }
}
