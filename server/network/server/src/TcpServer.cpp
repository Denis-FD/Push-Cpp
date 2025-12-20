#include "TcpServer.h"

#include <iostream>

namespace server
{

    TcpServer::TcpServer(boost::asio::io_context &io_context, unsigned short port)
        : io_context_(io_context), acceptor_(io_context, tcp::endpoint(tcp::v4(), port)), nextSessionId_(1)
    {
        std::cout << "[Server] Created on port " << port << std::endl;
    }

    void TcpServer::setCallbacks(
        OnSessionConnectedCallback onConnected,
        OnSessionDisconnectedCallback onDisconnected,
        OnDataReceivedCallback onDataReceived)
    {
        onConnected_ = std::move(onConnected);
        onDisconnected_ = std::move(onDisconnected);
        onDataReceived_ = std::move(onDataReceived);
    }

    void TcpServer::start()
    {
        std::cout << "[Server] Starting..." << std::endl;
        doAccept();
    }

    void TcpServer::stop()
    {
        std::cout << "[Server] Stopping..." << std::endl;
        acceptor_.close();
        sessions_.clear();
    }

    void TcpServer::broadcast(const std::vector<uint8_t> &data)
    {
        std::cout << "[Server] Broadcasting to " << sessions_.size()
                  << " clients, " << data.size() << " bytes" << std::endl;

        for (auto &[id, session] : sessions_)
        {
            if (session && session->isConnected())
            {
                std::cout << "[Server] Sending to session " << id << std::endl;
                session->asyncSend(data);
            }
        }
    }

    void TcpServer::removeSession(SessionId id)
    {
        std::cout << "[Server] Removing session " << id << std::endl;
        sessions_.erase(id);

        if (onDisconnected_)
        {
            onDisconnected_(id);
        }
    }

    void TcpServer::doAccept()
    {
        acceptor_.async_accept(
            [this](boost::system::error_code ec, tcp::socket socket)
            {
                if (!ec)
                {
                    auto endpoint = socket.remote_endpoint();
                    std::cout << "[Server] New connection from "
                              << endpoint.address().to_string()
                              << ":" << endpoint.port() << std::endl;

                    SessionId id = nextSessionId_++;
                    auto session = std::make_shared<ClientSession>(std::move(socket), id);

                    session->setOnDisconnect([this](SessionId sid)
                                             { removeSession(sid); });

                    session->setOnDataReceived(onDataReceived_);

                    sessions_[id] = session;

                    if (onConnected_)
                    {
                        onConnected_(id, session);
                    }

                    session->start();
                }
                else
                {
                    std::cerr << "[Server] Accept error: " << ec.message() << std::endl;
                }

                doAccept();
            });
    }

} // namespace server
