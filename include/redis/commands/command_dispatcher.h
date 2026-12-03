//
// Created by dede on 12/3/26.
//

#ifndef REDIS_STARTER_CPP_COMMAND_DISPATCHER_H
#define REDIS_STARTER_CPP_COMMAND_DISPATCHER_H
#include <redis/storage/kv_store.h>
#include <unordered_map>
#include <string>
#include <functional>
#include <span>
namespace redis::commands {
    class command_dispatcher {
    private:
        storage::kv_store& store_;
        std::unordered_map<std::string,std::function<std::string(std::span<const std::string>)>> handlers_;

    public:
        command_dispatcher(storage::kv_store& store);
        std::string handle_ping(std::span<const std::string> args);
        std::string handle_echo(std::span<const std::string> args);
        std::string handle_get(std::span<const std::string> args);
        std::string handle_set(std::span<const std::string> args);

        std::string handle_command(std::span<const std::string> args);

    };
}
#endif //REDIS_STARTER_CPP_COMMAND_DISPATCHER_H