#include "server.h"

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>

// =====================
// IPush
// =====================
IPush::IPush(PushType t, PushPriority p, std::string payload)
    : type(t),
      priority(p),
      payload(std::move(payload)) {}

// =====================
// Dispatcher implementation
// =====================
class Dispatcher : public IDispatcher {
public:
    Dispatcher()
        : stopped_(false),
          processing_thread_(&Dispatcher::Process, this) {}

    ~Dispatcher() override {
        Stop();
        if (processing_thread_.joinable()) {
            processing_thread_.join();
        }
    }

    void Post(std::shared_ptr<IPush> push) override {
		// TODO: Handle nullptr explicitly (logging / exception / error code).
        if (!push) {
            //TODO (i.khomich): figure out error logging for the server
			//LOG_ERROR("push is null");
            return; // nullptr игнорируем
        }

        {
            std::lock_guard<std::mutex> lock(queue_mutex_);

            if (stopped_) {
                return; // после Stop новые push не принимаем
            }

            push_queue_.push(std::move(push));
        }
        // TODO: Review notification strategy.
        // Decide between notify_one vs notify_all and ensure no wake-up is lost.
        // Consider condition predicate and worker lifecycle.
        push_queue_condition_.notify_one();
    }

    void Stop() override {
        {
            std::lock_guard<std::mutex> lock(queue_mutex_);
            stopped_ = true;
        }
        push_queue_condition_.notify_all();
    }

private:
    void Process() {
        while (true) {
            std::shared_ptr<IPush> push;

            {
                std::unique_lock<std::mutex> lock(queue_mutex_);
                push_queue_condition_.wait(
                    lock,
                    [this] {
                        return stopped_ || !push_queue_.empty();
                    });

                if (stopped_ && push_queue_.empty()) {
                    return; 
                }

                push = push_queue_.front();
                push_queue_.pop();
            }

            Send(push);
        }
    }

    void Send(const std::shared_ptr<IPush>& push) {
        std::cout << "Sending push: Type="
                  << push->type
                  << ", Priority="
                  << push->priority
                  << ", Payload="
                  << push->payload
                  << std::endl;
    }

private:
    std::queue<std::shared_ptr<IPush>> push_queue_;
    std::mutex queue_mutex_;
    std::condition_variable push_queue_condition_;
    std::atomic<bool> stopped_;
    std::thread processing_thread_;
};

// =====================
// Server implementation
// =====================
Server::Server()
    : dispatcher_(std::make_unique<Dispatcher>()) {}

Server::~Server() = default;

std::string Server::start() {
    return "Server started";
}

std::string Server::stop() {
    dispatcher_->Stop();
    return "Server stopped";
}

void Server::PostPushNotification(std::shared_ptr<IPush> push) {
    dispatcher_->Post(std::move(push));
}
