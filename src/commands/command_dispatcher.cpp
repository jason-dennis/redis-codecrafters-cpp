//
// Created by dede on 12/4/26.
//
#include <redis/commands/command_dispatcher.h>
#include "redis/resp/resp_protocol.h"
#include <algorithm>
#include <cctype>
#include <limits.h>

namespace redis::commands {
    using protocol = resp::resp_protocol;
    command_dispatcher::command_dispatcher(storage::kv_store& store):store_(store) {
        handlers_["PING"] = [this](std::span<const std::string> args) { return handle_ping(args); };
        handlers_["ECHO"] = [this](std::span<const std::string> args) { return handle_echo(args); };
        handlers_["GET"]  = [this](std::span<const std::string> args) { return handle_get(args); };
        handlers_["SET"]  = [this](std::span<const std::string> args) { return handle_set(args); };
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
        auto value = store_.get(args[1]);
        if (!value) {
            return protocol::encode_null();
        }
        return protocol::encode_bulk_string(*value);
    }

    std::string command_dispatcher::handle_set(std::span<const std::string> args) {
        if (args.size() < 3) {
            return protocol::encode_error("ERR wrong number of arguments for 'set' command");
        }
        if (args.size() == 5) {
            auto command = args[3];
            transform_arg(command);
            if (command == "EX") {
                auto duration = toSeconds(args[4]);
                if (!duration.has_value() || duration.value().count() <= 0
                    || duration.value().count() > std::chrono::milliseconds::max().count() / 1000) {
                    return protocol::encode_error("ERR invalid expire time");
                }
                std::chrono::milliseconds ms = duration.value();
                store_.set(args[1], args[2], ms);
            }
            else if (command == "PX") {
                auto duration = toMilliseconds(args[4]);
                if (!duration.has_value() || duration.value().count() <= 0) {
                    return protocol::encode_error("ERR invalid expire time");
                    }
                store_.set(args[1], args[2], duration.value());
            }
        }
        else {
            store_.set(args[1], args[2]);
        }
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
}
