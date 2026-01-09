// client_lib.h
// TODO (i.khomich): discuss with the team file storing logic - separate headers from src or not

#pragma once

#include <array>
#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace client_lib {

namespace net = boost::asio;

using tcp = net::ip::tcp;

const std::string ADMIN_TEST_LOGIN = "admin";
const std::string ADMIN_TEST_PASSWORD = "admin_pass";
const std::string USER_TEST_LOGIN = "user";
const std::string USER_TEST_PASSWORD = "user_pass";

// TODO (i.khomich): figure out whether we need this and in what form if yes
enum ClientType { Unknown, Admin, User };

std::string_view clientTypeToString(ClientType client_type);

ClientType stringToClientType(std::string_view client_type_str);

// Interface for push message handler
class IClientEventHandler {
public:
    virtual ~IClientEventHandler() = default;

    // handle push messages
    virtual void onPushMessage(const std::string& message) = 0;

    // handle connection status changed
    virtual void onConnectionStatusChanged(bool connected) = 0;

    // handle errors
    virtual void onError(const std::string& error) = 0;
};

// TODO (i.khomich): "интерфейс не должен диктовать детали реализации" fix this
// Interface client class
class IPushClient : public std::enable_shared_from_this<IPushClient> {
public:
    virtual ~IPushClient() = default;

    virtual void startRead() = 0;

    virtual void sendMessage(const std::string& payload) = 0;
    virtual void sendPush(const std::string& payload) = 0;

    virtual ClientType getRole() = 0;
};

std::optional<ClientType> authorizeClient(std::string_view username, std::string_view password);

// Base for User input loop
void userInputLoop(IPushClient& client);

struct AuthResponse {
    std::string token;
    ClientType role;
    int user_id;
};

class UserClientFactory {
public:
    static std::unique_ptr<IPushClient> createUser(boost::asio::io_context& ioContext,
                                                   std::shared_ptr<IClientEventHandler> handler,
                                                   const AuthResponse& userdata);
};

class ClientApp {
public:
    ClientApp(std::shared_ptr<IClientEventHandler> handler) :
        ioContext_(std::make_unique<boost::asio::io_context>()), socket_(*ioContext_), handler_(handler) {}

    void connect(const std::string& host, int port);
    void disconnect();

    std::optional<ClientType> login(const std::string& login, const std::string& password);

    IPushClient* getCurrentUser();

private:
    std::unique_ptr<boost::asio::io_context> ioContext_;
    tcp::socket socket_;
    std::unique_ptr<IPushClient> currentUser_;
    std::shared_ptr<IClientEventHandler> handler_;
    bool connected_ = false;

    // Request role from server
    AuthResponse requestRoleFromServer(const std::string& login, const std::string& password);
};

}  // namespace client_lib
