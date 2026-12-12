/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
main.cpp - Starts the simulation with terminal display options.
*/
#include "Game.h"
#include <iostream>
#include <string>
#include <cstdlib>
#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#endif

int main(int argc, char* argv[]) {
    bool color = false;
    bool compact = false;
#if defined(__unix__) || defined(__APPLE__)
    const char* term = std::getenv("TERM");
    color = isatty(STDOUT_FILENO) && term && std::string(term) != "dumb" &&
            !std::getenv("NO_COLOR");
#endif
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--color") color = true;
        else if (arg == "--no-color") color = false;
        else if (arg == "--compact") compact = true;
        else {
            std::cout << "Usage: noahs_ark [--color | --no-color] [--compact]\n";
            return arg == "--help" ? 0 : 1;
        }
    }
    Game game(color, compact);
    game.run();
    return 0;
}
