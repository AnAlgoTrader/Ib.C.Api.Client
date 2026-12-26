#include "core/MessageFramer.h"
#include <cstdlib>
#include "core/Protocol.h"

namespace core {
    std::string MessageFramer::buildHandshake(const std::string &connectOptions) {
        std::string version = "v" + std::to_string(kMinClientVer) + ".." + std::to_string(kMaxClientVer);
        if (!connectOptions.empty()) {
            version += ' ';
            version += connectOptions;
        }

        std::string msg(kApiSign, sizeof(kApiSign));
        writeBigEndian32(msg, static_cast<uint32_t>(version.size()));
        msg += version;
        return msg;
    }

    bool MessageFramer::parseConnectAck(std::string_view payload, observers::ConnectAck &ack) {
        const auto firstNull = payload.find('\0');
        if (firstNull == std::string_view::npos || firstNull == 0) {
            return false;
        }

        const std::string versionStr(payload.substr(0, firstNull));
        char *end = nullptr;
        const long version = std::strtol(versionStr.c_str(), &end, 10);
        if (end == versionStr.c_str() || *end != '\0') {
            return false;
        }

        ack.serverVersion = static_cast<int>(version);
        if (ack.serverVersion >= 20) {
            const auto rest = payload.substr(firstNull + 1);
            if (const auto secondNull = rest.find('\0'); secondNull != std::string_view::npos) {
                ack.twsTime = std::string(rest.substr(0, secondNull));
            }
        }
        return true;
    }

    std::string MessageFramer::buildProtobufRequest(const int baseMsgId, const std::string_view serializedPayload) {
        std::string body;
        body.reserve(kRawIntLen + serializedPayload.size());
        writeBigEndian32(body, static_cast<uint32_t>(toProtobufMsgId(baseMsgId)));
        body.append(serializedPayload.data(), serializedPayload.size());

        std::string frame;
        frame.reserve(kHeaderLen + body.size());
        writeBigEndian32(frame, static_cast<uint32_t>(body.size()));
        frame += body;
        return frame;
    }

    bool MessageFramer::readLength(const std::string_view buffer, int &length) {
        if (buffer.size() < kHeaderLen) {
            return false;
        }
        const uint32_t value = readBigEndian32(buffer.data());
        if (value <= 0 || value > kMaxMsgLen) {
            return false;
        }
        length = static_cast<int>(value);
        return true;
    }

    bool MessageFramer::readMsgId(const std::string_view body, int &msgId) {
        if (body.size() < kRawIntLen) {
            return false;
        }
        msgId = static_cast<int>(readBigEndian32(body.data()));
        return true;
    }

    void MessageFramer::writeBigEndian32(std::string &out, const uint32_t value) {
        out.push_back(static_cast<char>((value >> 24) & 0xFF));
        out.push_back(static_cast<char>((value >> 16) & 0xFF));
        out.push_back(static_cast<char>((value >> 8) & 0xFF));
        out.push_back(static_cast<char>(value & 0xFF));
    }

    uint32_t MessageFramer::readBigEndian32(const char *data) {
        const auto *bytes = reinterpret_cast<const uint8_t *>(data);
        return (static_cast<uint32_t>(bytes[0]) << 24) |
               (static_cast<uint32_t>(bytes[1]) << 16) |
               (static_cast<uint32_t>(bytes[2]) << 8) |
               static_cast<uint32_t>(bytes[3]);
    }
}
