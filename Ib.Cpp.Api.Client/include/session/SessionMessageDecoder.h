#pragma once

#include "core/IMessageDecoder.h"
#include "core/ObserverRegistry.h"

namespace session {
    // Decodes protobuf messages belonging to the session/connection domain.
    class SessionMessageDecoder : public core::IMessageDecoder {
    public:
        explicit SessionMessageDecoder(core::ObserverRegistry &observers);

        bool decode(int baseMsgId, std::string_view payload) override;

    private:
        core::ObserverRegistry &observers_;
    };
}
