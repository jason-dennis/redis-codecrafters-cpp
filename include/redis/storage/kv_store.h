//
// Created by dede on 12/3/26.
//

#ifndef REDIS_STARTER_CPP_KV_STORE_H
#define REDIS_STARTER_CPP_KV_STORE_H
#include <unordered_map>
#include <string>
#include <string_view>
#include <optional>
#include <functional>
#include <chrono>
#include <redis/storage/string_hash.h>
namespace redis::storage {
    class kv_store {
    private:
        std::unordered_map<std::string,std::string, string_hash,std::equal_to<>> kv_map_;
        std::unordered_map<std::string, std::chrono::time_point<std::chrono::system_clock>,string_hash,std::equal_to<>> active_until_;
    public:

        void set(std::string key, std::string value);
        void set(std::string key, std::string value, std::chrono::milliseconds duration);
        std::optional<std::string> get(std::string_view key);

    };
}
#endif //REDIS_STARTER_CPP_KV_STORE_H