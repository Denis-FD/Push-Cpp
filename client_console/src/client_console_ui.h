#pragma once


#include <string>
#include <vector>
#include "fake_push_client.h"

namespace ConsoleColor {
    inline constexpr const char* RESET = "\033[0m";
    inline constexpr const char* CYAN = "\033[36m";
    inline constexpr const char* GREEN = "\033[32m";
    inline constexpr const char* YELLOW = "\033[33m";
    inline constexpr const char* BR_RED = "\033[91m";
}

using PushHistory = std::vector<PushMessage>;

namespace console_ui {

class ConsoleUI : public IMessageHandler {
public:
    explicit ConsoleUI(IPushClient& client);

    void run();

    // IMessageHandler
    void onConnected() override;
    void onDisconnected() override;
    void onRoleChanged(UserRole newRole) override;
    void onPushReceived(const PushMessage& msg) override;
    void onPushSent(const PushMessage& msg) override;
    void onError(const std::string& error) override;

    // for tests
    size_t historySize() const;

private:
    enum class ConsoleMsgType {
        System,
        Error
    };

    struct ConsoleMsgStyle {
        const char* label;
        const char* color;
    };

    // Ties the message type with a color (system and error only!). Doesn't affect the color of push notifications.
    // The color of push messages depends on their priority.
    // When calling the 'history' command, the color of messages in the output will be the same as when they were sent.
    static constexpr ConsoleMsgStyle styleFor(ConsoleMsgType t);

    void processCommand(const std::string& cmd);
    // command handlers    
    void handleConnect();
    void handleLogin();
    void handleSend();
    void handleHistory();
    void handleLogout();
    void handleDisconnect();
    void handleStatus();
    void handleExit();

    // helpers
    void printHelp();
    void printWithColor(const std::string& text, const char* color) const;
    const char* colorForPriority(PushPriority p) const;
    std::string formatPush(const PushMessage& msg) const;
    void printMsg(ConsoleMsgType type, const std::string& msg);

    IPushClient& client_;    
    bool running_ = true;

    //TO DO (Stas B.) Implement in client class method "isConnected()" and call that instead
    bool wasConnected_ = false;

    //TO DO (Stas B.) Most likely, in the future, we will need to move to a hash table, with timestamps as keys.
    std::vector<PushMessage> sessionHistory_;
};

} // namespace console_ui



