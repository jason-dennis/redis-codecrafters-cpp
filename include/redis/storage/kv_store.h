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
namespace redis::storage {
    class kv_store {
    private:
        struct string_hash {
            using is_transparent = void;
            std::size_t operator()(std::string_view s) const noexcept {
                return std::hash<std::string_view>{}(s);
            }
        };
        std::unordered_map<std::string,std::string, string_hash,std::equal_to<>> kv_map_;
    public:

        void set(std::string key, std::string value) {
            kv_map_.insert_or_assign(std::move(key), std::move(value));
        }

        std::optional<std::string> get(std::string_view key) {
            auto it = kv_map_.find(key);
            if (it == kv_map_.end()) {
                return std::nullopt;
            }
            return it->second;
        }

    };
}
#endif //REDIS_STARTER_CPP_KV_STORE_H