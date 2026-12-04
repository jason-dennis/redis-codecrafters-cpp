//
// Created by dede on 12/4/26.
//
#include <redis/network/poller.h>
#include <system_error>
#include <cerrno>
#include <stdexcept>
namespace redis::network {

    std::vector<poller::poll_event> poller::wait(int timeout) {
        int ready = ::poll(fds_.data(), fds_.size(), timeout);
        if (ready < 0) {
            if (errno == EAGAIN) {
                return {};
            }
            throw std::system_error(errno, std::system_category(), "poll");
        }
        std::vector<poll_event> ready_fds;
        ready_fds.reserve(ready);
        for (const auto& pfd : fds_) {
            if (pfd.revents == 0) continue;
            ready_fds.push_back({pfd.fd, pfd.revents});
        }
        return ready_fds;
    }

    void poller::add(int fd, short events) {
        if (index_.contains(fd)) {
            throw std::invalid_argument("poller::add: fd already registered");
        }
        index_[fd] = fds_.size();
        fds_.push_back({fd, events, 0});
    }

    void poller::modify(int fd, short events) {
        auto it = index_.find(fd);
        if (it == index_.end()) {
            throw std::invalid_argument("poller::modify: fd not registered");
        }
        fds_[it->second].events = events;
    }

    void poller::remove(int fd) {
        auto it = index_.find(fd);
        if (it == index_.end()) {
            throw std::invalid_argument("poller::remove: fd not registered");
        }
        fds_[it->second] = fds_.back();
        index_[fds_.back().fd] = it->second;
        index_.erase(fd);
        fds_.pop_back();
    }
}
