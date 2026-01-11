#pragma once

#include <string>

enum PushType { Type1, Type2 };

enum PushPriority { Notification, Warning, Alert };

class IPush {
public:
    PushType type;
    PushPriority priority;
    std::string payload;
};

enum class UserType {
    User,
    Admin
};
