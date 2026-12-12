//
// Created by dede on 12/12/26.
//
#include <iostream>
#include <redis/storage/list_store.h>

namespace redis::storage {
    std::size_t list_store::push_back(std::string key, std::string value) {
        auto it = list_map_.try_emplace(std::move(key));
        it.first->second.push_back(std::move(value));
        return it.first->second.size();
    }

    std::size_t list_store::push_front(std::string key, std::string value) {
        auto it = list_map_.try_emplace(std::move(key));
        it.first->second.push_front(std::move(value));
        return it.first->second.size();
    }
    std::vector<std::string> list_store::get_range(std::string key, int start, int stop) {
        std::vector<std::string> ans;
        auto it = list_map_.find(std::move(key));
        if (start < 0) {
            start = it->second.size() + start;
        }
        if (stop < 0) {
            stop = it->second.size() + stop;
        }
        start = std::max(0,start);
        stop = std::max(0, stop);
        if (it == list_map_.end() || start > stop || start >= it->second.size()) {
            return ans;
        }
        stop = std::min(stop, static_cast<int>(it->second.size())-1) + 1;
        ans = std::vector<std::string>(it->second.begin() + start, it->second.begin() + stop);
        return ans;
    }

    std::size_t list_store::get_len(std::string key) {
        auto it = list_map_.find(std::move(key));
        if (it == list_map_.end()) {
            return static_cast<size_t>(0);
        }
        return it->second.size();
    }

    std::optional<std::vector<std::string>> list_store::pop_front(std::string key, int count) {
        auto it = list_map_.find(std::move(key));
        if (it == list_map_.end() || it->second.empty()) {
            return std::nullopt;
        }
        std::vector<std::string>response;
        while (count && !it->second.empty()) {
            auto first = it->second.front();
            it->second.pop_front();
            response.push_back(first);
            count --;
        }
        return response;
    }

    std::optional<std::string> list_store::pop_front(std::string key) {
        auto it = list_map_.find(std::move(key));
        if (it == list_map_.end() || it->second.empty()) {
            return std::nullopt;
        }
        auto first = it->second.front();
        it->second.pop_front();
        return first;
    }
}
