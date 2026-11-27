#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <vector>
#include <thread>
#include <redis/network/tcp_server.hpp>
#include <redis/network/client_connection.hpp>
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
        while(true){
           auto client =  server.accept();
           std::thread t(clientConnection, std::move(client));
           t.detach();
        }
    }
    catch(const std::system_error& e){
        std::cerr<<e.what();
    }


    return 0;
}
