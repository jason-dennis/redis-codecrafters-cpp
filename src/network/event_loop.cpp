//
// Created by dede on 12/4/26.
//
#include <redis/network/event_loop.h>

namespace redis::network {
    event_loop::event_loop(tcp_server& server, data_handler callback):server_(server), callback_(std::move(callback)){
    }
    void event_loop::run() {
        poller_.add(server_.native_handle());
        while (true) {
            auto fds = poller_.wait(-1);
            if (fds.empty()) continue;
            for (const auto& [fd, revents] : fds) {
                if (fd == server_.native_handle()) {
                    while (true) {
                        auto server_response = server_.accept();
                        if (!server_response.has_value()) break;
                        auto client = std::move(server_response.value());
                        client.set_nonblocking();
                        poller_.add(client.native_handle());
                        out_buf_[client.native_handle()];
                        in_buf_[client.native_handle()];
                        int cfd = client.native_handle();
                        clients_.emplace(cfd, std::move(client));
                    }
                    continue;
                }
                bool close_it = false;

                if (revents & (POLLERR | POLLHUP | POLLNVAL)) {
                    close_it = true;
                }

                if (!close_it && (revents & POLLIN)) {
                    char buf[4096];
                    while (true) {
                        auto n = clients_[fd].receive(buf);
                        if (n > 0) {
                            in_buf_[fd].append(buf,n);
                        }
                        else if (n == 0) {
                            close_it = true;
                            break;
                        }
                        else {
                            if (errno != EAGAIN && errno != EWOULDBLOCK) close_it = true;
                            break;
                        }
                    }
                    if (!close_it) {
                        close_it = callback_(in_buf_[fd], out_buf_[fd]);
                    }
                }
                if (!close_it && (revents & POLLOUT)) {
                    std::string& ob = out_buf_[fd];
                    auto n = clients_[fd].send(ob);
                    if (n > 0) {
                        ob.erase(0,n);
                    }
                    else if (n < 0  && errno != EAGAIN && errno != EWOULDBLOCK) {
                        close_it = true;
                    }
                }
                if (close_it) {
                    out_buf_.erase(fd);
                    in_buf_.erase(fd);
                    clients_.erase(fd);
                    poller_.remove(fd);
                    continue;
                }
                poller_.modify(fd, POLLIN | (out_buf_[fd].empty() ? 0 : POLLOUT));
            }
        }
    }
}