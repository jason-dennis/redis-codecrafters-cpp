//
// Created by Ognean Jason Dennis on 27/11/2026.
//

#ifndef REDIS_STARTER_CPP_TCP_SERVER_HPP
#define REDIS_STARTER_CPP_TCP_SERVER_HPP
#include <netinet/in.h>
#include <sys/socket.h>
#include <utility>
#include <redis/network/socket.hpp>
#include <redis/network/client_connection.hpp>
namespace redis::network{
    class tcp_server{
    private:
        socket socket_;
        std::uint16_t port_;
    public:
        explicit tcp_server(std::uint16_t port);

        client_connection accept();

        uint16_t port(){return port_;}


    };
} // namespace
#endif //REDIS_STARTER_CPP_TCP_SERVER_HPP
