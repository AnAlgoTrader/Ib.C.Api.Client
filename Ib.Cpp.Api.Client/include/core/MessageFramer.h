#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include "core/Protocol.h"
#include "observers/IConnectionObserver.h"

namespace core {

// Encoding/decoding for the v100+ length-prefixed wire framing used by TWS/Gateway.
class MessageFramer {
public:
    // Builds the initial "API\0" + <len> + "v100..226[ options]" handshake payload.
    static std::string buildHandshake(const std::string& connectOptions = {});

    // Parses the server's connect-ack payload: "<serverVersion>\0[<twsTime>\0]".
    static bool parseConnectAck(std::string_view payload, observers::ConnectAck& ack);

    // Builds a protobuf API message: <len><raw int msgId + 200><serialized protobuf>.
    static std::string buildProtobufRequest(int baseMsgId, std::string_view serializedPayload);

    // Reads the 4-byte big-endian length prefix from the beginning of a byte buffer.
    static bool readLength(std::string_view buffer, int& length);

    // Reads the 4-byte big-endian raw message id from a framed message body.
    static bool readMsgId(std::string_view body, int& msgId);

    static void writeBigEndian32(std::string& out, uint32_t value);
    static uint32_t readBigEndian32(const char* data);
};

}  // namespace core
