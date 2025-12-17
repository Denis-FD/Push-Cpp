#pragma once

#include <string>

enum PushType
{
    Type1,
    Type2
};

enum PushPriority
{
    Notification,
    Warning,
    Alert
};

class IPush
{
    PushType type;
    PushPriority priority;
    std::string payload;
};

class ClientSession
{
public:
    void enqueue(/*PushMessage msg*/);
};

class IClient
{
};

class IDatabaseManager
{
};

class IDispatcher
{
    void Post(/*IPush*/);
    void Stop();
};

class ClientRegistry
{
    /*get active clients*/
};

class Server
{
public:
    std::string start()
    {
        return "Server started";
    }

    std::string stop()
    {
        return "Server stopped";
    }
};