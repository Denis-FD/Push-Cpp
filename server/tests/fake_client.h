#pragma once

#include <vector>

#include "../src/server.h"

class FakeClient {
public:
    void enqueue(const IPush* push) {
        if (push) {
            received.push_back(*push);
        }
    }

    size_t receivedCount() const {
        return received.size();
    }

    const IPush* lastPush() const {
        return received.empty() ? nullptr : &received.back();
    }

private:
    std::vector<IPush> received;
};
