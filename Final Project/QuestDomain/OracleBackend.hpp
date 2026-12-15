#pragma once

#include <chrono>
#include <memory>
#include <string>
#include <vector>

#include "OllamaClient.hpp"   // ChatMessage, ChatResult

class Level;
class Character;

/// <summary>
/// Everything a backend may need to answer one question.
/// Language-model backends use 'messages'; the scripted backend reads the world directly.
/// </summary>
struct OracleRequest
{
    std::vector<ChatMessage> messages;   // system prompt + history + the question
    std::string              question;   // the player's latest question, verbatim
    const Level*             level = nullptr;
    const Character*         asker = nullptr;
};

/// <summary>
/// A way of producing the Oracle's answers. The Oracle tries its backends in order
/// and uses the first one that succeeds.
/// </summary>
class OracleBackend
{
public:
    virtual ~OracleBackend() = default;

    virtual const char* name() const = 0;
    virtual ChatResult respond(const OracleRequest& request) = 0;
};

/// <summary>
/// Backend 1: a running Ollama server.
/// </summary>
class OllamaBackend : public OracleBackend
{
public:
    explicit OllamaBackend(OllamaClient client) : client_(std::move(client)) {}

    const char* name() const override { return "ollama"; }
    ChatResult respond(const OracleRequest& request) override;

private:
    OllamaClient client_;
    std::chrono::steady_clock::time_point retryAt_{};   // avoid hammering a server that is not there
};

/// <summary>
/// Last resort: answers from the world data itself with no language model and no network.
/// Handles where/how-to-reach/what-is/how-to-defeat/hint style questions exactly.
/// </summary>
class ScriptedBackend : public OracleBackend
{
public:
    const char* name() const override { return "scripted"; }
    ChatResult respond(const OracleRequest& request) override;
};

/// <summary>
/// Builds the backends in priority order: Ollama, embedded llama.cpp (when compiled in and the
/// model file exists), then the scripted Oracle, which always works.
/// Environment: ORACLE_BACKEND = auto (default) | ollama | embedded | scripted.
/// </summary>
std::vector<std::unique_ptr<OracleBackend>> createOracleBackends(const OllamaClient& ollama);
