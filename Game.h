/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Game.h - Console interface and game controller.
*/
#ifndef GAME_H
#define GAME_H

#include "Ark.h"

class Game {
private:
    Ark ark;
    bool colorEnabled;
    bool inputClosed;
    bool compactTitle;
    bool interactive;
    std::string colored(const std::string& text, const std::string& color) const;
    int readChoice(const std::string& prompt, int minimum, int maximum);
    void clearScreen() const;
    void pause();
    void welcome();
    void mainMenu() const;
    void howToPlay() const;
    void play();
    bool leaveGame();
    void dashboard() const;
    void inventory() const;
    void statistics() const;
    void showHistory() const;
    void showNewEvents(std::size_t first) const;
    void manageAnimals();
    void manageResources();
    bool saveGame();
    bool loadGame(bool confirm);
    void finalReport() const;

public:
    explicit Game(bool useColor = false, bool useCompactTitle = false);
    void run();
};

#endif
