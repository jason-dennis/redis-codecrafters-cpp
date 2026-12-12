//
// Created by dede on 12/12/26.
//

#ifndef REDIS_STARTER_CPP_LIST_STORE_H
#define REDIS_STARTER_CPP_LIST_STORE_H
#include <deque>
#include <unordered_map>
#include <vector>
#include <string>
#include <string_view>
#include <redis/storage/string_hash.h>
namespace redis::storage {
    class list_store {
    private:
        std::unordered_map<std::string, std::deque<std::string>,string_hash,std::equal_to<>>list_map_;
    public:
        std::size_t push_back(std::string key, std::string value);
        std::size_t push_front(std::string key, std::string value);
        std::vector<std::string> get_range(std::string key, int start, int stop);
        std::size_t get_len(std::string key);
        std::optional<std::string> pop_front(std::string key);
        std::optional<std::vector<std::string>> pop_front(std::string key, int count);
    };

}
#endif //REDIS_STARTER_CPP_LIST_STORE_H
