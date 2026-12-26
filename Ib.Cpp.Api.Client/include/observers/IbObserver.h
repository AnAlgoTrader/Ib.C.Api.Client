#pragma once

#include <memory>

namespace observers {
    // Marker base for all observers. Domain-specific observer interfaces derive from this,
    // so a single observer object can implement callbacks for multiple business domains.
    class IbObserver {
    public:
        virtual ~IbObserver() = default;
    };

    using ObserverPtr = std::shared_ptr<IbObserver>;
}
