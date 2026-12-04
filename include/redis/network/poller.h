//
// Created by dede on 12/4/26.
//

#ifndef REDIS_STARTER_CPP_POLLER_H
#define REDIS_STARTER_CPP_POLLER_H
#include <vector>
#include <unordered_map>
#include <poll.h>
namespace redis::network{
    class poller {
    private:
        struct poll_event {
            int fd;
            int revents;
        };
        std::vector<pollfd> fds_;
        std::unordered_map<int, std::size_t> index_;
    public:
        std::vector<poll_event> wait(int timeout);
        void add(int fd, short events = POLLIN);
        void modify(int fd, short events);
        void remove(int fd);
    };
}
#endif //REDIS_STARTER_CPP_POLLER_H
