#pragma once

#include <string_view>

namespace core {
    // Implemented by each business domain to decode its protobuf messages.
    // Returns true if the message id belonged to this domain.
    class IMessageDecoder {
    public:
        virtual ~IMessageDecoder() = default;

        virtual bool decode(int baseMsgId, std::string_view payload) = 0;
    };
}
