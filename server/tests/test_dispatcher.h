#pragma once

#include <memory>

#include "../src/dispatcher.h"
#include "fake_client.h"

class TestDispatcher : public dispatcher::IDispatcher {
public:
    explicit TestDispatcher(FakeClient& client) : client_(client) {}

    void Post(std::shared_ptr<IPush> push) override {
        if (push) {
            client_.enqueue(push.get());
        }
    }

    void Stop() override {}

private:
    FakeClient& client_;
};
