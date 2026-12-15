#include "GameScreen.hpp"

#include <algorithm>

namespace HealthBar
{
    /// <summary>
    /// Sets console color of health bar depending on remaining health.
    /// Gradient from green to red.
    /// </summary>
    static void setHealthColor(double ratio)
    {
        std::cout << (
            ratio < 0.30 ? ANSI_RED :
            ratio < 0.45 ? ANSI_ORANGE :
            ratio < 0.60 ? ANSI_YELLOW :
            ratio < 0.75 ? ANSI_GREENYELLOW
                         : ANSI_GREEN);
    }

    /// <summary>
    /// Resets console color.
    /// </summary>
    static void resetColor()
    { 
        std::cout << ANSI_RESETTEXT; 
    }
}

GameScreen::GameScreen() : title_(loadTitle()){}

void GameScreen::clear() const
{
    std::cout
        << ANSI_CLEARSCREEN
        << ANSI_HOMECURSOR
        << std::flush;
}

void GameScreen::render(
    const std::string& scene,
    const std::string& response,
    const std::vector<Character*> cList,
    const std::string& prompt,
    bool hasBorders) const
{
    clear();
    printScene(scene, hasBorders);

    if (!response.empty())
    {
        std::cout << '\n';
        printLines(formatText(response, SCREEN_WIDTH), PRINT_DELAYMS_MAX);
    }

    std::cout
        << '\n'
        << prompt << ANSI_SAVECURSOR
        << '\n';

    printMenu(cList);

    std::cout 
        << ANSI_LOADCURSOR 
        << std::flush;
}

std::string GameScreen::readCommand() const
{
    std::string command;
    std::getline(std::cin, command);
    return command;
}

void GameScreen::printScene(const std::string& message, bool hasBorders) const
{
    // Number of characters wide for each line of scene message
    int contentWidth = 
        (SCREEN_WIDTH - 2) // Subtract 2 to account for the side borders
        - (2 * HORIZONTAL_PADDING); // Subtract left and right padding
    
    // Formats scene text, applying word wrapping
    auto lines = formatText(message, contentWidth);

    // Wraps scene message in border
    if (hasBorders)
    {
        wrapBorders(lines, BORDER1, contentWidth);
    }

    // Prints lines, with optional delay
    printLines(lines, 0);
}

void GameScreen::printMenu(const std::vector<Character*>& cList) const
{
    constexpr int barWidth = 20;

    const std::string border =
        "+" + std::string(SCREEN_WIDTH - 2, '-') + "+";

    // Print a row with the correct padding.
    // ANSI escape sequences are excluded from width calculations.
    auto printRow = [this](const std::string& text)
        {
            const int available = SCREEN_WIDTH - 6;

            for (const auto& line : formatText(text, available))
            {
                std::cout
                    << "|  "
                    << line
                    << std::string(
                        available - line.size(), ' ')
                    << "  |\n";
            }
        };

    for (const Character* c : cList)
    {
        if (!c)
        {
            continue;
        }

        // Determine character type.
        const auto* enemy =
            dynamic_cast<const Enemy*>(c);

        const auto* player =
            dynamic_cast<const Player*>(c);

        // Only display players and enemies.
        if (!enemy && !player)
        {
            continue;
        }

        // Don't display dead enemies.
        if (enemy && !enemy->isAlive())
        {
            continue;
        }

        // Calculate remaining health percentage.
        const double ratio = c->maxHealth() > 0
            ? std::clamp(
                static_cast<double>(c->health()) /
                c->maxHealth(),
                0.0,
                1.0)
            : 0.0;

        // Calculate filled health bar segments.
        const int filled = std::clamp(
            static_cast<int>(ratio * barWidth),
            0,
            barWidth);

        // Build character statistics.
        std::string suffix =
            "] " +
            std::to_string(c->health()) +
            "/" +
            std::to_string(c->maxHealth()) +
            "  ATK: " +
            std::to_string(c->attackPower());

        // Player-specific statistics.
        if (player)
        {
            suffix +=
                "  SCORE: " +
                std::to_string(player->score());
        }

        // Calculate the visible width.
        //
        // 2 = left padding
        // 4 = "HP ["
        // barWidth = health bar
        // suffix = remaining statistics

        const std::size_t contentColumns =
            2 + 4 + barWidth + suffix.size();

        if (contentColumns >
            static_cast<std::size_t>(SCREEN_WIDTH - 2))
        {
            throw std::length_error(
                "Character status exceeds screen width.");
        }

        // Top border.
        std::cout << '\n' << border << '\n';

        // Character name.
        printRow(c->name());

        // Health bar.
        std::cout << "|  HP [";

        // Filled portion.
        HealthBar::setHealthColor(ratio);

        std::cout << std::string(filled, ' ');

        HealthBar::resetColor();

        // Empty portion.
        std::cout
            << ANSI_GRAY
            << std::string(barWidth - filled, ' ')
            << ANSI_RESETTEXT;

        // Remaining statistics and right padding.
        std::cout
            << suffix
            << std::string(
                SCREEN_WIDTH - 2 - contentColumns,
                ' ')
            << "|\n";

        // Character description.
        printRow(c->describe());

        // Bottom border.
        std::cout << border << '\n';
    }
}

void GameScreen::printTitle() const
{
    std::cout << title_ << '\n';
}

void GameScreen::printHelpMenu(
    const VocabDictionary& vocabulary,
    std::ostream& output) const
{
    struct HelpRow {
        std::string type;
        std::string description;
        std::vector<std::string> aliases;
    };

    std::map<std::string, HelpRow> grouped;

    // Group aliases by their corresponding command or action.
    for (const auto& [alias, data] : vocabulary.getDictionary())
    {
        std::string canonical = "filler";
        std::string type = "Filler";

        if (data.command != Command::None)
        {
            canonical = toString(data.command);
            type = "Command";
        }
        else if (data.actVerb != ActionVerb::None)
        {
            canonical = toString(data.actVerb);
            type = "Action";
        }
        else if (data.decision != Decision::None)
        {
            canonical = toString(data.decision);
            type = "Decision";
        }

        auto& entry = grouped[canonical];

        entry.type = type;
        entry.description = data.description;
        entry.aliases.push_back(alias);
    }

    output << "Available commands and aliases\n\n";

    for (const auto& [command, entry] : grouped)
    {
        output
            << ANSI_BOLDTEXT << ANSI_UNDERLINETEXT
            << command
            << ANSI_RESETTEXT
            << '\n'
            << "  Type: " << entry.type
            << '\n'
            << "  Description: " << entry.description
            << '\n'
            << "  Aliases: ";

        for (std::size_t i = 0; i < entry.aliases.size(); ++i)
        {
            if (i != 0)
            {
                output << ", ";
            }

            output << entry.aliases[i];
        }

        output << "\n\n";
    }
}

std::string GameScreen::loadTitle()
{
    std::string title;
    if (!getFileString(TITLE_PATH, title))
    {
        throw std::runtime_error("Unable to retrieve title from text file.");
    }
    return title;
}

void GameScreen::wrapBorders(std::vector<std::string>& lines,
    const Border& border,
    int contentWidth) const
{
    std::vector<std::string> result;
    result.reserve(lines.size() + (2 * VERTICAL_PADDING) + 2);

    // Adds top border
    result.emplace_back(SCREEN_WIDTH, border.TOP);

    const std::string emptyRow =
        border.LEFT + 
        std::string(SCREEN_WIDTH - 2, border.PADDING) + 
        border.RIGHT;

    // Adds top padding
    for (int i = 0; i < VERTICAL_PADDING; i++) 
    { 
        result.push_back(emptyRow); 
    }

    // Adds lines
    for (const auto& line : lines)
    {
        if (line.size() > static_cast<std::size_t>(contentWidth))
        {
            throw std::length_error("Message line exceeds available width.");
        }

        std::string row;
        row += border.LEFT;
        row += std::string(HORIZONTAL_PADDING, border.PADDING);
        row += line;
        row += std::string(contentWidth - line.size(), border.PADDING);
        row += std::string(HORIZONTAL_PADDING, border.PADDING);
        row += border.RIGHT;
        result.push_back(std::move(row));
    }

    // Adds bottom padding
    for (int i = 0; i < VERTICAL_PADDING; i++) 
    { 
        result.push_back(emptyRow); 
    }

    // Adds bottom border
    result.emplace_back(SCREEN_WIDTH, border.BOTTOM);

    lines = std::move(result);
}

void GameScreen::printLines(const std::vector<std::string>& lines, unsigned int delay_ms) const
{
    for (const auto& line : lines)
    {
        print_textspeed(line, delay_ms);
        std::cout << '\n';
    }
}

std::vector<std::string> GameScreen::formatText(
    const std::string& message, 
    int contentWidth) const
{
    std::vector<std::string> result;
    for (std::string line : split(message, '\n'))
    {
        // Eliminate carriage return characters
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        // Use a word wrapping function to prevent words being cut off by the window.
        for (const auto& wrapped : wrapWords(line, contentWidth))
        {
            result.push_back(wrapped);
        }
    }
    return result;
}
