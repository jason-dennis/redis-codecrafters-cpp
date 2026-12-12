//
// Created by dede on 12/12/26.
//
#include <iostream>
#include <redis/storage/list_store.h>

namespace redis::storage {
    std::size_t list_store::push(std::string key, std::string value) {
        auto it = list_map_.try_emplace(std::move(key));
        it.first->second.push_back(std::move(value));
        return it.first->second.size();
    }

    std::vector<std::string> list_store::get_range(std::string key, size_t start, size_t stop) {
        std::vector<std::string> ans;
        auto it = list_map_.find(std::move(key));

        if (it == list_map_.end() || start > stop || start >= it->second.size()) {
            return ans;
        }
        std::cerr<<start<<" "<<stop<<"\n";
        if (start < 0) {
            start = it->second.size() + start;
        }
        if (stop < 0) {
            stop = it->second.size() + stop - 1;
        }
        start = std::max(static_cast<size_t>(0), start);
        stop = std::max(static_cast<size_t>(0), stop);
        stop = std::min(stop, it->second.size()-1) + 1;
        ans = std::vector<std::string>(it->second.begin() + start, it->second.begin() + stop);
        return ans;
    }
}
