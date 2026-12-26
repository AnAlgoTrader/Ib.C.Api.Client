#include "core/MessageDispatcher.h"

namespace core {

void MessageDispatcher::addDecoder(std::shared_ptr<IMessageDecoder> decoder) {
    if (decoder) {
        decoders_.push_back(std::move(decoder));
    }
}

void MessageDispatcher::dispatch(int baseMsgId, std::string_view payload) {
    for (const auto& decoder : decoders_) {
        if (decoder->decode(baseMsgId, payload)) {
            return;
        }
    }
}

}  // namespace core
