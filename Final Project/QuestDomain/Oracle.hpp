#pragma once

#include <memory>
#include <string>
#include <vector>

#include "OracleBackend.hpp"

class Character;
class Level;

/// <summary>
/// The all-knowing Oracle. It is not a character standing in a scene: it belongs to the Game,
/// so the player can consult it from any scene of any level.
///
/// Answers come from the first working backend: Ollama, an embedded llama.cpp model, or the
/// scripted fallback (see OracleBackend.hpp). Before every answer the Oracle is given a fresh
/// snapshot of the level it is asked about (every scene, exit, item and creature) and the
/// asker's current state, so it always knows everything that is true right now.
/// </summary>
class Oracle
{
public:
    explicit Oracle(OllamaClient client = OllamaClient());

    /// <summary>
    /// Opening words of an audience. Does not call any model.
    /// </summary>
    std::string greeting() const;

    std::string farewell() const;

    /// <summary>
    /// Answers a question about 'level' as seen by 'asker'.
    /// Always returns printable text, even when every language model is unavailable.
    /// </summary>
    std::string consult(const std::string& question, const Level& level, const Character& asker);

    /// <summary>
    /// Clears the remembered conversation (used when a new game starts).
    /// </summary>
    void forget() { history_.clear(); }

private:
    std::string buildSystemPrompt(const Level& level, const Character& asker) const;
    std::string describeWorld(const Level& level) const;
    std::string describeTraveler(const Character& asker) const;

    std::vector<std::unique_ptr<OracleBackend>> backends_;
    std::vector<ChatMessage> history_;
    bool notified_ = false;   // the "no language model" notice is shown once
};
