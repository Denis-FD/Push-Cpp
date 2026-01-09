#include "client_console_ui.h"

#include <iostream>
#include <sstream>

using namespace console_ui;

ConsoleUI::ConsoleUI(IPushClient& client) : client_(client) {
    client_.setHandler(this);
}

void ConsoleUI::run() {
    printHelp();

    while (running_) {
        std::cout << "> ";

        std::string cmd;
        std::getline(std::cin, cmd);

        processCommand(cmd);
    }
}

void ConsoleUI::processCommand(const std::string& cmd) {
    if (cmd == "connect") {
        handleConnect();
    } else if (cmd == "status") {
        handleStatus();
    } else if (cmd == "login") {
        handleLogin();
    } else if (cmd == "send") {
        handleSend();
    } else if (cmd == "history") {
        handleHistory();
    } else if (cmd == "logout") {
        handleLogout();
    } else if (cmd == "disconnect") {
        handleDisconnect();
    } else if (cmd == "exit") {
        handleExit();
    } else if (cmd == "help") {
        printHelp();
    } else {
        printMsg(ConsoleMsgType::Error, "Unknown command. Type 'help'");
    }
}

void ConsoleUI::onConnected() {
    wasConnected_ = true;

    printMsg(ConsoleMsgType::System, "You have been successfully connected, welcome!");
}

void ConsoleUI::onDisconnected() {
    wasConnected_ = false;
    sessionHistory_.clear();

    printMsg(ConsoleMsgType::System, "Disconnected");
}

void ConsoleUI::onRoleChanged(UserRole role) {
    std::ostringstream oss;
    oss << "Role changed to " << role;
    if (client_.currentRole() != UserRole::Unknown) {
        printMsg(ConsoleMsgType::System, "Login success. " + oss.str());
        return;
    }
    printMsg(ConsoleMsgType::System, oss.str());
}

void ConsoleUI::onPushReceived(const PushMessage& msg) {
    sessionHistory_.push_back(msg);
    printWithColor(formatPush(msg), colorForPriority(msg.priority));
}

void ConsoleUI::onPushSent(const PushMessage&) {
    printMsg(ConsoleMsgType::System, "Push sent");
}

void ConsoleUI::onError(const std::string& error) {
    printMsg(ConsoleMsgType::Error, error);
}

void ConsoleUI::printHelp() {
    std::cout << "Commands:\n"
              << "  connect     - connect to server\n"
              << "  login       - login (connect first)\n"
              << "  status      - show connection status (after connect)\n"
              << "  send        - send push (admin only)\n"
              << "  history     - show push history\n"
              << "  logout      - logout from current session\n"
              << "  disconnect  - disconnect from server\n"
              << "  exit        - logout (if needed) and quit\n"
              << "  help        - show available commands\n";
}

void ConsoleUI::handleConnect() {
    if (wasConnected_) {
        printMsg(ConsoleMsgType::Error, "Already connected");
        return;
    }

    std::string ip;
    std::string portStr;

    std::cout << "Server IP: ";
    std::getline(std::cin, ip);

    // TO DO (Stas B.) Change this "if" on proper IP input check
    if (ip.empty()) {
        printMsg(ConsoleMsgType::Error, "Invalid IP address");
        return;
    }

    std::cout << "Port: ";
    std::getline(std::cin, portStr);

    int port = 0;
    try {
        port = std::stoi(portStr);
    } catch (...) {
        printMsg(ConsoleMsgType::Error, "Port must be a number");
        return;
    }

    if (port <= 0 || port > 65535) {
        printMsg(ConsoleMsgType::Error, "Port must be in range 1 - 65535");
        return;
    }

    client_.connect(ip, port);
}

void ConsoleUI::handleStatus() {
    printMsg(ConsoleMsgType::System, "You're now connected to: " + client_.connectionInfo());
}

void ConsoleUI::handleLogin() {
    if (client_.currentRole() != UserRole::Unknown) {
        printMsg(ConsoleMsgType::Error, "Already logged in");
        return;
    }

    if (!wasConnected_) {
        printMsg(ConsoleMsgType::Error, "Not connected to server, please connect first");
        return;
    }

    std::string login, password;
    std::cout << "login: ";
    std::getline(std::cin, login);
    std::cout << "password: ";
    std::getline(std::cin, password);

    client_.login(login, password);
}

void ConsoleUI::handleLogout() {
    if (client_.currentRole() == UserRole::Unknown) {
        printMsg(ConsoleMsgType::Error, "Not logged in");
        return;
    }
    client_.logout();
}

void ConsoleUI::handleDisconnect() {
    if (!wasConnected_) {
        printMsg(ConsoleMsgType::Error, "Not connected");
        return;
    }
    sessionHistory_.clear();
    client_.disconnect();
}

void ConsoleUI::handleSend() {
    if (client_.currentRole() != UserRole::Admin) {
        printMsg(ConsoleMsgType::Error, "Only admin can send pushes");
        return;
    }

    PushMessage msg;

    std::cout << "Text: ";
    std::getline(std::cin, msg.text);

    int type, priority;
    std::cout << "Type (0=Type1,1=Type2): ";
    std::cin >> type;
    std::cout << "Priority (0=Low,1=Normal,2=High,3=Urgent): ";
    std::cin >> priority;
    std::cin.ignore();

    msg.type = static_cast<PushType>(type);
    msg.priority = static_cast<PushPriority>(priority);

    client_.sendPush(msg);
}

void ConsoleUI::handleHistory() {
    if (sessionHistory_.empty()) {
        printMsg(ConsoleMsgType::System, "No push history");
        return;
    }

    for (const auto& msg : sessionHistory_) {
        printWithColor("[HISTORY] " + formatPush(msg), colorForPriority(msg.priority));
    }
}

size_t ConsoleUI::historySize() const {
    return sessionHistory_.size();
}

void ConsoleUI::handleExit() {
    if (wasConnected_) {
        // If login already
        if (client_.currentRole() != UserRole::Unknown) {
            client_.logout();
        }
        client_.disconnect();
    }

    running_ = false;

    printMsg(ConsoleMsgType::System, "Now exiting, Bye bye!");
}

const char* ConsoleUI::colorForPriority(PushPriority p) const {
    switch (p) {
        case PushPriority::Low:
            return ConsoleColor::CYAN;
        case PushPriority::Normal:
            return ConsoleColor::GREEN;
        case PushPriority::High:
            return ConsoleColor::YELLOW;
        case PushPriority::Urgent:
            return ConsoleColor::BR_RED;
    }
    return ConsoleColor::RESET;
}

std::string ConsoleUI::formatPush(const PushMessage& msg) const {
    std::ostringstream oss;
    oss << "[PUSH][" << msg.type << "] " << msg.text;
    return oss.str();
}

void ConsoleUI::printWithColor(const std::string& text, const char* color) const {
    std::cout << color << text << ConsoleColor::RESET << "\n";
}

constexpr ConsoleUI::ConsoleMsgStyle ConsoleUI::styleFor(ConsoleMsgType t) {
    switch (t) {
        // TO DO (Stas B.) Add [SYSTEM] + ConsoleColor::GREEN for success connect/login
        //  and [SYSTEM] + ConsoleColor::BR_RED for failure
        case ConsoleMsgType::System:
            return {"[SYSTEM]", ConsoleColor::CYAN};
        case ConsoleMsgType::Error:
            return {"[ERROR]", ConsoleColor::YELLOW};
    }
    return {"", ConsoleColor::RESET};
}

void ConsoleUI::printMsg(ConsoleMsgType type, const std::string& msg) {
    const auto style = styleFor(type);
    std::string line = std::string(style.label) + " " + msg;

    printWithColor(line, style.color);
}
