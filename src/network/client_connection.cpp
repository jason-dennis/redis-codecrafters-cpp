//
// Created by Ognean Jason Dennis on 27/11/2026.
//
#include <redis/network/client_connection.hpp>
#include <sys/socket.h>
namespace redis::network{
    ssize_t client_connection::send(std::span<const char> buffer) const{
       auto sent = ::send(socket_.native_handle(), buffer.data(), buffer.size(), MSG_NOSIGNAL);
       return sent;
    }
    ssize_t client_connection::receive(std::span<char> buffer) const{
        auto sz = ::recv(socket_.native_handle(), buffer.data(), buffer.size(), 0);
        return sz;
    }
}// namespace