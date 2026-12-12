//
// Created by dede on 12/12/26.
//
#include <redis/storage/list_store.h>

namespace redis::storage {
    std::size_t list_store::push(std::string key, std::string value) {
        auto it = list_map_.try_emplace(std::move(key));
        it.first->second.push_back(std::move(value));
        return it.first->second.size();
    }
}
