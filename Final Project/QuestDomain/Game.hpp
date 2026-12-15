#pragma once

#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <cctype>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include <variant>

#include "GameScreen.hpp"

#include "InputHandler.hpp"
#include "VocabDictionary.hpp"

#include "Level.hpp"
#include "Oracle.hpp"
#include "Player.hpp"
#include "Container.hpp"

#include "LevelsLib.hpp"
#include "ScenesLib.hpp"

#include "StringTools.hpp"

class Game
{
public:
    Game() = default;

    /// <summary>
    /// Main game loop.
    /// </summary>
    void run();

private:

    /// <summary>
    /// Initial setup for level, player, and game.
    /// </summary>
    void initialize();

    /// <summary>
    /// Receives raw input string, parses input, and processes result.
    /// </summary>
    void processInput(const std::string& rawInput);

    /// <summary>
    /// Executes command.
    /// </summary>
    void executeCommand(const CommandInput& input);

    /// <summary>
    /// Executes command.
    /// </summary>
    void executeAction(const ActionInput& input);

    /// <summary>
    /// Clears the response buffer.
    /// </summary>
    void clearResponse();

    /// <summary>
    /// Record of current Enemy and previous Scene (for fleeing) during encounter.
    /// </summary>
    struct CombatEncounter
    {
        Scene* origin = nullptr;
        Enemy* opponent = nullptr;
    };

    /// <summary>
    /// Combat:
    /// Returns first instance of Enemy where Enemy->isAlive is true.
    /// </summary>
    static Enemy* firstLivingEnemy(const Scene& scene);

    /// <summary>
    /// Combat:
    /// Sets up combat encounter.
    /// </summary>
    void beginCombat(Scene* origin, Enemy* enemy);

    /// <summary>
    /// Combat:
    /// Executes enemy turn.
    /// </summary>
    void enemyTurn();

    /// <summary>
    /// Combat:
    /// Sets up new combat encounter if living enemy exists,
    /// otherwise resolves combat.
    /// </summary>
    void advanceCombat();

    /// <summary>
    /// Combat:
    /// Resets combat encounter.
    /// </summary>
    void resolveCombat();

    /// <summary>
    /// Oracle:
    /// Special input-handling for Oracle interaction.
    /// </summary>
    /// <param name="question"></param>
    void processOracleInput(const std::string& question);

    VocabDictionary vocabulary_;
    GameScreen screen_;

    std::unique_ptr<Level> level_;
    std::unique_ptr<Player> player_;
    std::unique_ptr<Oracle> oracle_;

    bool running_ = false;
    bool oracleMode_ = false;

    // Optional combat encounter record. Not in combat when empty.
    std::optional<CombatEncounter> combat_;

    // Buffer that holds string response from Game functions.
    // Passed to GameScreen for rendering.
    std::ostringstream response_;
};
