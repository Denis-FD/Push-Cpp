#pragma once

#include <boost/asio.hpp>
#include <string>
#include <vector>
#include <functional>
#include <chrono>

namespace client
{

    using boost::asio::ip::tcp;

    class TcpClient
    {
    public:
        TcpClient(boost::asio::io_context &io_context,
                  const std::string &host,
                  const std::string &port);

        void connect();
        void asyncSend(const std::string &message);
        void close();

        void setOnConnected(std::function<void()> callback);
        void setOnDisconnected(std::function<void()> callback);
        void setOnDataReceived(std::function<void(const std::vector<uint8_t> &)> callback);

    private:
        void doConnect();
        void doRead();
        void scheduleReconnect();

        boost::asio::io_context &io_context_;
        tcp::socket socket_;
        tcp::resolver resolver_;
        tcp::resolver::results_type endpoints_;

        std::string host_;
        std::string port_;

        std::vector<uint8_t> readBuffer_;

        bool shouldReconnect_;
        boost::asio::steady_timer reconnectTimer_;

        std::function<void()> onConnected_;
        std::function<void()> onDisconnected_;
        std::function<void(const std::vector<uint8_t> &)> onDataReceived_;
    };

} // namespace client
