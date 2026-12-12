//
// Created by dede on 12/4/26.
//
#include <redis/commands/command_dispatcher.h>
#include "redis/resp/resp_protocol.h"
#include <algorithm>
#include <cctype>
#include <optional>
#include <limits.h>

namespace redis::commands {
    using protocol = resp::resp_protocol;
    command_dispatcher::command_dispatcher(storage::kv_store& store,storage::list_store& lstore)
    :kv_store_(store), list_store_(lstore) {
        handlers_["PING"] = [this](std::span<const std::string> args) { return handle_ping(args); };
        handlers_["ECHO"] = [this](std::span<const std::string> args) { return handle_echo(args); };
        handlers_["GET"]  = [this](std::span<const std::string> args) { return handle_get(args); };
        handlers_["SET"]  = [this](std::span<const std::string> args) { return handle_set(args); };
        handlers_["RPUSH"] = [this](std::span<const std::string> args){return handle_rpush(args); };
        handlers_["LPUSH"] = [this](std::span<const std::string> args){return handle_lpush(args); };
        handlers_["LRANGE"] = [this](std::span<const std::string> args){return handle_lrange(args); };
        handlers_["LLEN"] = [this](std::span<const std::string> args){return handle_llen(args); };
        handlers_["LPOP"] = [this](std::span<const std::string> args){return handle_lpop(args); };
    }

    std::string command_dispatcher::handle_lpop(std::span<const std::string> args) {
        if (args.size() < 2) {
            return protocol::encode_error("ERR wrong number of arguments for 'lpop' command");
        }

        if (args.size() == 2) {
            auto pop = list_store_.pop_front(args[1]);
            if (!pop.has_value()) {
                return protocol::encode_null();
            }
            return protocol::encode_bulk_string(pop.value());
        }
        auto pop = list_store_.pop_front(args[1], to_value(args[2]).value());
        if (!pop.has_value()) {
            return protocol::encode_null();
        }
        return protocol::encode_array(pop.value());
    }

    std::string command_dispatcher::handle_llen(std::span<const std::string> args) {
        if (args.size() != 2) {
            return protocol::encode_error("ERR wrong number of arguments for 'llen' command");
        }
        auto sz = list_store_.get_len(args[1]);
        return protocol::encode_integer(static_cast<int>(sz));
    }

    std::string command_dispatcher::handle_lrange(std::span<const std::string> args) {
        if (args.size() < 4) {
            return protocol::encode_error("ERR wrong number of arguments for 'lrange' command");
        }
        auto start = to_value(args[2]);
        if (!start.has_value()) {
            return protocol::encode_error("ERR invalid 'start' value");
        }
        auto stop = to_value(args[3]);
        if (!stop.has_value()) {
            return protocol::encode_error("ERR invalid 'stop' value");
        }

        auto response = list_store_.get_range(args[1], start.value(), stop.value());
        return protocol::encode_array(response);
    }

    std::string command_dispatcher::handle_rpush(std::span<const std::string> args) {
        if (args.size() < 3) {
            return protocol::encode_error("ERR wrong number of arguments for 'rpush' command");
        }
        size_t sz{};
        //auto sz = list_store_.push(args[1], args[2]);
        for (size_t i{2}; i < args.size(); ++i) {
            sz = list_store_.push_back(args[1],args[i]);
        }
        return protocol::encode_integer(static_cast<int>(sz));
    }

    std::string command_dispatcher::handle_lpush(std::span<const std::string> args) {
        if (args.size() < 3) {
            return protocol::encode_error("ERR wrong number of arguments for 'lpush' command");
        }
        size_t sz{};
        //auto sz = list_store_.push(args[1], args[2]);
        for (size_t i{2}; i < args.size(); ++i) {
            sz = list_store_.push_front(args[1],args[i]);
        }
        return protocol::encode_integer(static_cast<int>(sz));
    }

    std::string command_dispatcher::handle_ping(std::span<const std::string>) {
        return protocol::encode_simple_string("PONG");
    }

    std::string command_dispatcher::handle_echo(std::span<const std::string> args) {
        if (args.size() != 2) {
            return protocol::encode_error("ERR wrong number of arguments for 'echo' command");
        }
        return protocol::encode_bulk_string(args[1]);
    }

    std::string command_dispatcher::handle_get(std::span<const std::string> args) {
        if (args.size() != 2) {
            return protocol::encode_error("ERR wrong number of arguments for 'get' command");
        }
        auto value = kv_store_.get(args[1]);
        if (!value) {
            return protocol::encode_null();
        }
        return protocol::encode_bulk_string(*value);
    }

    std::string command_dispatcher::handle_set(std::span<const std::string> args) {
        if (args.size() < 3) {
            return protocol::encode_error("ERR wrong number of arguments for 'set' command");
        }
        if (args.size() == 3) {
            kv_store_.set(args[1], args[2]);
            return protocol::encode_simple_string("OK");
        }
        if (args.size() != 5) {
            return protocol::encode_error("ERR syntax error");
        }

        auto option = args[3];
        transform_arg(option);
        if (option != "EX" && option != "PX") {
            return protocol::encode_error("ERR syntax error");
        }

        auto ttl = parse_expiry(option, args[4]);
        if (!ttl) {
            return protocol::encode_error("ERR invalid expire time");
        }

        kv_store_.set(args[1], args[2], *ttl);
        return protocol::encode_simple_string("OK");
    }

    std::string command_dispatcher::handle_command(std::span<const std::string> args) {
        if (args.empty()) {
            return protocol::encode_error("ERR empty args");
        }
        auto command = args[0];
        transform_arg(command);
        auto it = handlers_.find(command);
        if (it == handlers_.end()) {
            return protocol::encode_error("ERR unknown command");
        }
        return it->second(args);
    }

    void command_dispatcher::transform_arg(std::string& arg) {
        std::ranges::transform(arg,arg.begin(),[](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });
    }

    std::optional<int> command_dispatcher::to_value(const std::string &s) {
        int value{};
        auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
        if (s.empty() || ec != std::errc{} || ptr != s.data() + s.size())
            return std::nullopt;
        return value;
    }

    std::optional<long long> command_dispatcher::to_value_ll(const std::string &s) {
        long long value{};
        auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
        if (s.empty() || ec != std::errc{} || ptr != s.data() + s.size())
            return std::nullopt;
        return value;
    }

    std::optional<std::chrono::seconds> command_dispatcher::to_seconds(const std::string& s) {
        auto value_response = to_value_ll(s);
        if (!value_response.has_value()) {
            return std::nullopt;
        }
        return std::chrono::seconds{value_response.value()};
    }
    std::optional<std::chrono::milliseconds> command_dispatcher::to_milliseconds(const std::string& s) {
        auto value_response = to_value_ll(s);
        if (!value_response.has_value()) {
            return std::nullopt;
        }
        return std::chrono::milliseconds{value_response.value()};
    }

    std::optional<std::chrono::milliseconds> command_dispatcher::parse_expiry(const std::string& option, const std::string& value) {
        if (option == "EX") {
            auto secs = to_seconds(value);
            if (!secs || secs->count() <= 0
                || secs->count() > std::chrono::milliseconds::max().count() / 1000) {
                return std::nullopt;
                }
            return std::chrono::milliseconds(*secs);
        }

        // option == "PX"
        auto ms = to_milliseconds(value);
        if (!ms || ms->count() <= 0) {
            return std::nullopt;
        }
        return *ms;
    }
}
