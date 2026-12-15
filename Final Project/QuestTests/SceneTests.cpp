#include <gtest/gtest.h>
#include <type_traits>
#include <vector>
#include "Scene.hpp"
#include "Note.hpp"
#include "Container.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "TownsFolk.hpp"
#include "LightSource.hpp"

#pragma region Helpers
// Enemy and Townsfolk take an optional dialogue-lines argument and Player may or may
// not take its name and description, so build them through whichever signature the
// domain currently provides.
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
T makeEnemy(const std::string& id, const std::string& name, const std::string& desc, int health, int damage)
{
    if constexpr (std::is_constructible_v<T, std::string, std::string, std::string, std::vector<std::string>, int, int>)
    {
        return T(id, name, desc, std::vector<std::string>{ "This is just a test." }, health, damage);
    }
    else
    {
        return T(id, name, desc, health, damage);
    }
}

template <typename T = Townsfolk>
T makeTownsfolk(const std::string& id, const std::string& name, const std::string& desc)
{
    if constexpr (std::is_constructible_v<T, std::string, std::string, std::string, std::vector<std::string>>)
    {
        return T(id, name, desc, std::vector<std::string>{ "This is just a test." });
    }
    else
    {
        return T(id, name, desc);
    }
}
#pragma endregion

#pragma region Fixture
class SceneTest : public testing::Test
{
protected:
    Scene scene = {
        "scene1",
        "Scene1",
        "This is a test scene."
    };

    Scene other = {
        "scene2",
        "Scene2",
        "This is another test scene."
    };

    Scene third = {
        "scene3",
        "Scene3",
        "This is a third test scene."
    };

    Player player = makePlayer();

    Enemy enemy = makeEnemy("enemy1", "Enemy1", "This is a test enemy.", 6, 3);

    Townsfolk townsfolk = makeTownsfolk("townsfolk1", "Townsfolk1", "This is a test townsfolk.");
};
#pragma endregion

#pragma region DescribeTests
TEST_F(SceneTest, Describe_Empty_MatchesExpectedString)
{
    EXPECT_FALSE(scene.isDark());

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene.",
        scene.describe());
}

TEST_F(SceneTest, Describe_Dark_MatchesExpectedString)
{
    scene.setDark(true);
    ASSERT_TRUE(scene.isDark());

    EXPECT_EQ(
        "\n\nIt is pitch black. You are likely to be eaten by a grue.",
        scene.describe());
}

TEST_F(SceneTest, Describe_Items_MatchesExpectedString)
{
    scene.addItem(std::make_unique<Note>("note1", "Note1", "This is a test note."));
    scene.addItem(std::make_unique<Container>("container1", "Container1", "This is a test container."));

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene."
        "\n\nYou see:"
        "\n   -Note1"
        "\n   -Container1 (Empty)",
        scene.describe());
}

TEST_F(SceneTest, Describe_AliveTownsfolk_MatchesExpectedString)
{
    scene.addCharacter(&townsfolk);
    ASSERT_TRUE(townsfolk.isAlive());

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene."
        "\n\nTownsfolk:"
        "\n   -Townsfolk1",
        scene.describe());
}

TEST_F(SceneTest, Describe_DeadTownsfolk_MatchesExpectedString)
{
    scene.addCharacter(&townsfolk);

    townsfolk.takeDamage(townsfolk.maxHealth());
    ASSERT_FALSE(townsfolk.isAlive());

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene."
        "\n\nTownsfolk:"
        "\n   -Townsfolk1 (Dead)",
        scene.describe());
}

TEST_F(SceneTest, Describe_AliveEnemy_MatchesExpectedString)
{
    scene.addCharacter(&enemy);
    ASSERT_TRUE(enemy.isAlive());

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene."
        "\n\nEnemies:"
        "\n   -Enemy1",
        scene.describe());
}

TEST_F(SceneTest, Describe_DeadEnemy_MatchesExpectedString)
{
    scene.addCharacter(&enemy);

    enemy.takeDamage(enemy.maxHealth());
    ASSERT_FALSE(enemy.isAlive());

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene."
        "\n\nEnemies:"
        "\n   -Enemy1 (Dead)",
        scene.describe());
}

TEST_F(SceneTest, Describe_IgnoresPlayer_MatchesExpectedString)
{
    scene.addCharacter(&player);
    ASSERT_TRUE(scene.findCharacter(PLAYER_ID));

    EXPECT_EQ(
        "\n\nScene1\n\nThis is a test scene.",
        scene.describe());
}

TEST_F(SceneTest, Describe_Exits_ListsDirections)
{
    scene.setExit(Direction::North, &other);
    scene.setExit(Direction::East, &third);

    ASSERT_TRUE(scene.exit(Direction::North));
    ASSERT_TRUE(scene.exit(Direction::East));

    std::string description = scene.describe();

    EXPECT_NE(std::string::npos, description.find("\n\nExits:"));
    EXPECT_NE(std::string::npos, description.find("\n   -North"));
    EXPECT_NE(std::string::npos, description.find("\n   -East"));
}
#pragma endregion

#pragma region ExitTests
TEST_F(SceneTest, Exit_NoExit_ReturnsNull)
{
    EXPECT_TRUE(scene.exits().empty());

    EXPECT_EQ(nullptr, scene.exit(Direction::North));
}

TEST_F(SceneTest, SetExit_ConnectedScene_ReturnsTarget)
{
    ASSERT_EQ(nullptr, scene.exit(Direction::North));

    scene.setExit(Direction::North, &other);

    EXPECT_EQ(&other, scene.exit(Direction::North));
}

TEST_F(SceneTest, SetExit_SameDirection_OverwritesTarget)
{
    scene.setExit(Direction::North, &other);
    ASSERT_EQ(&other, scene.exit(Direction::North));

    scene.setExit(Direction::North, &third);

    EXPECT_EQ(&third, scene.exit(Direction::North));
    EXPECT_EQ(1, scene.exits().size());
}

TEST_F(SceneTest, Exits_MultipleDirections_ReturnsAllExits)
{
    scene.setExit(Direction::North, &other);
    scene.setExit(Direction::Down, &third);

    const auto& exits = scene.exits();

    ASSERT_EQ(2, exits.size());

    EXPECT_EQ(&other, exits.at(Direction::North));
    EXPECT_EQ(&third, exits.at(Direction::Down));
}
#pragma endregion

#pragma region ItemTests
TEST_F(SceneTest, FindItem_NoItem_ReturnsNull)
{
    EXPECT_TRUE(scene.items().empty());

    EXPECT_EQ(nullptr, scene.findItem("note1"));
}

TEST_F(SceneTest, AddItem_FindItem_ReturnsItem)
{
    scene.addItem(std::make_unique<Note>("note1", "Note1", "This is a test note."));

    Item* item = scene.findItem("note1");

    ASSERT_NE(nullptr, item);
    EXPECT_EQ("note1", item->id());
    EXPECT_EQ(1, scene.items().size());
}

TEST_F(SceneTest, RemoveItem_MissingItem_ReturnsNull)
{
    scene.addItem(std::make_unique<Note>("note1", "Note1", "This is a test note."));

    EXPECT_EQ(nullptr, scene.removeItem("note2"));
    EXPECT_EQ(1, scene.items().size());
    EXPECT_TRUE(scene.findItem("note1"));
}

TEST_F(SceneTest, RemoveItem_ExistingItem_TransfersOwnership)
{
    scene.addItem(std::make_unique<Note>("note1", "Note1", "This is a test note."));

    std::unique_ptr<Item> item = scene.removeItem("note1");

    ASSERT_NE(nullptr, item);
    EXPECT_EQ("note1", item->id());

    EXPECT_TRUE(scene.items().empty());
    EXPECT_EQ(nullptr, scene.findItem("note1"));
    EXPECT_EQ(nullptr, scene.removeItem("note1"));
}
#pragma endregion

#pragma region CharacterTests
TEST_F(SceneTest, FindCharacter_NoCharacter_ReturnsNull)
{
    EXPECT_TRUE(scene.characters().empty());

    EXPECT_EQ(nullptr, scene.findCharacter("enemy1"));
}

TEST_F(SceneTest, AddCharacter_FindCharacter_ReturnsCharacter)
{
    scene.addCharacter(&enemy);

    Character* c = scene.findCharacter("enemy1");

    ASSERT_NE(nullptr, c);
    EXPECT_EQ(&enemy, c);
    EXPECT_EQ(1, scene.characters().size());
}

TEST_F(SceneTest, Characters_MultipleCharacters_ReturnsAllCharacters)
{
    scene.addCharacter(&enemy);
    scene.addCharacter(&townsfolk);

    const std::vector<Character*>& characters = scene.characters();

    ASSERT_EQ(2, characters.size());

    EXPECT_EQ(&enemy, characters[0]);
    EXPECT_EQ(&townsfolk, characters[1]);
}

TEST_F(SceneTest, RemoveCharacter_ExistingCharacter_RemovesCharacter)
{
    scene.addCharacter(&enemy);

    scene.removeCharacter(&enemy);

    EXPECT_TRUE(scene.characters().empty());
    EXPECT_EQ(nullptr, scene.findCharacter("enemy1"));
}

TEST_F(SceneTest, RemoveCharacter_MissingCharacter_KeepsOtherCharacters)
{
    scene.addCharacter(&enemy);

    scene.removeCharacter(&townsfolk);

    ASSERT_EQ(1, scene.characters().size());
    EXPECT_EQ(&enemy, scene.findCharacter("enemy1"));
}
#pragma endregion

#pragma region DarkTests
TEST_F(SceneTest, DarkByDefault_NotSet_ReturnsFalse)
{
    EXPECT_FALSE(scene.darkByDefault());
    EXPECT_FALSE(scene.isDark());
}

TEST_F(SceneTest, SetDark_NoLightSource_ReturnsTrue)
{
    scene.setDark(true);

    EXPECT_TRUE(scene.darkByDefault());
    EXPECT_TRUE(scene.isDark());

    scene.setDark(false);

    EXPECT_FALSE(scene.darkByDefault());
    EXPECT_FALSE(scene.isDark());
}

TEST_F(SceneTest, IsDark_UnlitLightSource_ReturnsTrue)
{
    auto torch = std::make_unique<LightSource>("torch", "Torch", "Illuminates dark rooms.");
    ASSERT_FALSE(torch->isLit());

    player.addItem(std::move(torch));

    scene.addCharacter(&player);
    scene.setDark(true);

    ASSERT_FALSE(player.hasLight());

    EXPECT_TRUE(scene.isDark());
}

TEST_F(SceneTest, IsDark_LitLightSource_ReturnsFalse)
{
    auto torch = std::make_unique<LightSource>("torch", "Torch", "Illuminates dark rooms.");
    torch->use(player);
    ASSERT_TRUE(torch->isLit());

    player.addItem(std::move(torch));

    scene.addCharacter(&player);
    scene.setDark(true);

    ASSERT_TRUE(player.hasLight());
    ASSERT_TRUE(scene.darkByDefault());

    EXPECT_FALSE(scene.isDark());
}

TEST_F(SceneTest, IsDark_ExtinguishedLightSource_ReturnsTrue)
{
    auto torch = std::make_unique<LightSource>("torch", "Torch", "Illuminates dark rooms.");
    torch->use(player); // Light
    ASSERT_TRUE(torch->isLit());

    player.addItem(std::move(torch));

    scene.addCharacter(&player);
    scene.setDark(true);
    ASSERT_FALSE(scene.isDark());

    ASSERT_EQ("The Torch is now off.", player.findItem("torch")->use(player));

    EXPECT_TRUE(scene.isDark());
}

TEST_F(SceneTest, IsDark_LitScene_ReturnsFalse)
{
    auto torch = std::make_unique<LightSource>("torch", "Torch", "Illuminates dark rooms.");
    torch->use(player);
    player.addItem(std::move(torch));

    scene.addCharacter(&player);

    ASSERT_FALSE(scene.darkByDefault());

    EXPECT_FALSE(scene.isDark());
}
#pragma endregion
