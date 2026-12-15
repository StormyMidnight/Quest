#include <gtest/gtest.h>
#include "Container.hpp"
#include "Player.hpp"

#pragma region Fixture
class ContainerTest : public testing::Test
{
protected:
    Player player = {
        "player"
    };

    Container container = {
        "test",
        "Test",
        "This is a test container." };

    void SetUp() override {
        player.addItem(std::make_unique<Item>("item2", "Item2", "Test item 2"));
        player.addItem(std::make_unique<Item>("item3", "Item3", "Test item 3"));

        container.use(player); // Open
        container.put(std::make_unique<Item>("item1", "Item1", "Test item 1"));
        container.use(player); // Close
    }
};
#pragma endregion

#pragma region DescribeTests
TEST_F(ContainerTest, Describe_Closed_ReturnsExpectedString)
{
    EXPECT_EQ(container.describe(), "This is a test container. It is closed.");
}

TEST_F(ContainerTest, Describe_Empty_ReturnsExpectedString)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    ASSERT_EQ(container.contents().size(), 1);

    std::unique_ptr<Item> item = container.take("item1");

    ASSERT_NE(item, nullptr);
    EXPECT_EQ(item->id(), "item1");

    EXPECT_TRUE(container.contents().empty());

    EXPECT_EQ(container.describe(), "This is a test container. It is empty.");
}

TEST_F(ContainerTest, Describe_HasContents_ReturnsExpectedString)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    EXPECT_FALSE(container.contents().empty());

    EXPECT_EQ(container.describe(), "This is a test container. It contains:\n  - Item1");
}
#pragma endregion

#pragma region TakeTests
TEST_F(ContainerTest, Take_NotOpen_ReturnsNull)
{
    ASSERT_FALSE(container.isOpen());

    EXPECT_EQ(container.take("item1"), nullptr);
}

TEST_F(ContainerTest, Take_EmptyId_ReturnsNull)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    EXPECT_EQ(container.take(""), nullptr);
}

TEST_F(ContainerTest, Take_MissingItemId_ReturnsNull)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    EXPECT_EQ(container.take("item2"), nullptr);
}

TEST_F(ContainerTest, Take_ExistingItem_TransfersOwnership)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    ASSERT_EQ(container.contents().size(), 1);

    std::unique_ptr<Item> item = container.take("item1");

    ASSERT_NE(item, nullptr);
    EXPECT_EQ(item->id(), "item1");

    EXPECT_TRUE(container.contents().empty());
    EXPECT_EQ(container.take("item1"), nullptr);
}
#pragma endregion

#pragma region PutTests
TEST_F(ContainerTest, Put_NewItem_AddsContents)
{
    container.use(player);
    ASSERT_TRUE(container.isOpen());

    ASSERT_EQ(container.contents().size(), 1);

    container.put(player.removeItem("item2"));

    EXPECT_EQ(container.contents().size(), 2);
}
#pragma endregion

#pragma region ContentsTests
TEST_F(ContainerTest, Contents_IgnoresClosedState)
{
    ASSERT_FALSE(container.isOpen());

    auto& contents = container.contents();

    EXPECT_EQ(contents.size(), 1);
}
#pragma endregion