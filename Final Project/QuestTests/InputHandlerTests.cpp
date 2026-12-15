
#include <gtest/gtest.h>
#include "InputHandler.hpp"
#include "InputError.hpp"
#include "VocabDictionary.hpp"
#include <filesystem>
#include <iostream>

#pragma region Fixture
class ParsedInputTest : public testing::Test
{
protected:
    VocabDictionary dictionary;

    void SetUp() override
    {
        dictionary.fillVocabDictionary();
    }
};
#pragma endregion

#pragma region NormalizeInputTests
TEST(InputHandlerTests, NormalizeInput_ConvertsToLowercase)
{
    std::vector<std::string> result =
        normalizeInput("TAKE SWORD");

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result[0], "take");
    EXPECT_EQ(result[1], "sword");
}

TEST(InputHandlerTests, NormalizeInput_IgnoresExtraWhitespace)
{
    std::vector<std::string> result =
        normalizeInput("  TAKE   SWORD  ");

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result[0], "take");
    EXPECT_EQ(result[1], "sword");
}

TEST(InputHandlerTests, NormalizeInput_EmptyString_ReturnsEmpty)
{
    std::vector<std::string> result =
        normalizeInput("");

    EXPECT_TRUE(result.empty());
}
#pragma endregion

#pragma region ParsedInputTests
TEST(InputHandlerTests, ParsedInput_EmptyInput_ReturnsError)
{
    VocabDictionary dictionary;

    auto result = parsedInput("", dictionary);

    ASSERT_FALSE(result.ok());

    EXPECT_EQ(
        result.error().errType,
        InputErrorType::EmptyInput
    );
}
#pragma endregion

#pragma region ActionInputTests
TEST_F(ParsedInputTest, ActionInput_UnknownAction_ReturnsError)
{
    auto result = parsedInput("blue", dictionary);

    ASSERT_FALSE(result.ok());

    EXPECT_EQ(
        result.error().errType,
        InputErrorType::UnknownAction
    );
}

TEST_F(ParsedInputTest, ActionInput_MissingContext_ReturnsError)
{
    auto result = parsedInput("get", dictionary);

    ASSERT_FALSE(result.ok());

    EXPECT_EQ(
        result.error().errType,
        InputErrorType::MissingContext
    );
}

TEST_F(ParsedInputTest, ActionInput_Direction_ReturnsCorrectAction)
{
    auto result = parsedInput("go north", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Go);
    EXPECT_EQ(action.actionable.actionable, "north");
    EXPECT_EQ(action.actionable.actType, ActionableType::Direction);
}

TEST_F(ParsedInputTest, ActionInput_Take_ReturnsCorrectAction)
{
    auto result = parsedInput("take sword", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Take);
    EXPECT_EQ(action.actionable.actionable, "sword");
    EXPECT_EQ(action.actionable.actType, ActionableType::Item);
}

TEST_F(ParsedInputTest, ActionInput_Take_IgnoresFiller)
{
    auto result = parsedInput("get the sword", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Take);
    EXPECT_EQ(action.actionable.actionable, "sword");
    EXPECT_EQ(action.actionable.actType, ActionableType::Item);
}

TEST_F(ParsedInputTest, ActionInput_Take_UsesFirstValidWord)
{
    auto result = parsedInput("blah lalalasdfsssdf why don't you get the sword", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Take);
    EXPECT_EQ(action.actionable.actionable, "sword");
    EXPECT_EQ(action.actionable.actType, ActionableType::Item);
}

TEST_F(ParsedInputTest, ActionInput_Drop_ReturnsCorrectAction)
{
    auto result = parsedInput("drop sword", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Drop);
    EXPECT_EQ(action.actionable.actionable, "sword");
    EXPECT_EQ(action.actionable.actType, ActionableType::Item);
}

TEST_F(ParsedInputTest, ActionInput_Inspect_ReturnsCorrectAction)
{
    auto result = parsedInput("inspect sword", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Inspect);
    EXPECT_EQ(action.actionable.actionable, "sword");
    EXPECT_EQ(action.actionable.actType, ActionableType::Item);
}

TEST_F(ParsedInputTest, ActionInput_Search_NoActionContextRequired)
{
    auto result = parsedInput("search", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Search);
    EXPECT_EQ(action.actionable.actType, ActionableType::Location);
}

TEST_F(ParsedInputTest, ActionInput_Talk_ReturnsCorrectAction)
{
    auto result = parsedInput("talk merchant", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<ActionInput>(result.value()));

    const ActionInput& action =
        std::get<ActionInput>(result.value());

    EXPECT_EQ(action.actVerb, ActionVerb::Talk);
    EXPECT_EQ(action.actionable.actionable, "merchant");
    EXPECT_EQ(action.actionable.actType, ActionableType::Character);
}
#pragma endregion

#pragma region CommandInputTests
TEST_F(ParsedInputTest, CommandInput_Inventory_RecognizesAlias)
{
    auto result = parsedInput("i", dictionary);

    ASSERT_TRUE(result.ok());
    ASSERT_TRUE(std::holds_alternative<CommandInput>(result.value()));

    const CommandInput& command =
        std::get<CommandInput>(result.value());

    EXPECT_EQ(command.command, Command::Inventory);
}
#pragma endregion