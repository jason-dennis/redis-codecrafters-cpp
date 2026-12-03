//
// Created by Ognean Jason Dennis on 27/11/2026.
//

#ifndef REDIS_STARTER_CPP_SOCKET_HPP
#define REDIS_STARTER_CPP_SOCKET_HPP
#include <sys/socket.h>
#include <utility>
namespace redis::network{
    class socket {
    private:
        int fd_;

    public:
        socket() : fd_(-1) {}
        explicit socket(int fd) : fd_(fd) {}

        socket(socket&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
        socket& operator=(socket&& other) noexcept;

        socket(const socket&) = delete;
        socket& operator=(const socket&) = delete;

        ~socket();

        void open(int domain, int type, int protocol = 0);
        void close() noexcept;
        void set_option(int level, int name, int value);
        void set_nonblocking();

        bool is_open() const noexcept { return fd_ != -1; }
        int native_handle() const noexcept { return fd_; }
    };
}
#endif //REDIS_STARTER_CPP_SOCKET_HPP
