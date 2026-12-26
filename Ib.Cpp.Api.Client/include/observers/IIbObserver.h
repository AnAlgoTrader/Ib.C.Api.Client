#pragma once

#include <memory>

namespace observers {

// Marker base for all observers. Domain-specific observer interfaces derive from this,
// so a single observer object can implement callbacks for multiple business domains.
class IIbObserver {
public:
    virtual ~IIbObserver() = default;
};

using ObserverPtr = std::shared_ptr<IIbObserver>;

}  // namespace observers
