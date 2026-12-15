#include <gtest/gtest.h>
#include <cstdlib>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "Oracle.hpp"
#include "Level.hpp"
#include "Player.hpp"
#include "Scene.hpp"
#include "Note.hpp"
#include "Weapon.hpp"
#include "LightSource.hpp"
#include "Enemy.hpp"
#include "TownsFolk.hpp"

#pragma region Helpers
// Forces the scripted backend so the tests never touch the network or a model.
void setEnvironmentVariable(const char* name, const char* value)
{
#ifdef _WIN32
    _putenv_s(name, value ? value : "");
#else
    if (value) { setenv(name, value, 1); }
    else { unsetenv(name); }
#endif
}

std::string environmentVariable(const char* name)
{
    const char* value = std::getenv(name);
    return value ? value : "";
}

template <typename T = Player>
T makePlayer()
{
    if constexpr (std::is_constructible_v<T, std::string, std::string, std::string, int>)
    {
        return T(PLAYER_ID, "Player", "It's you!", PLAYER_MAXHEALTH);
    }
    else
    {
        return T(PLAYER_ID);
    }
}

template <typename T = Enemy>
std::unique_ptr<T> makeEnemy(const std::string& id, const std::string& name, const std::string& desc,
    int health, int damage)
{
    if constexpr (std::is_constructible_v<T, std::string, std::string, std::string, std::vector<std::string>, int, int>)
    {
        return std::make_unique<T>(id, name, desc, std::vector<std::string>{ "This is just a test." }, health, damage);
    }
    else
    {
        return std::make_unique<T>(id, name, desc, health, damage);
    }
}

template <typename T = Townsfolk>
std::unique_ptr<T> makeTownsfolk(const std::string& id, const std::string& name, const std::string& desc)
{
    if constexpr (std::is_constructible_v<T, std::string, std::string, std::string, std::vector<std::string>>)
    {
        return std::make_unique<T>(id, name, desc, std::vector<std::string>{ "This is just a test." });
    }
    else
    {
        return std::make_unique<T>(id, name, desc);
    }
}

// Answers are wrapped to the console width, so passages are compared on one line.
std::string flatten(const std::string& text)
{
    std::string out;
    bool lastSpace = true;

    for (char c : text)
    {
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r')
        {
            if (!lastSpace) { out += ' '; lastSpace = true; }
        }
        else
        {
            out += c;
            lastSpace = false;
        }
    }

    return out;
}

// Long answers are wrapped, so tests assert on the passage they care about.
void expectContains(const std::string& text, const std::string& passage)
{
    EXPECT_NE(std::string::npos, flatten(text).find(flatten(passage)))
        << "Expected to find: " << passage << "\nIn: " << text;
}
#pragma endregion

#pragma region Fixture
class OracleTest : public testing::Test
{
protected:
    Level level = {
        "level1",
        "level1",
        "This is a test level"
    };

    Player player = makePlayer();

    std::unique_ptr<Oracle> oracle;

    std::string previousBackend;

    void SetUp() override
    {
        previousBackend = environmentVariable("ORACLE_BACKEND");
        setEnvironmentVariable("ORACLE_BACKEND", "scripted");

        // Scenes
        level.addScene(
            std::make_unique<Scene>(
                "scene1",
                "Scene1",
                "This is a test scene."));

        level.addScene(
            std::make_unique<Scene>(
                "scene2",
                "Scene2",
                "This is another test scene."));

        level.connect(
            "scene1",
            Direction::North,
            "scene2"
        );

        // Dark scene (reachable from the starting scene)
        level.scene("scene2")->setDark(true);

        // Scene Items
        level.scene("scene1")->addItem(std::make_unique<Note>("note1", "Note1", "This is a test note."));
        level.scene("scene1")->addItem(std::make_unique<Weapon>("sword", "Sword", "Trusty sword.", 1, 5));
        level.scene("scene1")->addItem(std::make_unique<LightSource>("torch", "Torch", "Illuminates dark rooms."));

        // Scene Characters
        std::vector<std::string> enemy1_lines = { "This is just a test." };
        std::vector<std::string> enemy2_lines = { "This is just a test." };
        std::vector<std::string> townsfolk1_lines = { "This is just a test." };

        level.addCharacter(makeEnemy("enemy1", "Enemy1", "This is a test enemy.", 6, 3), "scene1");
        level.addCharacter(makeEnemy("enemy2", "Enemy2", "This is another test enemy.", 4, 2), "scene2");
        level.addCharacter(makeTownsfolk("townsfolk1", "Townsfolk1", "This is a test townsfolk."), "scene1");

        // Level Starting Scene
        level.setStart("scene1");

        // Player
        level.scene("scene1")->addCharacter(&player);
        player.setLocation(level.scene("scene1"));
        player.addItem(std::make_unique<Weapon>("dagger", "Dagger", "Small blade.", 1, 2));

        oracle = std::make_unique<Oracle>();
    }

    void TearDown() override
    {
        setEnvironmentVariable(
            "ORACLE_BACKEND",
            previousBackend.empty() ? nullptr : previousBackend.c_str());
    }
};
#pragma endregion

#pragma region GreetingTests
TEST_F(OracleTest, Greeting_NoModelCalls_MatchesExpectedString)
{
    EXPECT_EQ(
        "The air stills. A voice rises from the mist all around you, as if from every place at once.\n\n"
        "Oracle says: \"I am never far, traveler. Ask, and all that is known shall be yours.\"\n\n"
        "(Type your question. Say 'leave' to end the audience.)",
        oracle->greeting());
}
#pragma endregion

#pragma region FarewellTests
TEST_F(OracleTest, Farewell_MatchesExpectedString)
{
    EXPECT_EQ(
        "The voice fades into the mist. \"Go well, traveler. Call upon me whenever you have need.\"",
        oracle->farewell());
}
#pragma endregion

#pragma region ConsultTests
TEST_F(OracleTest, Consult_AnyAnswer_WrappedAsOracleSpeech)
{
    std::string answer = oracle->consult("where am i", level, player);

    ASSERT_GE(answer.size(), 2);

    EXPECT_EQ(0u, answer.rfind("Oracle says: \"", 0));
    EXPECT_EQ('"', answer.back());
}

TEST_F(OracleTest, Consult_WhoAreYou_MatchesExpectedString)
{
    expectContains(
        oracle->consult("who are you", level, player),
        "I am the Oracle, keeper of all that is known in this land.");
}

TEST_F(OracleTest, Consult_WhereAmI_DescribesCurrentScene)
{
    std::string answer = oracle->consult("where am i", level, player);

    expectContains(answer, "You stand in the Scene1. This is a test scene.");
    expectContains(answer, "Here lie: Note1, Sword and Torch.");
    expectContains(answer, "Here dwell: Enemy1 and Townsfolk1.");
    expectContains(answer, "You may go: North.");
}

TEST_F(OracleTest, Consult_InventoryEmpty_MatchesExpectedString)
{
    ASSERT_TRUE(player.removeItem("dagger"));
    ASSERT_TRUE(player.inventory().empty());

    EXPECT_EQ(
        "Oracle says: \"Your pack is empty, traveler.\"",
        oracle->consult("what do i have", level, player));
}

TEST_F(OracleTest, Consult_Inventory_MatchesExpectedString)
{
    ASSERT_TRUE(player.findItem("dagger"));

    EXPECT_EQ(
        "Oracle says: \"You carry: Dagger.\"",
        oracle->consult("inventory", level, player));
}

TEST_F(OracleTest, Consult_Health_MatchesExpectedString)
{
    player.takeDamage(20);
    ASSERT_EQ(player.maxHealth() - 20, player.health());

    EXPECT_EQ(
        "Oracle says: \"Your health is " + std::to_string(player.health()) +
            " of " + std::to_string(player.maxHealth()) + ".\"",
        oracle->consult("health", level, player));
}

TEST_F(OracleTest, Consult_WhereIsItem_MatchesExpectedString)
{
    ASSERT_TRUE(level.scene("scene1")->findItem("sword"));

    EXPECT_EQ(
        "Oracle says: \"The Sword lies in the Scene1. It is right here, within your reach.\"",
        oracle->consult("where is the sword", level, player));
}

TEST_F(OracleTest, Consult_WhatIsItem_DescribesItem)
{
    expectContains(
        oracle->consult("what is the sword", level, player),
        "Of the Sword, I know this: Trusty sword. It is a weapon, dealing 5 damage.");
}

TEST_F(OracleTest, Consult_WhereIsScene_ReturnsRoute)
{
    std::string answer = oracle->consult("how do i get to scene2", level, player);

    expectContains(answer, "The Scene2.");
    expectContains(answer, "From here, go North.");
}

TEST_F(OracleTest, Consult_WhereIsEnemy_DescribesEnemy)
{
    std::string answer = oracle->consult("where is enemy2", level, player);

    expectContains(answer, "The Enemy2 dwells in the Scene2.");
    expectContains(answer, "From here, go North.");
}

TEST_F(OracleTest, Consult_HowToDefeatEnemy_DescribesFoe)
{
    std::string answer = oracle->consult("how do i kill the enemy1", level, player);

    expectContains(answer, "The Enemy1 has 6 health and strikes for 3 damage.");
    expectContains(answer, "It dwells in the Scene1. It is right here, within your reach.");
    expectContains(answer, "You carry the Dagger (damage 2); keep it with you when you strike.");
}

TEST_F(OracleTest, Consult_HowToDefeatEnemyInDarkScene_WarnsAboutDarkness)
{
    std::string answer = oracle->consult("how do i defeat enemy2", level, player);

    expectContains(answer, "The Enemy2 has 4 health and strikes for 2 damage.");
    expectContains(answer, "That place is pitch dark, so bring a lit light.");
    expectContains(answer, "The Torch lies in the Scene1.");
}

TEST_F(OracleTest, Consult_Hint_RecommendsLightSource)
{
    ASSERT_TRUE(player.findItem("dagger"));
    ASSERT_FALSE(player.findItem("torch"));

    std::string answer = oracle->consult("hint", level, player);

    expectContains(answer, "Dark places lie ahead.");
    expectContains(answer, "The Torch lies in the Scene1.");
    expectContains(answer, "(take torch)");
}

TEST_F(OracleTest, Consult_UnknownQuestion_ReturnsFallback)
{
    expectContains(
        oracle->consult("what is the meaning of life", level, player),
        "Your question clouds the mist.");
}

TEST_F(OracleTest, Consult_EmptyQuestion_ReturnsFallback)
{
    expectContains(
        oracle->consult("", level, player),
        "Your question clouds the mist.");
}
#pragma endregion

#pragma region ForgetTests
TEST_F(OracleTest, Forget_StillAnswers_MatchesExpectedString)
{
    std::string expected = "Oracle says: \"Your health is " + std::to_string(player.health()) +
        " of " + std::to_string(player.maxHealth()) + ".\"";

    std::string first = oracle->consult("health", level, player);
    ASSERT_EQ(expected, first);

    oracle->forget();

    EXPECT_EQ(expected, oracle->consult("health", level, player));
}
#pragma endregion
