#pragma once

#include <memory>
#include <string_view>
#include <vector>
#include "core/IMessageDecoder.h"

namespace core {
    // Routes decoded protobuf messages to the registered domain decoders.
    class MessageDispatcher {
    public:
        void addDecoder(std::shared_ptr<IMessageDecoder> decoder);

        void dispatch(int baseMsgId, std::string_view payload) const;

    private:
        std::vector<std::shared_ptr<IMessageDecoder> > decoders_;
    };
}
