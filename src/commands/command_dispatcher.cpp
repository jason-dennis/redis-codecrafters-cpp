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
    }

    std::string command_dispatcher::handle_rpush(std::span<const std::string> args) {
        if (args.size() < 3) {
            return protocol::encode_error("ERR wrong number of arguments for 'rpush' command");
        }
        size_t sz{};
        //auto sz = list_store_.push(args[1], args[2]);
        for (size_t i{2}; i < args.size(); ++i) {
            sz = list_store_.push(args[1],args[i]);
        }
        return protocol::encode_integer(sz);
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

    std::optional<std::chrono::seconds> command_dispatcher::toSeconds(const std::string& s) {
        long long value{};
        auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);

        if (s.empty() || ec != std::errc{} || ptr != s.data() + s.size())
            return std::nullopt;

        return std::chrono::seconds{value};
    }
    std::optional<std::chrono::milliseconds> command_dispatcher::toMilliseconds(const std::string& s) {
        long long value{};
        auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);

        if (s.empty() || ec != std::errc{} || ptr != s.data() + s.size())
            return std::nullopt;

        return std::chrono::milliseconds{value};
    }

    std::optional<std::chrono::milliseconds> command_dispatcher::parse_expiry(const std::string& option, const std::string& value) {
        if (option == "EX") {
            auto secs = toSeconds(value);
            if (!secs || secs->count() <= 0
                || secs->count() > std::chrono::milliseconds::max().count() / 1000) {
                return std::nullopt;
                }
            return std::chrono::milliseconds(*secs);
        }

        // option == "PX"
        auto ms = toMilliseconds(value);
        if (!ms || ms->count() <= 0) {
            return std::nullopt;
        }
        return *ms;
    }
}
