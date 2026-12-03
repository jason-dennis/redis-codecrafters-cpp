//
// Created by dede on 12/3/26.
//

#ifndef REDIS_STARTER_CPP_RESP_PROTOCOL_H
#define REDIS_STARTER_CPP_RESP_PROTOCOL_H
#include <vector>
#include <string>
#include <string_view>
#include <cstdint>
#include <cstddef>
namespace redis::resp {
    enum class parse_status {
        ok,
        incomplete,
        error
    };

    struct parse_result {
        parse_status status = parse_status::incomplete;
        std::vector<std::string> args;
        std::size_t consumed{};
    };
    class resp_protocol {
    private:
        static parse_status read_line(std::string_view buf, std::size_t& pos, std::string_view& line);
        static bool parse_int(std::string_view s, std::int64_t& out);
    public:

        static parse_result decode(std::string_view buf);

        static std::string encode_simple_string(std::string_view s);
        static std::string encode_error(std::string_view msg);
        static std::string encode_integer(std::int64_t n);

        static std::string encode_bulk_string(std::string_view s);
        static std::string encode_null();
        static std::string encode_array(const std::vector<std::string>& items);
    };
} // namespace
#endif //REDIS_STARTER_CPP_RESP_PROTOCOL_H