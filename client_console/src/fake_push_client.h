#pragma once

#include <functional>
#include <memory>
#include <sstream>

enum class UserRole {
    Unknown,
    User,
    Admin
};

inline std::ostream& operator<<(std::ostream& os, UserRole role) {
    switch (role) {
    case UserRole::Unknown:
        return os << "Unknown";
    case UserRole::User:
        return os << "User";
    case UserRole::Admin:
        return os << "Admin";
    }
    return os;
}

enum class PushType {
    Type1,
    Type2
};

inline std::ostream& operator<<(std::ostream& os, PushType t) {
    switch (t) {
    case PushType::Type1:
        return os << "TYPE1";
    case PushType::Type2:
        return os << "TYPE2";
    }
    return os << "UNK";
}

enum class PushPriority {
    Low,
    Normal,
    High,
    Urgent
};

struct PushMessage {
    PushPriority priority;
    PushType type;
    std::string text;
};

class IMessageHandler {
public:
    virtual ~IMessageHandler() = default;

    virtual void onConnected() = 0;
    virtual void onDisconnected() = 0;
    virtual void onRoleChanged(UserRole newRole) = 0;

    virtual void onPushReceived(const PushMessage& msg) = 0;
    virtual void onPushSent(const PushMessage& msg) = 0;

    virtual void onError(const std::string& error) = 0;
};

class IPushClient {
public:
    virtual ~IPushClient() = default;

    virtual void setHandler(IMessageHandler* handler) = 0; 

    virtual bool connect(const std::string& host, int port) = 0;
    virtual void disconnect() = 0;  
    // TO DO (Stas B.) add this method in real client_lib virtual bool isConnected() const = 0;
    virtual void login(const std::string& login, const std::string& password) = 0;
    virtual void logout() = 0;
   
    virtual void sendPush(const PushMessage& msg) = 0;

    virtual std::string connectionInfo() const = 0;
    virtual UserRole currentRole() const = 0;
};


class FakePushClient : public IPushClient {
public:
    FakePushClient() = default;

    void setHandler(IMessageHandler* handler) override {
        handler_ = handler;
    }

    void login(const std::string& login, const std::string& password) override {
        if (!handler_) {
            return;
        }

        if (!connected_) {
            handler_->onError("Not connected");
            return;
        }

        if (role_ != UserRole::Unknown) {
            handler_->onError("Already logged in");
            return;
        }

        // hardcoded auth logic
        if (login == "admin" && password == "password") {         
            role_ = UserRole::Admin;
           
            handler_->onRoleChanged(role_);
            return;
        }

        if (login == "user" && password == "password") {         
            role_ = UserRole::User;
           
            handler_->onRoleChanged(role_);
            return;
        }

        handler_->onError("Invalid login or password");
    }

    void logout() override {
        if (!handler_) {
            return;
        }

        if (role_ == UserRole::Unknown) {
            handler_->onError("Not logged in");
            return;
        }

        role_ = UserRole::Unknown;
      
        handler_->onRoleChanged(role_);
    }


    bool connect(const std::string& /*host*/, int /*port*/) override {
        if (!handler_) return false;

        if (connected_) {
            handler_->onError("Already connected");
            return true;
        }

        connected_ = true;
        handler_->onConnected();
        return true;
    }

    void disconnect() override {
        if (!handler_) return;

        if (!connected_) {
            handler_->onError("Not connected");
            return;
        }

        connected_ = false;
        role_ = UserRole::Unknown;

        handler_->onDisconnected();
        handler_->onRoleChanged(role_);
    }

    void sendPush(const PushMessage& msg) {
        if (!handler_) {
            return;
        }

        if (!connected_) {
            handler_->onError("Not connected");
            return;
        }

        if (role_ != UserRole::Admin) {
            handler_->onError("Permission denied: not an admin");
            return;
        }

        handler_->onPushSent(msg);
        handler_->onPushReceived(msg);
    }

    std::string connectionInfo() const {
        std::ostringstream oss;
        oss << ip_ << ":" << port_;
        return oss.str();
    }

    UserRole currentRole() const {
        return role_;
    }

private:
    IMessageHandler* handler_ = nullptr;
    UserRole role_ = UserRole::Unknown;
    bool connected_ = false;

    std::string ip_ = "127.0.0.1";
    int port_ = 5555;
};


inline std::unique_ptr<IPushClient> createUser() {
    return std::make_unique<FakePushClient>();

}




