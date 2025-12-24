#pragma once

#include <string>
#include <memory>

// =====================
// Enums
// =====================
enum PushType {
    Type1,
    Type2
};

enum PushPriority {
    Notification,
    Warning,
    Alert
};

// =====================
// Push message
// =====================
class IPush {
public:
    PushType type;
    PushPriority priority;
    std::string payload;

    IPush(PushType t, PushPriority p, std::string payload);
};

// =====================
// Dispatcher interface
// =====================
class IDispatcher {
public:
    virtual ~IDispatcher() = default;
    virtual void Post(std::shared_ptr<IPush> push) = 0;
    virtual void Stop() = 0;
};

// =====================
// Server
// =====================
class Server {
public:
    Server();
    ~Server();

    std::string start();
    std::string stop();

    void PostPushNotification(std::shared_ptr<IPush> push);

private:
    std::unique_ptr<IDispatcher> dispatcher_;
};
