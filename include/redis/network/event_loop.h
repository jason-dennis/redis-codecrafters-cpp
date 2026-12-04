//
// Created by dede on 12/4/26.
//

#ifndef REDIS_STARTER_CPP_EVENT_LOOP_H
#define REDIS_STARTER_CPP_EVENT_LOOP_H
#include <string>
#include <unordered_map>
#include <functional>
#include <redis/network/tcp_server.hpp>
#include <redis/network/poller.h>

namespace redis::network {
    using data_handler = std::function<bool(std::string&, std::string&)>;
    class event_loop {
    private:
        tcp_server& server_;
        data_handler callback_;
        poller poller_;
        std::unordered_map<int, std::string> out_buf_;
        std::unordered_map<int, std::string> in_buf_;
        std::unordered_map<int, client_connection> clients_;
    public:
        event_loop(tcp_server& server, data_handler callback);

        void run();
    };
}
#endif //REDIS_STARTER_CPP_EVENT_LOOP_H