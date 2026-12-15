#pragma once

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <vector>
#include <map>

#include "Player.hpp"
#include "FileTools.hpp"
#include "StringTools.hpp"
#include "ConsoleTools.hpp"
#include "VocabDictionary.hpp"

const std::string TITLE_PATH = "menus/newgame_menu.txt";
const std::string FAREWELL_MESSAGE = "Thanks for playing!";

const int PRINT_DELAYMS_MAX = 0;

const int SCREEN_WIDTH = 100;
const int HORIZONTAL_PADDING = 2;
const int VERTICAL_PADDING = 1;

// Scene Border
struct Border
{
    char TOP;
    char LEFT;
    char RIGHT;
    char BOTTOM;
    char PADDING;
};

inline const Border BORDER1{ '=', '|', '|', '=', ' ' };
inline const Border BORDER2{ '+', '|', '|', '=', ' ' };

class GameScreen
{
public:
    GameScreen();

    /// <summary>
    /// ANSI sequence:
    /// Clear screen and reset cursor.
    /// </summary>
    void clear() const;

    /// <summary>
    /// Steps to render game:
    /// 1. Clear screen
    /// 2. Print scene
    /// 3. Print lines, if response is not empty
    /// 4. Save cursor location
    /// 5. Print menu
    /// 6. Move cursor back to saved location
    /// </summary>
    void render(
        const std::string& scene,
        const std::string& response,
        const std::vector<Character*> cList,
        const std::string& prompt = "> ",
        bool hasBorders = true) const;

    /// <summary>
    /// Get input from user and save to string.
    /// </summary>
    std::string readCommand() const;

    /// <summary>
    /// Formats scene text, wraps in border, and prints scene.
    /// </summary>
    void printScene(const std::string& message, bool hasBorders) const;

    /// <summary>
    /// Generates and prints the help menu.
    /// </summary>
    void printHelpMenu(
        const VocabDictionary& vocabulary,
        std::ostream& output) const;

    /// <summary>
    /// Prints the help menu.
    /// </summary>
    void printTitle() const;

    std::string getTitle() const { return title_; }

private:
    std::string title_;

    void printMenu(const std::vector<Character*>& cList) const;

    /// <summary>
    /// Adds borders around lines.
    /// </summary>
    void wrapBorders(std::vector<std::string>& lines, const Border& border, int contentWidth) const;

    /// <summary>
    /// Steps:
    /// 1. Split message into a vector using \n as a delimiter
    /// 2. For each string in vector:
    ///     a. create a vector of strings with wrapped words,
    ///     b. add to return string
    /// </summary>
    std::vector<std::string> formatText(
        const std::string& message, 
        int contentWidth) const;

    /// <summary>
    /// Prints lines, with optional delay.
    /// </summary>
    void printLines(
        const std::vector<std::string>& lines, 
        unsigned int delay_ms) const;


    std::string loadTitle();
};
