//
// Created by dede on 12/4/26.
//
#include <redis/storage/kv_store.h>

namespace redis::storage {
    void kv_store::set(std::string key, std::string value) {
        if (active_until_.contains(key)) {
            active_until_.erase(key);
        }
        kv_map_.insert_or_assign(std::move(key), std::move(value));
    }

    std::optional<std::string> kv_store::get(std::string_view key) {
        auto it = kv_map_.find(key);
        if (it == kv_map_.end()) {
            return std::nullopt;
        }
        auto it1 = active_until_.find(key);
        if (it1 == active_until_.end()) {
            return it->second;
        }
        auto now = std::chrono::system_clock::now();
        if (now > it1->second) {
            return std::nullopt;
        }
        return it->second;
    }

    void kv_store::set(std::string key, std::string value, std::chrono::milliseconds duration) {
        kv_map_.insert_or_assign(key, std::move(value));
        active_until_.insert_or_assign(std::move(key),std::chrono::system_clock::now() + duration);
    }
}
