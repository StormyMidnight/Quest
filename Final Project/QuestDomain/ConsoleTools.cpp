
#include "ConsoleTools.hpp"

void print_textspeed(
    const std::string& text,
    unsigned int delay_ms)
{
    // Fast break if text is over the max length
    if (delay_ms == 0 || text.length() >= MAX_LENGTH)
    {
        std::cout << text;
        return;
    }

    for (char c : text)
    {
        std::cout << c << std::flush;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(delay_ms)
        );
    }
}
