#include <optional>
#include <string>

class IPushClient {
public:
    void connect();
    void startRead();

private:
    //void onRead(...); - read smth

    //socket
    //buffer?
};

enum ClientType {
    Admin,
    User
};

std::optional<ClientType> authorizeClient(std::string username, std::string password) {
    std::optional<ClientType> result;
    if (username == "aaaaa") result = ClientType::Admin;
    if (username == "uuuuu") result = ClientType::User;
    return result;
}

void pushAdmin(std::string payload) {

}