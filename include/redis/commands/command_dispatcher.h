//
// Created by dede on 12/3/26.
//

#ifndef REDIS_STARTER_CPP_COMMAND_DISPATCHER_H
#define REDIS_STARTER_CPP_COMMAND_DISPATCHER_H
#include <redis/storage/kv_store.h>
#include <redis/storage/list_store.h>
#include <unordered_map>
#include <string>
#include <functional>
#include <span>
namespace redis::commands {
    class command_dispatcher {
    private:
        storage::kv_store& kv_store_;
        storage::list_store& list_store_;
        std::unordered_map<std::string,std::function<std::string(std::span<const std::string>)>> handlers_;
        std::optional<std::chrono::milliseconds> parse_expiry(const std::string& option, const std::string& value);
        std::optional<std::chrono::milliseconds> to_milliseconds(const std::string& s);
        std::optional<std::chrono::seconds> to_seconds(const std::string& s);
        void transform_arg(std::string& arg);
        std::optional<int> to_value(const std::string& s);
        std::optional<long long> to_value_ll(const std::string& s);
    public:
        command_dispatcher(storage::kv_store& store, storage::list_store& lstore);

        std::string handle_ping(std::span<const std::string> args);
        std::string handle_echo(std::span<const std::string> args);
        std::string handle_get(std::span<const std::string> args);
        std::string handle_set(std::span<const std::string> args);
        std::string handle_command(std::span<const std::string> args);
        std::string handle_rpush(std::span<const std::string> args);
        std::string handle_lpush(std::span<const std::string> args);
        std::string handle_lrange(std::span<const std::string> args);
        std::string handle_llen(std::span<const std::string> args);
        std::string handle_lpop(std::span<const std::string> args);
    };
}
#endif //REDIS_STARTER_CPP_COMMAND_DISPATCHER_H