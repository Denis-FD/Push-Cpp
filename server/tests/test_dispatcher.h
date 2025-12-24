#pragma once
#include <memory>
#include "../src/server.h"
#include "fake_client.h"

class TestDispatcher : public IDispatcher {
public:
    explicit TestDispatcher(FakeClient& client)
        : client_(client) {}

    void Post(std::shared_ptr<IPush> push) override {
        if (push) {
            client_.enqueue(push.get());
        }
    }

    void Stop() override {}

private:
    FakeClient& client_;
};
