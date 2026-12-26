#include "core/MessageDispatcher.h"

namespace core {
    void MessageDispatcher::addDecoder(std::shared_ptr<IMessageDecoder> decoder) {
        if (decoder) {
            decoders_.push_back(std::move(decoder));
        }
    }

    void MessageDispatcher::dispatch(const int baseMsgId, const std::string_view payload) const {
        for (const auto &decoder: decoders_) {
            if (decoder->decode(baseMsgId, payload)) {
                return;
            }
        }
    }
}
