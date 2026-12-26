#include "IbClient.h"
#include "session/SessionMessageDecoder.h"

IbClient::IbClient() : session_(observers_, dispatcher_) {
    dispatcher_.addDecoder(std::make_shared<session::SessionMessageDecoder>(observers_));
}

bool IbClient::connect(const ConnectionOptions& options) {
    return session_.connect(options);
}

void IbClient::disconnect() {
    session_.disconnect();
}

bool IbClient::isConnected() const {
    return session_.isConnected();
}

void IbClient::addObserver(observers::ObserverPtr observer) {
    observers_.add(std::move(observer));
}

void IbClient::removeObserver(const observers::ObserverPtr& observer) {
    observers_.remove(observer);
}
