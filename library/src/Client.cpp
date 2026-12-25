#include "Ib.C.Api.Client/Client.hpp"

namespace ib::c::api::client {

std::string_view Client::name() const noexcept {
    return "Ib.C.Api.Client";
}

} // namespace ib::c::api::client
