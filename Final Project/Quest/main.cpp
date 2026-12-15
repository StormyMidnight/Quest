#include "Game.hpp"

#include <exception>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{

#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (output != INVALID_HANDLE_VALUE &&
        GetConsoleMode(output, &mode))
    {
        SetConsoleMode(
            output,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }

    SetConsoleOutputCP(CP_UTF8);
#endif

    try
    {
        Game game;
        game.run();
    }
    catch (const std::exception& e)
    {
        std::cerr
            << "Unable to start game: "
            << e.what()
            << '\n';

        return 1;
    }
}