#pragma once

#include <string>
#include <vector>

/// <summary>
/// Connection settings for a local Ollama server.
/// Environment overrides: OLLAMA_HOST (e.g. "127.0.0.1:11434") and ORACLE_MODEL (e.g. "llama3.2").
/// </summary>
struct OllamaConfig
{
    std::string    host = "127.0.0.1";
    unsigned short port = 11434;
    std::string    model = "llama3.2";
    int            timeoutSeconds = 180;   // first request may include model load time
    double         temperature = 0.7;

    static OllamaConfig fromEnvironment();
};

struct ChatMessage
{
    std::string role;      // "system", "user" or "assistant"
    std::string content;
};

struct ChatResult
{
    bool        ok = false;
    std::string content;   // assistant reply when ok
    std::string error;     // human-readable reason when !ok
};

/// <summary>
/// Minimal dependency-free Ollama client (plain HTTP over sockets, POST /api/chat, non-streaming).
/// Works with Winsock on Windows and POSIX sockets elsewhere.
/// </summary>
class OllamaClient
{
public:
    explicit OllamaClient(OllamaConfig config = OllamaConfig::fromEnvironment())
        : config_(std::move(config)) {}

    [[nodiscard]] ChatResult chat(const std::vector<ChatMessage>& messages) const;

    [[nodiscard]] const OllamaConfig& config() const { return config_; }

private:
    OllamaConfig config_;
};
