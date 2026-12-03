//
// Created by Ognean Jason Dennis on 27/11/2026.
//
#include <redis/network/client_connection.hpp>
#include <system_error>
namespace redis::network{
    std::size_t client_connection::send(std::span<const char> buffer) {
       auto sent = ::send(socket_.native_handle(), buffer.data(), buffer.size(), MSG_NOSIGNAL);
       if(sent == -1){
           throw std::system_error(errno, std::system_category(), "send");
       }
       return static_cast<std::size_t>(sent);
    }
    std::size_t client_connection::receive(std::span<char> buffer) {
        auto sz = ::recv(socket_.native_handle(), buffer.data(), buffer.size(), 0);
        if (sz == -1) {
            throw std::system_error(errno, std::system_category(), "recv");
        }
        return static_cast<std::size_t>(sz);
    }
}// namespace