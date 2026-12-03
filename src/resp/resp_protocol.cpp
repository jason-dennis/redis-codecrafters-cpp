//
// Created by dede on 12/3/26.
//
#include <redis/resp/resp_protocol.h>
#include <charconv>

namespace redis::resp {
    parse_result resp_protocol::decode(std::string_view buf) {
        parse_result result;
        std::size_t pos{};
        std::string_view line;

        if (buf.empty()) {
            result.status = parse_status::incomplete;
            return result;
        }
        if (buf[0] != '*') {
            result.status = parse_status::error;
            return result;
        }

        // header: *<count>\r\n
        parse_status st = read_line(buf, pos, line);
        if (st != parse_status::ok) {
            result.status = st;
            return result;
        }

        std::int64_t count{};
        if (!parse_int(line.substr(1), count) || count <= 0) {
            result.status = parse_status::error;
            return result;
        }
        // Elements: $<len>\r\n<data>\r\n
        for (std::int64_t i{}; i < count; ++i) {
            if (pos >= buf.size()) {
                result.status = parse_status::incomplete;
                return result;
            }
            if (buf[pos] != '$') {
                result.status = parse_status::error;
                return result;
            }
            st = read_line(buf, pos, line);
            if (st != parse_status::ok) {
                result.status = st;
                return result;
            }

            std::int64_t len{};
            if (!parse_int(line.substr(1), len) || len < 0) {
                result.status = parse_status::error;
                return result;
            }
            std::size_t ulen = static_cast<std::size_t>(len);
            if (buf.size() - pos < ulen + 2) {
                result.status = parse_status::incomplete;
                return result;
            }
            if (buf[pos + ulen] != '\r' || buf[pos + ulen + 1] != '\n') {
                result.status = parse_status::error;
                return result;
            }
            result.args.emplace_back(buf.substr(pos,ulen));
            pos += ulen + 2;
        }
        result.status = parse_status::ok;
        result.consumed = pos;
        return result;
    }
    std::string resp_protocol::encode_simple_string(std::string_view s) {
        std::string out;
        out.reserve(s.size() + 3);
        out += '+';
        out += s;
        out += "\r\n";
        return out;
    }

    std::string resp_protocol::encode_error(std::string_view msg) {
        std::string out;
        out.reserve(msg.size() + 3);
        out += '-';
        out += msg;
        out += "\r\n";
        return out;
    }

    std::string resp_protocol::encode_integer(std::int64_t n) {
        return ":" + std::to_string(n) + "\r\n";
    }

    std::string resp_protocol::encode_bulk_string(std::string_view s) {
        std::string out = "$" + std::to_string(s.size()) + "\r\n";
        out += s;
        out += "\r\n";
        return out;
    }

    std::string resp_protocol::encode_null() {
        return "$-1\r\n";
    }

    std::string resp_protocol::encode_array(const std::vector<std::string>& items) {
        std::string out = "*" + std::to_string(items.size()) + "\r\n";
        for (const auto& item : items) {
            out += encode_bulk_string(item);
        }
        return out;
    }

    // Reads one line ending in \r\n starting at pos.
    // On ok: line = content without \r\n, pos moves past \r\n.
    parse_status resp_protocol::read_line(std::string_view buf, std::size_t& pos,
                                                         std::string_view& line) {
        std::size_t end = buf.find("\r\n", pos);
        if (end == std::string_view::npos) {
            return parse_status::incomplete;
        }
        line = buf.substr(pos, end - pos);
        pos = end + 2;
        return parse_status::ok;
    }

    bool resp_protocol::parse_int(std::string_view s, std::int64_t& out) {
        if (s.empty()) {
            return false;
        }
        const char* first = s.data();
        const char* last = s.data() + s.size();
        auto [ptr, ec] = std::from_chars(first, last, out);
        return ec == std::errc{} && ptr == last;
    }


}
