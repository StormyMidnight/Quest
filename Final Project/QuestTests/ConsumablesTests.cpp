#include <gtest/gtest.h>
#include "Consumable.hpp"
#include "Player.hpp"

#pragma region Fixture
class ConsumableTest : public testing::Test
{
protected:
    Player player = {
        "player"
    };

    Consumable consumable1 = {
        "consumable1",
        "Consumable1",
        "This is a test consumable.",
        10
    };

    Consumable consumable2 = {
        "consumable2",
        "Consumable2",
        "This is a test consumable.",
        17
    };

    void SetUp() override
    {
        player.takeDamage(10);
    }
};
#pragma endregion

#pragma region UseTests
TEST_F(ConsumableTest, Use_ReusingConsumedFails_MatchesExpectedString)
{
    ASSERT_FALSE(consumable1.consumed());

    ASSERT_EQ(
        "You use the Consumable1 and recover 10 health.", 
        consumable1.use(player));

    consumable1.use(player);
    ASSERT_TRUE(consumable1.consumed());

    EXPECT_EQ("It's gone.", consumable1.use(player));
}

TEST_F(ConsumableTest, Use_AtMaxHealthFails_MatchesExpectedString)
{
    ASSERT_FALSE(consumable1.consumed());
    ASSERT_FALSE(consumable2.consumed());
    ASSERT_EQ(PLAYER_MAXHEALTH - 10, player.health());

    consumable1.use(player);
    ASSERT_EQ(PLAYER_MAXHEALTH, player.health());

    int consMaxHeal = consumable2.healAmount();
    ASSERT_TRUE(consMaxHeal > 0);

    std::string consUseMessage = consumable2.use(player);
    ASSERT_FALSE(consumable2.consumed());

    EXPECT_EQ(PLAYER_MAXHEALTH, player.health());
    EXPECT_EQ(consMaxHeal, consumable2.healAmount());
    EXPECT_EQ("You are already at max health.", consUseMessage);
}

TEST_F(ConsumableTest, Use_FullyConsumedLeavesNothingSuccess_MatchesExpectedString)
{
    ASSERT_FALSE(consumable1.consumed());
    ASSERT_EQ(PLAYER_MAXHEALTH - 10, player.health());

    std::string consUseMessage = consumable1.use(player);
    ASSERT_TRUE(consumable1.consumed());

    EXPECT_EQ(PLAYER_MAXHEALTH, player.health());
    EXPECT_EQ(0, consumable1.healAmount());
    EXPECT_EQ("You use the Consumable1 and recover 10 health.", consUseMessage);
}

TEST_F(ConsumableTest, Use_PartiallyConsumedLeavesRemainderSuccess_MatchesExpectedString)
{
    ASSERT_FALSE(consumable2.consumed());
    ASSERT_EQ(PLAYER_MAXHEALTH - 10, player.health());

    std::string consUseMessage = consumable2.use(player);
    ASSERT_FALSE(consumable2.consumed());

    EXPECT_EQ(PLAYER_MAXHEALTH, player.health());
    EXPECT_EQ(7, consumable2.healAmount());
    EXPECT_EQ("You use the Consumable2 and recover 10 health.\n\nThere is 7 remaining.", consUseMessage);
}

TEST_F(ConsumableTest, Use_PartiallyUsedAtMaxHealthPreservesRemainderSuccess_MatchesExpectedString)
{
    consumable2.use(player);

    ASSERT_EQ(PLAYER_MAXHEALTH, player.health());
    ASSERT_EQ(7, consumable2.healAmount());

    EXPECT_EQ(
        "You are already at max health.",
        consumable2.use(player)
    );

    EXPECT_EQ(7, consumable2.healAmount());
    EXPECT_FALSE(consumable2.consumed());
}
#pragma endregion