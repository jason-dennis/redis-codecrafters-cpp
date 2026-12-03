//
// Created by Ognean Jason Dennis on 27/11/2026.
//
#include <redis/network/socket.hpp>
#include <unistd.h>
#include <system_error>
#include <fcntl.h>
namespace redis::network{
    socket &socket::operator=(socket &&other) noexcept {
        if (this != &other) {
            if (fd_ != -1) {
                ::close(fd_);
            }
            fd_ = std::exchange(other.fd_, -1);
        }
        return *this;
    }

    void socket::open(int domain, int type, int protocol) {
        close();
        int fd = ::socket(domain, type, protocol);
        if (fd == -1) {
            throw std::system_error(errno, std::system_category(), "socket");
        }
        fd_ = fd;
    }

    void socket::close() noexcept {
        if (fd_ != -1) {
            ::close(fd_);
            fd_ = -1;
        }
    }

    socket::~socket() {
        close();
    }

    void socket::set_option(int level, int name, int value) {
        if(::setsockopt(fd_, level, name, &value, sizeof(value))){
            throw std::system_error(errno, std::system_category(), "setsocket");
        }
    }

    void socket::set_nonblocking() {
        int flags = fcntl(fd_, F_GETFL, 0);
        fcntl(fd_, F_SETFL, flags | O_NONBLOCK);
    }
} // namespace