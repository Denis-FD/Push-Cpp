#include "TcpClient.h"
#include <iostream>

namespace client
{

    TcpClient::TcpClient(boost::asio::io_context &io_context,
                         const std::string &host,
                         const std::string &port)
        : io_context_(io_context), socket_(io_context), resolver_(io_context), host_(host), port_(port), readBuffer_(1024), shouldReconnect_(true), reconnectTimer_(io_context)
    {
        std::cout << "[Client] Created for " << host << ":" << port << std::endl;
    }

    void TcpClient::setOnConnected(std::function<void()> callback)
    {
        onConnected_ = std::move(callback);
    }

    void TcpClient::setOnDisconnected(std::function<void()> callback)
    {
        onDisconnected_ = std::move(callback);
    }

    void TcpClient::setOnDataReceived(std::function<void(const std::vector<uint8_t> &)> callback)
    {
        onDataReceived_ = std::move(callback);
    }

    void TcpClient::connect()
    {
        std::cout << "[Client] Resolving " << host_ << ":" << port_ << std::endl;

        endpoints_ = resolver_.resolve(host_, port_);
        doConnect();
    }

    void TcpClient::doConnect()
    {
        boost::asio::async_connect(
            socket_,
            endpoints_,
            [this](boost::system::error_code ec, tcp::endpoint)
            {
                if (!ec)
                {
                    std::cout << "[Client] Connected to server" << std::endl;

                    if (onConnected_)
                    {
                        onConnected_();
                    }

                    doRead();
                }
                else
                {
                    std::cerr << "[Client] Connect error: " << ec.message() << std::endl;

                    if (shouldReconnect_)
                    {
                        scheduleReconnect();
                    }
                }
            });
    }

    void TcpClient::doRead()
    {
        socket_.async_read_some(
            boost::asio::buffer(readBuffer_),
            [this](boost::system::error_code ec, std::size_t length)
            {
                if (!ec)
                {
                    std::cout << "[Client] Received " << length << " bytes: ";

                    for (size_t i = 0; i < length; ++i)
                    {
                        std::cout << readBuffer_[i];
                    }
                    std::cout << std::endl;

                    if (onDataReceived_)
                    {
                        std::vector<uint8_t> data(readBuffer_.begin(), readBuffer_.begin() + length);
                        onDataReceived_(data);
                    }

                    doRead();
                }
                else
                {
                    std::cerr << "[Client] Read error: " << ec.message() << std::endl;

                    if (onDisconnected_)
                    {
                        onDisconnected_();
                    }

                    socket_.close();

                    if (shouldReconnect_)
                    {
                        scheduleReconnect();
                    }
                }
            });
    }

    void TcpClient::asyncSend(const std::string &message)
    {
        std::vector<uint8_t> data(message.begin(), message.end());

        boost::asio::async_write(
            socket_,
            boost::asio::buffer(data),
            [this, message](boost::system::error_code ec, std::size_t length)
            {
                if (!ec)
                {
                    std::cout << "[Client] Sent " << length << " bytes: " << message << std::endl;
                }
                else
                {
                    std::cerr << "[Client] Send error: " << ec.message() << std::endl;
                }
            });
    }

    void TcpClient::scheduleReconnect()
    {
        std::cout << "[Client] Reconnecting in 3 seconds..." << std::endl;

        reconnectTimer_.expires_after(std::chrono::seconds(3));
        reconnectTimer_.async_wait([this](boost::system::error_code ec)
                                   {
        if (!ec) {
            std::cout << "[Client] Attempting to reconnect..." << std::endl;
            doConnect();
        } });
    }

    void TcpClient::close()
    {
        std::cout << "[Client] Closing connection" << std::endl;
        shouldReconnect_ = false;

        boost::system::error_code ec;
        socket_.close(ec);
        reconnectTimer_.cancel();
    }

} // namespace client
