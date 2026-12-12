//
// Created by dede on 12/12/26.
//

#ifndef REDIS_STARTER_CPP_STRING_HASH_H
#define REDIS_STARTER_CPP_STRING_HASH_H
namespace redis::storage {
    struct string_hash {
        using is_transparent = void;
        std::size_t operator()(std::string_view s) const noexcept {
            return std::hash<std::string_view>{}(s);
        }
    };
}
#endif //REDIS_STARTER_CPP_STRING_HASH_H
