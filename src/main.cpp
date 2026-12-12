#include <iostream>
#include <string>
#include <thread>
#include <redis/network/tcp_server.hpp>
#include <redis/resp/resp_protocol.h>
#include <redis/commands/command_dispatcher.h>
#include <redis/storage/kv_store.h>
#include <redis/storage/list_store.h>
#include <redis/network/event_loop.h>
#include <exception>
namespace net = redis::network;
int main(int argc, char **argv) {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    try{
        net::tcp_server server(6379);
        server.set_nonblocking();
        redis::storage::kv_store kstore;
        redis::storage::list_store lstore;
        redis::commands::command_dispatcher dispatcher(kstore, lstore);
        auto callback = [&](std::string& in_buf, std::string& out_buf) {
            while (true) {
                auto result = redis::resp::resp_protocol::decode(in_buf);
                if (result.status == redis::resp::parse_status::incomplete) {
                    break;
                }
                if (result.status ==redis::resp::parse_status::error) {
                    auto error = redis::resp::resp_protocol::encode_error("ERR Protocol error");
                    out_buf.append(error);
                    return true;
                }
                auto response = dispatcher.handle_command(result.args);
                out_buf.append(response);
                in_buf.erase(0,static_cast<int>(result.consumed));
            }
            return false;
        };
        net::event_loop ev(server,callback);
        ev.run();
    }
    catch(const std::exception& e){
        std::cerr<<e.what()<<'\n';
    }


    return 0;
}
