//
// Created by Ognean Jason Dennis on 27/11/2026.
//
#include <redis/network/tcp_server.hpp>
#include<system_error>
#include <cstdint>
namespace redis::network{
    tcp_server::tcp_server(std::uint16_t port):port_(port) {
        socket_.open(AF_INET, SOCK_STREAM, 0);
        socket_.set_option(SOL_SOCKET, SO_REUSEADDR, 1);

        struct sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(port_);

        if (::bind(socket_.native_handle(),reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) != 0) {
            throw std::system_error(errno, std::system_category(), "bind");
        }

        int connection_backlog = 5;
        if (::listen(socket_.native_handle(), connection_backlog) != 0) {
            throw std::system_error(errno, std::system_category(), "listen");
        }
    }

    std::optional<client_connection> tcp_server::accept() {
        struct sockaddr_in client_addr{};
        socklen_t  client_addr_len = sizeof(client_addr);
        auto client_fd = ::accept(socket_.native_handle(),reinterpret_cast<sockaddr*>(&client_addr), &client_addr_len);
        if(client_fd == -1 && errno != EAGAIN && errno != EWOULDBLOCK){
            throw std::system_error(errno, std::system_category(), "accept");
        }
        if (client_fd == -1) {
            return std::nullopt;
        }
        return client_connection(socket(client_fd));
    }

    void tcp_server::set_nonblocking() {
        socket_.set_nonblocking();
    }
}//namespace
