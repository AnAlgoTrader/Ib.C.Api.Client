#pragma once

#include <string_view>

namespace ib::c::api::client {

class Client {
public:
    Client() = default;

    [[nodiscard]] std::string_view name() const noexcept;
};

} // namespace ib::c::api::client
