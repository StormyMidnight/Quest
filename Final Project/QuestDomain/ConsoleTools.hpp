#pragma once

#include <cstdlib>
#include <iostream>
#include <chrono>
#include <thread>

/*
	See https://ansi.tools/lookup for more escape codes.
*/

// Text Formatting
const std::string ANSI_RESETTEXT     = "\x1b[0m";
const std::string ANSI_BOLDTEXT      = "\x1b[1:2m";
const std::string ANSI_ITALICTEXT    = "\x1b[3m";
const std::string ANSI_UNDERLINETEXT = "\x1b[4m";
const std::string ANSI_BLINKTEXT     = "\x1b[6m";

// Text Colors
const std::string ANSI_WHITE       = "\x1b[48;5;255m";
const std::string ANSI_GRAY        = "\x1b[48;5;238m";
const std::string ANSI_GREEN       = "\x1b[48;5;40m";
const std::string ANSI_GREENYELLOW = "\x1b[48;5;112m";
const std::string ANSI_YELLOW      = "\x1b[48;5;184m";
const std::string ANSI_ORANGE      = "\x1b[48;5;172m";
const std::string ANSI_RED         = "\x1b[48;5;160m";

// Cursor
const std::string ANSI_SAVECURSOR = "\x1b[s"; // ANSI Escape Code: Save the input cursor position.
const std::string ANSI_LOADCURSOR = "\x1b[u"; // ANSI Escape Code: Return to input position.
const std::string ANSI_HOMECURSOR = "\x1b[H"; // ANSI Escape Code: Move to home position.

// Clear Screen
const std::string ANSI_CLEARSCREEN = "\x1b[2J"; // ANSI Escape Code: Clear the screen.

// Text Speed
void print_textspeed(const std::string& text, unsigned int delay_ms);
const int MAX_LENGTH = 50;