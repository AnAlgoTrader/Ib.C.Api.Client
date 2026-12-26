#pragma once

namespace core {
    // v100+ wire protocol constants (see IBKR reference: EClient.h / EDecoder.h).
    inline constexpr char kApiSign[4] = {'A', 'P', 'I', '\0'};
    inline constexpr int kHeaderLen = 4;
    inline constexpr int kRawIntLen = 4;
    inline constexpr int kMaxMsgLen = 0xFFFFFF;
    inline constexpr int kMinClientVer = 100;
    inline constexpr int kMaxClientVer = 226;
    inline constexpr int kProtobufMsgIdOffset = 200;

    // Server version required for protobuf-encoded StartApiRequest / incoming protobuf messages.
    inline constexpr int kMinProtobufServerVer = 213;

    // Outgoing message ids.
    inline constexpr int kOutStartApi = 71;

    // Incoming base message ids (protobuf wire id = base id + kProtobufMsgIdOffset).
    inline constexpr int kInErrorMsg = 4;
    inline constexpr int kInNextValidId = 9;
    inline constexpr int kInManagedAccounts = 15;

    // Local/TWS error codes used when reporting errors as protobuf::ErrorMessage.
    inline constexpr int kErrAlreadyConnected = 501;
    inline constexpr int kErrConnectFail = 502;
    inline constexpr int kErrNotConnected = 504;
    inline constexpr int kErrUnsupportedVersion = 506;
    inline constexpr int kErrBadLength = 507;
    inline constexpr int kErrBadMessage = 508;
    inline constexpr int kErrSocketException = 509;

    inline constexpr int kNoValidId = -1;

    inline constexpr bool isProtobufMsgId(int msgId) {
        return msgId > kProtobufMsgIdOffset;
    }

    inline constexpr int toProtobufMsgId(int baseMsgId) {
        return baseMsgId + kProtobufMsgIdOffset;
    }

    inline constexpr int fromProtobufMsgId(int msgId) {
        return msgId - kProtobufMsgIdOffset;
    }
}
