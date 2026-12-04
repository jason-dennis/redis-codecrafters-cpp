//
// Created by Ognean Jason Dennis on 27/11/2026.
//

#ifndef REDIS_STARTER_CPP_CLIENT_CONNECTION_HPP
#define REDIS_STARTER_CPP_CLIENT_CONNECTION_HPP
#include <redis/network/socket.hpp>
#include <utility>
#include <span>
namespace redis::network{
    class client_connection{
    private:
        socket socket_;
    public:
        explicit client_connection(socket s):socket_(std::move(s)){}
        client_connection() = default;
        client_connection(client_connection&& other) noexcept : socket_(std::move(other.socket_)){}
        [[nodiscard]] ssize_t send(std::span<const char> buffer) const;
        [[nodiscard]]ssize_t receive(std::span<char> buffer)const ;
        [[nodiscard]] int native_handle() const noexcept { return socket_.native_handle(); }
        void set_nonblocking(){socket_.set_nonblocking();};

        ~client_connection() = default;
    };
} // namespace
#endif //REDIS_STARTER_CPP_CLIENT_CONNECTION_HPP
