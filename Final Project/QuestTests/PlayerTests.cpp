#include <gtest/gtest.h>
#include "Level.hpp"
#include "Player.hpp"
#include "Scene.hpp"
#include "Enemy.hpp"
#include "TownsFolk.hpp"
#include "Note.hpp"
#include "Container.hpp"
#include "LightSource.hpp"

#pragma region Fixture
// Neccessary for deterministic damage
class PlayerOverride : public Player
{
public:
    using Player::Player;

    void setDamage(int damage)
    {
        nextDamage_ = damage;
    }

protected:
    int randDmg() override
    {
        return nextDamage_;
    }

private:
    int nextDamage_ = 0;
};

class PlayerTest : public testing::Test
{
protected:
    PlayerOverride player = {
        PLAYER_ID,
        PLAYER_NAME,
        PLAYER_DESC,
        3
    };

    Level level = {
            "level1",
            "level1",
            "This is a test level"
    };

    void SetUp() override
    {
        // Scenes
        level.addScene(
            std::make_unique<Scene>(
                "scene1",
                "scene1",
                "This is a test scene."));

        level.addScene(
            std::make_unique<Scene>(
                "scene2",
                "scene2",
                "This is another test scene."));

        level.connect(
            "scene1",
            Direction::North,
            "scene2"
        );

        // Scene Items
        level.scene("scene1")->addItem(std::make_unique<Note>("note1", "note1", "This is a test note."));
        level.scene("scene1")->addItem(std::make_unique<Container>("container1", "container1", "This is a test container."));
        level.scene("scene2")->addItem(std::make_unique<Note>("note2", "note2", "This is another test note."));

        // Scene Characters
        std::vector<std::string> townsfolk1_lines = { "This is just a test." };
        std::vector<std::string> enemy1_lines = { "This is just a test." };
        std::vector<std::string> enemy2_lines = { "This is just a test." };

        level.addCharacter(std::make_unique<Townsfolk>("townsfolk1", "Townsfolk1", "This is a test townsfolk.", townsfolk1_lines), "scene1");
        level.addCharacter(std::make_unique<Enemy>("enemy1", "Enemy1", "This is a test enemy.", enemy1_lines, 6, 3), "scene1");
        level.addCharacter(std::make_unique<Enemy>("enemy2", "Enemy2", "This is another test enemy.", enemy2_lines, 4, 1), "scene2");

        // Level Starting Scene
        level.setStart("scene1");

        // Player Items
        player.addItem(std::make_unique<Weapon>("sword", "sword", "Trusty sword.", 1, 1));
        player.addItem(std::make_unique<LightSource>("torch", "torch", "Illuminates dark rooms.", 1, true, false));
    }
};
#pragma endregion

#pragma region Move Tests
TEST_F(PlayerTest, Move_UninitializedLocationFail_MatchesExpectedString)
{
    ASSERT_FALSE(player.location());

    EXPECT_EQ("You are nowhere.", player.move(Direction::North));
}

TEST_F(PlayerTest, Move_InvalidExitFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    EXPECT_EQ("You can't go that way.", player.move(Direction::South));
}

TEST_F(PlayerTest, Move_LocationChangesSuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    EXPECT_EQ(level.scene("scene2")->describe(), player.move(Direction::North));
    EXPECT_EQ(level.scene("scene2"), player.location());
    EXPECT_TRUE(level.scene("scene2")->findCharacter(player.id()));
}
#pragma endregion

#pragma region Take Tests
TEST_F(PlayerTest, Take_UninitializedLocationFail_MatchesExpectedString)
{
    ASSERT_FALSE(player.location());

    EXPECT_EQ("You are nowhere.", player.take("note1"));
}

TEST_F(PlayerTest, Take_MissingItemFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_FALSE(player.location()->findItem("note2"));

    EXPECT_EQ("You don't see that here.", player.take("note2"));
}

TEST_F(PlayerTest, Take_DarkSceneFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.location()->findItem("note1"));

    level.scene("scene1")->setDark(true);
    ASSERT_TRUE(level.scene("scene1")->isDark());

    EXPECT_EQ("It's too dark to see anything.", player.take("note1"));
}

TEST_F(PlayerTest, Take_NotTakeableFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.location()->findItem("container1"));
    ASSERT_FALSE(player.location()->findItem("container1")->takeable());

    EXPECT_EQ("You can't take that.", player.take("container1"));
}

TEST_F(PlayerTest, Take_ItemTransferedToInventorySuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.location()->findItem("note1"));

    EXPECT_EQ("Taken.", player.take("note1"));
    EXPECT_FALSE(player.location()->findItem("note1"));
    EXPECT_TRUE(player.findItem("note1"));
}
#pragma endregion

#pragma region Drop Tests
TEST_F(PlayerTest, Drop_UninitializedLocationFail_MatchesExpectedString)
{
    ASSERT_FALSE(player.location());
    ASSERT_TRUE(player.findItem("sword"));

    EXPECT_EQ("You are nowhere.", player.drop("sword"));
}

TEST_F(PlayerTest, Drop_MissingItemFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_FALSE(player.findItem("note1"));

    EXPECT_EQ("You don't have that.", player.drop("note1"));
}

TEST_F(PlayerTest, Drop_NotDroppableFail_MatchesExpected)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.findItem("torch"));
    ASSERT_FALSE(player.findItem("torch")->droppable());

    EXPECT_EQ("You can't drop that.", player.drop("torch"));
}

TEST_F(PlayerTest, Drop_ItemTransferedToSceneSuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.findItem("sword"));
    ASSERT_TRUE(player.findItem("sword")->droppable());

    EXPECT_EQ("Dropped.", player.drop("sword"));
    EXPECT_TRUE(player.location()->findItem("sword"));
    EXPECT_FALSE(player.findItem("sword"));
}

TEST_F(PlayerTest, Drop_DarkSceneSuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.findItem("sword"));
    ASSERT_TRUE(player.findItem("sword")->droppable());

    level.scene("scene1")->setDark(true);
    ASSERT_TRUE(level.scene("scene1")->isDark());

    EXPECT_EQ("Dropped.", player.drop("sword"));
}
#pragma endregion

#pragma region Inspect Tests
TEST_F(PlayerTest, Inspect_UninitializedLocationFail_MatchesExpectedString)
{
    ASSERT_FALSE(player.location());
    ASSERT_TRUE(player.findItem("sword"));

    EXPECT_EQ("You are nowhere.", player.inspect("sword"));
}

TEST_F(PlayerTest, Inspect_MissingItemFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_FALSE(player.findItem("note2"));
    ASSERT_FALSE(player.location()->findItem("note2"));

    EXPECT_EQ("You don't see that here or in your inventory.", player.inspect("note2"));
}

TEST_F(PlayerTest, Inspect_DarkSceneFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.findItem("sword"));

    level.scene("scene1")->setDark(true);
    ASSERT_TRUE(level.scene("scene1")->isDark());

    EXPECT_EQ("It's too dark to see anything.", player.inspect("sword"));
}

TEST_F(PlayerTest, Inspect_ItemInInventorySuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.findItem("sword"));

    EXPECT_EQ(
        "You retrieve the " + 
            player.findItem("sword")->name() + " from your inventory...\n" + 
            player.findItem("sword")->describe(), 
        player.inspect("sword"));
}

TEST_F(PlayerTest, Inspect_ItemInSceneSuccess_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(player.location()->findItem("note1"));

    EXPECT_EQ(
        "You inspect the " + 
            player.location()->findItem("note1")->name() + "...\n" + 
            player.location()->findItem("note1")->describe(), 
        player.inspect("note1"));
}
#pragma endregion

#pragma region Attack Tests
TEST_F(PlayerTest, Attack_UnitializedLocationFail_MatchesExpectedString)
{
    ASSERT_FALSE(player.location());
    ASSERT_TRUE(level.scene("scene1")->findCharacter("enemy1"));

    EXPECT_EQ("You are nowhere.", player.attack("enemy1"));
}

TEST_F(PlayerTest, Attack_DarkSceneFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_TRUE(level.scene("scene1")->findCharacter("enemy1"));

    level.scene("scene1")->setDark(true);
    ASSERT_TRUE(level.scene("scene1")->isDark());

    EXPECT_EQ("It's too dark to see anything.", player.attack("enemy1"));
}

TEST_F(PlayerTest, Attack_MissingCharacterFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    ASSERT_FALSE(level.scene("scene1")->findCharacter("enemy2"));

    EXPECT_EQ("You don't see them here.", player.attack("enemy2"));
}

TEST_F(PlayerTest, Attack_AttackingYourselfFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter(player.id()));

    EXPECT_EQ("Why are you attacking yourself?", player.attack(player.id()));
}

TEST_F(PlayerTest, Attack_AttackingTownsfolkFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter("townsfolk1"));

    EXPECT_EQ("Attacking innocents is not the hero's way!", player.attack("townsfolk1"));
}

TEST_F(PlayerTest, Attack_ZeroDamageFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);
    ASSERT_TRUE(level.scene("scene1")->findCharacter("enemy1"));
    ASSERT_TRUE(level.scene("scene1")->findCharacter("enemy1")->isAlive());

    player.setDamage(0);

    EXPECT_EQ("You miss!", player.attack("enemy1"));
}

TEST_F(PlayerTest, Attack_DeadEnemyFail_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);

    auto* e = level.scene("scene1")->findCharacter("enemy1");
    ASSERT_TRUE(e);

    e->takeDamage(6);
    ASSERT_FALSE(e->isAlive());

    player.setDamage(3);

    EXPECT_EQ("The " + e->name() + " is already dead.", player.attack("enemy1"));
}

TEST_F(PlayerTest, Attack_Success_MatchesExpectedString)
{
    player.setLocation(level.scene("scene1"));
    ASSERT_TRUE(player.location());

    level.scene("scene1")->addCharacter(&player);

    auto* e = level.scene("scene1")->findCharacter("enemy1");
    ASSERT_TRUE(e);
    ASSERT_TRUE(e->isAlive());

    int damage = 3;
    player.setDamage(damage);

    EXPECT_EQ(
        "You attack the " + e->name() + 
            " and deal " + std::to_string(damage) +
            " damage!", 
        player.attack("enemy1"));
}
#pragma endregion