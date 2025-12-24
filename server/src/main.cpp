#include "server.h"
#include <iostream>
#include <memory>

int main() {
    Server server;

    std::cout << server.start() << std::endl;

    server.PostPushNotification(
        std::make_shared<IPush>(Type1, Notification, "Hello, world!")
    );

    server.PostPushNotification(
        std::make_shared<IPush>(Type2, Warning, "Low battery!")
    );

    server.PostPushNotification(
        std::make_shared<IPush>(Type1, Alert, "Critical error!")
    );

    std::cout << server.stop() << std::endl;

    return 0;
}
