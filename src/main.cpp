#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <poll.h>
#include <unordered_map>
#include <unistd.h>
#include <algorithm>
#include <cctype>
#include <redis/network/tcp_server.hpp>
#include <redis/network/client_connection.hpp>
#include <redis/resp/resp_protocol.h>
namespace net = redis::network;
void clientConnection(net::client_connection client){

    while(true) {
        std::array<char, 1024> buffer;
        auto sz = client.receive(buffer);
        if(sz == 0){
            break;
        }

        std::string answer = "+PONG\r\n";
        auto sent = client.send(answer);
        if(sent != answer.size()){
            break;
        }
    }

}

int main(int argc, char **argv) {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    try{
        net::tcp_server server(6379);
        server.set_nonblocking();
        std::vector<pollfd> fds;
        fds.push_back({server.native_handle(), POLLIN, 0});

        std::unordered_map<int, std::string> out_buf;
        std::unordered_map<int, std::string> in_buf;
        std::unordered_map<int, redis::network::client_connection> clients;

        while (true) {
            int ready = poll(fds.data(), fds.size(), -1);

            if (ready < 0) {
                if (errno == EINTR) continue;
                throw std::system_error(errno, std::system_category(), "poll");
            }

            for (int i = static_cast<int>(fds.size()) - 1; i >= 0; --i) {
                auto& p = fds[i];
                if (p.revents == 0) continue;

                if (p.fd == server.native_handle()) {
                    while (true) {
                        auto server_response = server.accept();
                        if (!server_response.has_value()) break;
                        auto client = std::move(server_response.value());
                        client.set_nonblocking();
                        fds.push_back({client.native_handle(), POLLIN, 0});
                        out_buf[client.native_handle()];
                        in_buf[client.native_handle()];
                        int fd = client.native_handle();
                        clients.emplace(fd, std::move(client));
                        std::cerr<<fd<<"fd"<<'\n';
                    }
                    continue;
                }
                int fd = p.fd;
                bool close_it = false;

                if (p.revents & (POLLERR | POLLHUP | POLLNVAL)) {
                    close_it = true;
                }
                if (!close_it && (p.revents & POLLIN)) {
                    char buf[4096];
                    while (true) {
                        auto n = read(fd, buf, sizeof(buf));
                        std::cerr<<n<<"read"<<'\n';
                        if (n > 0) {
                            in_buf[fd].append(buf,n);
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
                        while (true) {
                            auto result = redis::resp::resp_protocol::decode(in_buf[fd]);
                            std::cerr<<static_cast<int>(result.status)<<"decode" <<'\n';
                            if (result.status == redis::resp::parse_status::incomplete) {
                                break;
                            }
                            if (result.status ==redis::resp::parse_status::error) {
                                auto error = redis::resp::resp_protocol::encode_error("ERR Protocol error");
                                out_buf[fd].append(error);
                                close_it = true;
                                break;
                            }
                            auto command = result.args[0];
                            std::ranges::transform(command, command.begin(), ::toupper);
                            if (command == "PING") {
                                auto response = redis::resp::resp_protocol::encode_simple_string("PONG");
                                out_buf[fd].append(response);
                            }
                            else if (command == "ECHO") {
                                auto response = redis::resp::resp_protocol::encode_bulk_string(result.args[1]);
                                out_buf[fd].append(response);
                            }
                            in_buf[fd].erase(0,static_cast<int>(result.consumed));
                        }
                    }
                }
                if (!close_it && (p.revents & POLLOUT)) {
                    std::string& ob = out_buf[fd];
                    auto n = write(fd, ob.data(), ob.size());
                    std::cerr<<n<<"write" <<'\n';
                    if (n > 0) {
                        ob.erase(0,n);
                    }
                    else if (n < 0  && errno != EAGAIN && errno != EWOULDBLOCK) {
                        close_it = true;
                    }
                }
                if (close_it) {
                    out_buf.erase(fd);
                    in_buf.erase(fd);
                    clients.erase(fd);
                    fds[i] = fds.back();
                    fds.pop_back();
                    std::cerr<<fd<<"closeit-fd"<<'\n';
                    continue;
                }

                p.events = POLLIN | (out_buf[fd].empty() ? 0 : POLLOUT);
            }
        }
    }
    catch(const std::system_error& e){
        std::cerr<<e.what();
    }


    return 0;
}
