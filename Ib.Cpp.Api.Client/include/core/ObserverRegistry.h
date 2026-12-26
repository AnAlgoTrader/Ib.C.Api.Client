#pragma once

#include <mutex>
#include <vector>
#include "observers/IbObserver.h"

namespace core {
    // Thread-safe observer container. Callbacks are invoked outside the lock so observers
    // can safely register/unregister other observers from within a callback.
    class ObserverRegistry {
    public:
        void add(observers::ObserverPtr observer);

        void remove(const observers::ObserverPtr &observer);

        void clear();

        template<typename TObserver, typename Func>
        void notify(Func func) {
            std::vector<observers::ObserverPtr> snapshot;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                snapshot = observers_;
            }
            for (const auto &observer: snapshot) {
                if (auto typed = dynamic_cast<TObserver *>(observer.get())) {
                    func(*typed);
                }
            }
        }

    private:
        std::mutex mutex_;
        std::vector<observers::ObserverPtr> observers_;
    };
}
