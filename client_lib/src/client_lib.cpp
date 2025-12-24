// client_lib.cpp

#include "client_lib.h"

namespace client_lib {

// User client class
class UserClient : public IPushClient {
public:
    UserClient(boost::asio::io_context& ioContext, std::shared_ptr<IClientEventHandler> handler);

    void startRead() override;

    void sendMessage(const std::string& payload) override;
    void sendPush(const std::string& payload) override;

    ClientType getRole() override;

private:
    // void onRead(...); - read smth

    boost::asio::io_context& ioContext_;
    tcp::socket socket_;
    std::shared_ptr<IClientEventHandler> handler_;
    std::array<char, 1024> buffer_;
};

// TODO (i.khomich): analyze & possibly refactor the logic
// Admin client class
class AdminClient : public UserClient {
public:
    AdminClient(boost::asio::io_context& ioContext, std::shared_ptr<IClientEventHandler> handler) :
        UserClient(ioContext, handler) {}

    void sendPush(const std::string& payload) override;

    ClientType getRole() override;
};

std::string_view clientTypeToString(ClientType client_type) {
    switch (client_type) {
        case ClientType::Admin:
            return "admin";
        case ClientType::User:
            return "user";
        case ClientType::Unknown:
        default:
            return "unknown";
    }
}

ClientType stringToClientType(std::string_view client_type_str) {
    // TODO: case-insensitive version
    if (client_type_str == "admin") {
        return ClientType::Admin;
    }
    if (client_type_str == "user") {
        return ClientType::User;
    }
    return ClientType::Unknown;
}

UserClient::UserClient(boost::asio::io_context& ioContext, std::shared_ptr<IClientEventHandler> handler) :
    ioContext_(ioContext), socket_(ioContext), handler_(handler) {}

void UserClient::startRead() {
    socket_.async_read_some(boost::asio::buffer(buffer_), [this](boost::system::error_code ec, std::size_t length) {
        if (!ec) {
            std::string message(buffer_.data(), length);
            handler_->onPushMessage(message);

            startRead();
        } else {
            handler_->onError(ec.message());
        }
    });
}

void UserClient::sendMessage(const std::string& payload) {
    boost::asio::async_write(socket_,
                             boost::asio::buffer(payload),
                             [this](const boost::system::error_code& ec, std::size_t) {
                                 if (ec) {
                                     handler_->onError(ec.message());
                                 }
                             });
}

void UserClient::sendPush(const std::string& payload) {
    handler_->onError("User client doesn't support sendPush");
}

ClientType UserClient::getRole() {
    return ClientType::User;
}

void AdminClient::sendPush(const std::string& payload) {
    sendMessage("PUSH" + payload);
}

ClientType AdminClient::getRole() {
    return ClientType::Admin;
}

std::optional<ClientType> authorizeClient(std::string_view username, std::string_view password) {
    std::optional<ClientType> result;

    if (username == ADMIN_TEST_LOGIN && password == ADMIN_TEST_PASSWORD) {
        return ClientType::Admin;
    }

    if (username == USER_TEST_LOGIN && password == USER_TEST_PASSWORD) {
        return ClientType::User;
    }

    return result;
}

// TODO (i.khomich): цикл ввода-вывода имеется ввиду цикл обмена данными между клиентом и сервером,
// то есть процесс получения пушей, переподключение в случае разрыва связи
// fix this
void userInputLoop(IPushClient& client) {
    std::string input;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        if (input == "exit") {
            break;
        }

        if (input.size() != 0) {
            std::cout << "You are in userLoop, type \"exit\" to quit" << std::endl;
        }
    }
}

std::unique_ptr<IPushClient> UserClientFactory::createUser(boost::asio::io_context& ioContext,
                                                           std::shared_ptr<IClientEventHandler> handler,
                                                           const AuthResponse& userdata) {
    if (userdata.role == ClientType::Admin) {
        return std::make_unique<AdminClient>(ioContext, handler);
    } else if (userdata.role == ClientType::User) {
        return std::make_unique<UserClient>(ioContext, handler);
    } else {
        throw std::invalid_argument("Unknown role");
    }
}

void ClientApp::connect(const std::string& host, int port) {
    if (connected_) {
        handler_->onError("Already connected");
        return;
    }

    tcp::resolver resolver(*ioContext_);
    auto endpoints = resolver.resolve(host, std::to_string(port));

    boost::asio::async_connect(socket_, endpoints, [this](const boost::system::error_code& ec, const tcp::endpoint&) {
        if (!ec) {
            handler_->onConnectionStatusChanged(true);
            connected_ = true;
        } else {
            handler_->onError(ec.message());
        }
    });
}

void ClientApp::disconnect() {
    if (connected_) {
        boost::system::error_code ec;
        socket_.shutdown(tcp::socket::shutdown_both, ec);
        socket_.close(ec);
        connected_ = false;
        handler_->onConnectionStatusChanged(false);
    }
}

std::optional<ClientType> ClientApp::login(const std::string& login, const std::string& password) {
    try {
        auto userdata = requestRoleFromServer(login, password);

        currentUser_ = UserClientFactory::createUser(*ioContext_, handler_, userdata);

        return userdata.role;
    } catch (const std::exception& e) {
        std::cerr << "Login failed: " << e.what() << std::endl;
        return std::nullopt;
    }
}

IPushClient* ClientApp::getCurrentUser() {
    if (currentUser_) {
        return currentUser_.get();
    } else {
        return nullptr;
    }
}

AuthResponse ClientApp::requestRoleFromServer(const std::string& login, const std::string& password) {
    // TODO: implement request to server
    return AuthResponse{"123456", ClientType::User, 123};
}

}  // namespace client_lib
