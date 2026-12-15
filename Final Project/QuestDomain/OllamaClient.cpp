#define _CRT_SECURE_NO_WARNINGS
#include "OllamaClient.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
    #define NOMINMAX
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    using socket_t = SOCKET;
    static const socket_t kBadSocket = INVALID_SOCKET;
#else
    #include <netdb.h>
    #include <sys/socket.h>
    #include <sys/time.h>
    #include <sys/types.h>
    #include <unistd.h>
    using socket_t = int;
    static const socket_t kBadSocket = -1;
#endif

#ifdef MSG_NOSIGNAL
static const int kSendFlags = MSG_NOSIGNAL;
#else
static const int kSendFlags = 0;
#endif

namespace
{
    // ---------------------------------------------------------------- sockets
    struct SocketRuntime
    {
        SocketRuntime()
        {
#ifdef _WIN32
            WSADATA data;
            ok = (WSAStartup(MAKEWORD(2, 2), &data) == 0);
#endif
        }
        ~SocketRuntime()
        {
#ifdef _WIN32
            if (ok) { WSACleanup(); }
#endif
        }
        bool ok = true;
    };

    SocketRuntime& socketRuntime()
    {
        static SocketRuntime runtime;
        return runtime;
    }

    void closeSocket(socket_t s)
    {
#ifdef _WIN32
        closesocket(s);
#else
        close(s);
#endif
    }

    void setTimeouts(socket_t s, int seconds)
    {
#ifdef _WIN32
        DWORD ms = static_cast<DWORD>(seconds) * 1000;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&ms), sizeof(ms));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&ms), sizeof(ms));
#else
        timeval tv{};
        tv.tv_sec = seconds;
        tv.tv_usec = 0;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
#endif
    }

    socket_t connectTo(const std::string& host, unsigned short port, int timeoutSeconds)
    {
        if (!socketRuntime().ok) { return kBadSocket; }

        addrinfo hints{};
        hints.ai_family = AF_UNSPEC;       // "localhost" may resolve to ::1 first; we try every address
        hints.ai_socktype = SOCK_STREAM;

        addrinfo* results = nullptr;
        if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &results) != 0)
        {
            return kBadSocket;
        }

        socket_t sock = kBadSocket;
        for (addrinfo* p = results; p != nullptr; p = p->ai_next)
        {
            sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
            if (sock == kBadSocket) { continue; }

            setTimeouts(sock, timeoutSeconds);

            if (connect(sock, p->ai_addr, static_cast<int>(p->ai_addrlen)) == 0) { break; }

            closeSocket(sock);
            sock = kBadSocket;
        }

        freeaddrinfo(results);
        return sock;
    }

    bool sendAll(socket_t s, const std::string& data)
    {
        std::size_t sent = 0;
        while (sent < data.size())
        {
            int n = static_cast<int>(send(s, data.data() + sent,
                static_cast<int>(data.size() - sent), kSendFlags));
            if (n <= 0) { return false; }
            sent += static_cast<std::size_t>(n);
        }
        return true;
    }

    // ------------------------------------------------------------------- HTTP
    std::string lower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    std::string decodeChunked(const std::string& raw)
    {
        std::string out;
        std::size_t pos = 0;

        while (pos < raw.size())
        {
            std::size_t eol = raw.find("\r\n", pos);
            if (eol == std::string::npos) { break; }

            unsigned long size = std::strtoul(raw.substr(pos, eol - pos).c_str(), nullptr, 16);
            pos = eol + 2;

            if (size == 0 || pos + size > raw.size())
            {
                if (size != 0) { out.append(raw, pos, std::string::npos); }   // truncated; keep what we have
                break;
            }

            out.append(raw, pos, size);
            pos += size + 2;   // skip chunk data + trailing CRLF
        }

        return out;
    }

    struct HttpResponse
    {
        int         status = 0;
        std::string body;
    };

    bool httpPost(const OllamaConfig& cfg, const std::string& path, const std::string& body,
        HttpResponse& response, std::string& error)
    {
        socket_t sock = connectTo(cfg.host, cfg.port, cfg.timeoutSeconds);
        if (sock == kBadSocket)
        {
            error = "could not connect to Ollama at " + cfg.host + ":" + std::to_string(cfg.port);
            return false;
        }

        std::ostringstream req;
        req << "POST " << path << " HTTP/1.1\r\n"
            << "Host: " << cfg.host << ":" << cfg.port << "\r\n"
            << "Content-Type: application/json\r\n"
            << "Accept: application/json\r\n"
            << "Content-Length: " << body.size() << "\r\n"
            << "Connection: close\r\n\r\n"
            << body;

        if (!sendAll(sock, req.str()))
        {
            closeSocket(sock);
            error = "failed to send request to Ollama";
            return false;
        }

        std::string raw;
        char buffer[4096];
        for (;;)
        {
            int n = static_cast<int>(recv(sock, buffer, sizeof(buffer), 0));
            if (n > 0) { raw.append(buffer, static_cast<std::size_t>(n)); continue; }
            if (n == 0) { break; }

            closeSocket(sock);
            error = "timed out waiting for Ollama's reply";
            return false;
        }
        closeSocket(sock);

        std::size_t headerEnd = raw.find("\r\n\r\n");
        if (headerEnd == std::string::npos || raw.compare(0, 5, "HTTP/") != 0)
        {
            error = "Ollama sent a malformed HTTP response";
            return false;
        }

        std::size_t space = raw.find(' ');
        response.status = (space == std::string::npos) ? 0 : std::atoi(raw.c_str() + space + 1);

        std::string headers = lower(raw.substr(0, headerEnd));
        std::string payload = raw.substr(headerEnd + 4);

        response.body = (headers.find("transfer-encoding: chunked") != std::string::npos)
            ? decodeChunked(payload)
            : payload;

        return true;
    }

    // ------------------------------------------------------------------- JSON
    std::string jsonEscape(const std::string& s)
    {
        std::string out;
        out.reserve(s.size() + 8);

        for (unsigned char c : s)
        {
            switch (c)
            {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c < 0x20)
                {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                }
                else
                {
                    out += static_cast<char>(c);   // UTF-8 bytes pass through unchanged
                }
            }
        }

        return out;
    }

    void appendUtf8(std::string& out, unsigned cp)
    {
        if (cp < 0x80)
        {
            out += static_cast<char>(cp);
        }
        else if (cp < 0x800)
        {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
        else if (cp < 0x10000)
        {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
        else
        {
            out += static_cast<char>(0xF0 | (cp >> 18));
            out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    bool readHex4(const std::string& s, std::size_t pos, unsigned& value)
    {
        if (pos + 4 > s.size()) { return false; }
        value = 0;
        for (std::size_t i = pos; i < pos + 4; ++i)
        {
            unsigned char c = static_cast<unsigned char>(s[i]);
            value <<= 4;
            if (c >= '0' && c <= '9')      { value |= (c - '0'); }
            else if (c >= 'a' && c <= 'f') { value |= (c - 'a' + 10); }
            else if (c >= 'A' && c <= 'F') { value |= (c - 'A' + 10); }
            else { return false; }
        }
        return true;
    }

    // pos must point at the opening quote of a JSON string.
    bool readJsonString(const std::string& j, std::size_t pos, std::string& out)
    {
        if (pos >= j.size() || j[pos] != '"') { return false; }

        out.clear();
        for (std::size_t i = pos + 1; i < j.size(); ++i)
        {
            char c = j[i];
            if (c == '"') { return true; }
            if (c != '\\') { out += c; continue; }

            if (++i >= j.size()) { return false; }
            switch (j[i])
            {
            case '"':  out += '"';  break;
            case '\\': out += '\\'; break;
            case '/':  out += '/';  break;
            case 'b':  out += '\b'; break;
            case 'f':  out += '\f'; break;
            case 'n':  out += '\n'; break;
            case 'r':  out += '\r'; break;
            case 't':  out += '\t'; break;
            case 'u':
            {
                unsigned cp = 0;
                if (!readHex4(j, i + 1, cp)) { return false; }
                i += 4;

                // Surrogate pair -> single code point
                if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 < j.size() && j[i + 1] == '\\' && j[i + 2] == 'u')
                {
                    unsigned lo = 0;
                    if (readHex4(j, i + 3, lo) && lo >= 0xDC00 && lo <= 0xDFFF)
                    {
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                        i += 6;
                    }
                }

                appendUtf8(out, cp);
                break;
            }
            default: return false;
            }
        }
        return false;   // unterminated
    }

    // Finds  "key" : "string value"  at or after 'from'.
    bool findStringValue(const std::string& j, const std::string& key, std::size_t from, std::string& out)
    {
        const std::string needle = "\"" + key + "\"";

        for (std::size_t p = from; (p = j.find(needle, p)) != std::string::npos; p += needle.size())
        {
            std::size_t q = p + needle.size();
            while (q < j.size() && std::isspace(static_cast<unsigned char>(j[q]))) { ++q; }
            if (q >= j.size() || j[q] != ':') { continue; }

            ++q;
            while (q < j.size() && std::isspace(static_cast<unsigned char>(j[q]))) { ++q; }

            if (readJsonString(j, q, out)) { return true; }
        }
        return false;
    }

    void parseHost(std::string h, OllamaConfig& cfg)
    {
        for (const char* scheme : { "http://", "https://" })
        {
            if (h.rfind(scheme, 0) == 0) { h.erase(0, std::string(scheme).size()); }
        }

        if (std::size_t slash = h.find('/'); slash != std::string::npos) { h.erase(slash); }

        if (std::size_t colon = h.rfind(':'); colon != std::string::npos)
        {
            int port = std::atoi(h.c_str() + colon + 1);
            if (port > 0 && port <= 65535) { cfg.port = static_cast<unsigned short>(port); }
            h.erase(colon);
        }

        if (h.empty() || h == "0.0.0.0") { h = "127.0.0.1"; }
        cfg.host = h;
    }
}

OllamaConfig OllamaConfig::fromEnvironment()
{
    OllamaConfig cfg;

    if (const char* model = std::getenv("ORACLE_MODEL"); model && *model)
    {
        cfg.model = model;
    }

    if (const char* host = std::getenv("OLLAMA_HOST"); host && *host)
    {
        parseHost(host, cfg);
    }

    return cfg;
}

ChatResult OllamaClient::chat(const std::vector<ChatMessage>& messages) const
{
    ChatResult result;

    std::ostringstream body;
    body << "{\"model\":\"" << jsonEscape(config_.model) << "\","
         << "\"stream\":false,"
         << "\"messages\":[";

    for (std::size_t i = 0; i < messages.size(); ++i)
    {
        if (i > 0) { body << ","; }
        body << "{\"role\":\"" << jsonEscape(messages[i].role) << "\","
             << "\"content\":\"" << jsonEscape(messages[i].content) << "\"}";
    }

    body << "],\"options\":{\"temperature\":" << config_.temperature << "}}";

    HttpResponse http;
    if (!httpPost(config_, "/api/chat", body.str(), http, result.error))
    {
        return result;
    }

    if (http.status != 200)
    {
        std::string detail;
        if (!findStringValue(http.body, "error", 0, detail))
        {
            detail = "HTTP " + std::to_string(http.status);
        }
        result.error = detail + " (HTTP " + std::to_string(http.status) + ")";
        return result;
    }

    // Reply shape: {"model":...,"message":{"role":"assistant","content":"..."},"done":true,...}
    std::size_t from = http.body.find("\"message\"");
    if (from == std::string::npos) { from = 0; }

    if (!findStringValue(http.body, "content", from, result.content))
    {
        result.error = "Ollama's reply did not contain a message";
        return result;
    }

    result.ok = true;
    return result;
}
