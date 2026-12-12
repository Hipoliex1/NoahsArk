/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Game.cpp - Menus, inventory, statistics and file interaction.
*/
#include "Game.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstdlib>
#if defined(__unix__) || defined(__APPLE__)
#include <unistd.h>
#include <sys/ioctl.h>
#endif

namespace {
    const char* SAVE_FILE = "ark_save.txt";
    const char* TEMP_FILE = "ark_save.tmp";
    const std::string RULE(64, '-');

    // Detect an interactive terminal before clearing the screen
    bool terminalAvailable() {
#if defined(__unix__) || defined(__APPLE__)
        const char* term = std::getenv("TERM");
        return isatty(STDIN_FILENO) && isatty(STDOUT_FILENO) &&
               term && std::string(term) != "dumb";
#else
        return false;
#endif
    }

    int terminalWidth() {
#if defined(__unix__) || defined(__APPLE__)
        struct winsize size = {};
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0)
            return size.ws_col;
#endif
        return 80;
    }
}

Game::Game(bool useColor, bool useCompactTitle)
    : colorEnabled(useColor), inputClosed(false), compactTitle(useCompactTitle),
      interactive(terminalAvailable()) {}

std::string Game::colored(const std::string& text, const std::string& color) const {
    return colorEnabled ? "\033[" + color + "m" + text + "\033[0m" : text;
}

// Reject input that is not a single menu number
int Game::readChoice(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            inputClosed = true;
            return minimum;
        }
        std::istringstream input(line);
        int choice;
        char extra;
        if (input >> choice && !(input >> extra) && choice >= minimum && choice <= maximum)
            return choice;
        std::cout << "Please enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

void Game::clearScreen() const {
    if (interactive) std::cout << "\033[2J\033[H";
}

// Read a full line for the Enter prompt
void Game::pause() {
    std::cout << "\nPress ENTER to continue...";
    std::string line;
    if (!std::getline(std::cin, line)) inputClosed = true;
}

void Game::welcome() {
    clearScreen();
    std::cout << '\n';
    if (compactTitle || terminalWidth() < 64) {
        std::cout << colored("NOAH'S ARK", "36;1") << '\n';
    } else {
        const std::string banner = R"ARK(
#   #  ###   ###  #   # ##  ####     ###  ####  #   #
##  # #   # #   # #   #  # #        #   # #   # #  #
# # # #   # ##### #####     ###     ##### ####  ###
#  ## #   # #   # #   #        #    #   # #  #  #  #
#   #  ###  #   # #   #    ####     #   # #   # #   #
)ARK";
        std::cout << colored(banner, "36;1");
        const std::string ship = R"ARK(
                    /\
                   /  \
              ____/____\____
              |  []  []   |
           ___|___________|___
           \_________________/
         ~~~~ ~~~~ ~~~~ ~~~~ ~~~~
)ARK";
        std::cout << colored(ship, "33");
    }
    std::cout << "\nSURVIVAL & MANAGEMENT SIMULATOR\n"
              << "Six species. Twelve animals. Thirty-six months.\n\n"
              << "Manage your resources, protect your animals\n"
              << "and survive the journey.\n\n"
              << "Developed by Francisco Cisneros\n"
              << "CIS 142 - Final Programming Project\n";
    pause();
}

void Game::mainMenu() const {
    std::cout << '\n' << colored("NOAH'S ARK | MAIN MENU", "36;1") << '\n' << RULE << '\n'
              << "1 - New game\n2 - Load game\n3 - How to play\n4 - Exit\n";
}

void Game::howToPlay() const {
    std::cout << "\nHOW TO PLAY\n" << RULE << '\n'
              << "Goal: Reach month 36 with all six species able to reproduce.\n"
              << "You start with one male and one female of each species.\n"
              << "Each month ages the animals and uses food.\n"
              << "Fish breed every 6 months, birds every 9, mammals every 12.\n"
              << "The ark can hold up to 50 animals.\n"
              << "If any species disappears or loses either sex, you lose.\n\n"
              << "Treat Sick and Critical animals using medical supplies.\n"
              << "Each treatment improves health by one level.\n"
              << "Prioritize animals that are the last of their sex.\n"
              << "Check your food supply and trade medicine for food if needed.\n"
              << "Each month may bring an unexpected event.\n"
              << "Only advancing a month consumes time.\n"
              << "Save your game to resume it later from the main menu.\n";
}

void Game::dashboard() const {
    int filled = ark.population() * 20 / ARK_CAPACITY;
    std::cout << '\n' << RULE << '\n' << colored("NOAH'S ARK | SURVIVAL & MANAGEMENT SIMULATOR", "36;1")
              << '\n' << RULE << '\n';
    std::cout << "Month: " << ark.getMonth() << '/' << GOAL_MONTH
              << "  |  Population: " << ark.population() << '/' << ARK_CAPACITY << '\n';
    std::cout << "Capacity: [" << std::string(filled, '#') << std::string(20 - filled, '-')
              << "] " << ark.population() * 100 / ARK_CAPACITY << "%\n";
    std::cout << "Food: " << ark.getFood() << '/' << MAX_FOOD
              << "  |  Medical supplies: " << ark.getMedicine() << '/' << MAX_MEDICINE << '\n';
    std::cout << colored("Healthy: " + std::to_string(ark.countHealth(Health::Healthy)), "32")
              << "  |  " << colored("Sick: " + std::to_string(ark.countHealth(Health::Sick)), "33")
              << "  |  " << colored("Critical: " + std::to_string(ark.countHealth(Health::Critical)), "31") << '\n';
    int vulnerable = 0;
    bool allCanReproduce = true;
    for (const auto& species : Ark::speciesList()) {
        SpeciesCount count = ark.countSpecies(species);
        if (count.males == 0 || count.females == 0) {
            allCanReproduce = false;
            std::cout << colored("[WARNING] " + species + " cannot reproduce.", "31") << '\n';
        } else if (count.males == 1 || count.females == 1) {
            vulnerable++;
        }
    }
    if (allCanReproduce)
        std::cout << colored("[OK] All six species can reproduce.", "32") << '\n';
    if (vulnerable > 0)
        std::cout << colored("[WARNING] " + std::to_string(vulnerable) +
            (vulnerable == 1 ? " species is vulnerable." : " species are vulnerable."), "33")
            << " See statistics for details.\n";
    std::cout << RULE << '\n';
}

void Game::inventory() const {
    std::cout << "\nDETAILED INVENTORY (" << ark.population() << " animals)\n" << RULE << '\n';
    for (int i = 0; i < ark.population(); i++) {
        const Animal& animal = ark.animalAt(i);
        std::string text = "Animal #" + std::to_string(i + 1) + ": " + animal.description();
        std::string color = animal.getHealth() == Health::Critical ? "31" :
                            animal.getHealth() == Health::Sick ? "33" : "32";
        std::cout << colored(text, color) << '\n';
    }
}

void Game::statistics() const {
    std::cout << "\nSPECIES STATISTICS\n" << RULE << '\n';
    std::cout << std::left << std::setw(15) << "Species" << std::setw(8) << "Male"
              << std::setw(8) << "Female" << std::setw(8) << "Total" << "Status\n";
    for (const auto& species : Ark::speciesList()) {
        SpeciesCount count = ark.countSpecies(species);
        std::string state = count.males + count.females == 0 ? "Extinct" :
            count.males == 0 || count.females == 0 ? "Cannot reproduce" :
            count.males == 1 || count.females == 1 ? "At risk" : "Stable";
        std::cout << std::setw(15) << species << std::setw(8) << count.males
                  << std::setw(8) << count.females << std::setw(8) << count.males + count.females
                  << state << '\n';
    }
    std::cout << std::right << "\nBirths: " << ark.getBirths() << " | Deaths: " << ark.getDeaths()
              << " | Births blocked: " << ark.getBlockedBirths() << " | Score: " << ark.score() << '\n';
}

void Game::showHistory() const {
    std::cout << "\nEVENT HISTORY\n" << RULE << '\n';
    showNewEvents(0);
}

void Game::showNewEvents(std::size_t first) const {
    const auto& history = ark.getHistory();
    for (std::size_t i = first; i < history.size(); i++) {
        const std::string& entry = history[i];
        if (entry.find("[DEATH]") != std::string::npos || entry.find("[GAME OVER]") != std::string::npos)
            std::cout << colored(entry, "31") << '\n';
        else if (entry.find("[BIRTH]") != std::string::npos || entry.find("[VICTORY]") != std::string::npos)
            std::cout << colored(entry, "32") << '\n';
        else if (entry.find("[WARNING]") != std::string::npos || entry.find("[HEALTH]") != std::string::npos)
            std::cout << colored(entry, "33") << '\n';
        else std::cout << entry << '\n';
    }
}

void Game::manageAnimals() {
    while (!inputClosed) {
        inventory();
        std::cout << "\nMedical supplies: " << ark.getMedicine()
                  << " | One supply improves health by one level.\n";
        int choice = readChoice("Animal number to treat (0 to return): ", 0, ark.population());
        if (choice == 0 || inputClosed) return;
        if (ark.treatAnimal(choice - 1))
            std::cout << "Treatment successful. " << ark.animalAt(choice - 1).description() << '\n';
        else std::cout << "Treatment unavailable: animal is healthy or supplies are exhausted.\n";
    }
}

void Game::manageResources() {
    while (!inputClosed) {
        std::cout << "\nRESOURCE MANAGEMENT\n" << RULE << '\n'
                  << "Food: " << ark.getFood() << '/' << MAX_FOOD << '\n'
                  << "Medical supplies: " << ark.getMedicine() << '/' << MAX_MEDICINE << '\n'
                  << "Next month's food need: " << ark.population() << '\n'
                  << "Monthly replenishment: 40 food and 2 medical supplies (up to storage limits).\n"
                  << "1 - Trade one medical supply for 10 food\n0 - Return\n";
        int choice = readChoice("Enter your choice: ", 0, 1);
        if (choice == 0 || inputClosed) return;
        if (ark.tradeMedicineForFood()) std::cout << "Trade successful.\n";
        else std::cout << "Trade unavailable: no supplies or not enough food storage.\n";
    }
}

// Write to a temporary file before replacing a save
bool Game::saveGame() {
    std::ifstream existing(SAVE_FILE);
    if (existing) {
        existing.close();
        if (readChoice("Overwrite existing save? 1 - Yes, 0 - Cancel: ", 0, 1) != 1
            || inputClosed) {
            std::cout << "Save canceled.\n";
            return false;
        }
    }
    std::ofstream file(TEMP_FILE);
    bool success = file && ark.save(file);
    file.close();
    if (!success || !file) {
        std::remove(TEMP_FILE);
        std::cout << "Unable to write the save file.\n";
        return false;
    }
    if (std::rename(TEMP_FILE, SAVE_FILE) == 0) {
        std::cout << "Game saved to " << SAVE_FILE << ".\n";
        return true;
    }
#if defined(__unix__) || defined(__APPLE__)
    std::remove(TEMP_FILE);
    std::cout << "Unable to replace the existing save.\n";
    return false;
#else
    // Back up the old save on platforms without replace-on-rename
    const char* backup = "ark_save.bak";
    std::ifstream existingBackup(backup);
    if (existingBackup || std::rename(SAVE_FILE, backup) != 0) {
        std::remove(TEMP_FILE);
        std::cout << "Unable to replace the existing save.\n";
        return false;
    }
    if (std::rename(TEMP_FILE, SAVE_FILE) == 0) {
        std::remove(backup);
        std::cout << "Game saved to " << SAVE_FILE << ".\n";
        return true;
    } else {
        if (std::rename(backup, SAVE_FILE) != 0)
            std::cout << "Previous save is available in ark_save.bak.\n";
        std::remove(TEMP_FILE);
        std::cout << "Unable to replace the existing save.\n";
    }
    return false;
#endif
}

bool Game::loadGame(bool confirm) {
    std::ifstream file(SAVE_FILE);
    if (!file) {
        std::cout << "No readable saved game was found.\n";
        return false;
    }
    if (confirm) {
        std::cout << "Loading replaces the current unsaved progress.\n";
        if (readChoice("1 - Load, 0 - Cancel: ", 0, 1) != 1 || inputClosed)
            return false;
    }
    if (ark.load(file)) {
        std::cout << "Game loaded successfully.\n";
        return true;
    }
    std::cout << "Invalid save file. The current game was not changed.\n";
    return false;
}

void Game::finalReport() const {
    if (ark.status() == GameStatus::Won)
        std::cout << colored("VICTORY! All six species can reproduce after 36 months.", "32;1") << '\n';
    else std::cout << colored("GAME OVER: " + ark.lossReason(), "31;1") << '\n';
    statistics();
}

// Confirm whether to save before leaving the session
bool Game::leaveGame() {
    std::cout << "\nRETURN TO MAIN MENU\n"
              << "1 - Save and return\n2 - Return without saving\n0 - Cancel\n";
    int choice = readChoice("Enter your choice: ", 0, 2);
    if (inputClosed) return true;
    if (choice == 1) {
        bool saved = saveGame();
        pause();
        return saved;
    }
    return choice == 2;
}

void Game::play() {
    while (!inputClosed) {
        clearScreen();
        dashboard();
        bool playing = ark.status() == GameStatus::Playing;
        if (!playing) {
            finalReport();
            std::cout << "\n1 - Check inventory\n2 - View event history\n"
                      << "3 - Return to main menu\n4 - Save final state\n";
            int choice = readChoice("Enter your choice: ", 1, 4);
            if (inputClosed || choice == 3) return;
            if (choice == 1) inventory();
            else if (choice == 2) showHistory();
            else saveGame();
            pause();
            continue;
        }
        std::cout << "\nYou have been on the ark for " << ark.getMonth() << (ark.getMonth() == 1 ? " month. Would you like to:\n" : " months. Would you like to:\n")
                  << "1 - Let another month pass\n2 - Check inventory\n3 - Quit (return to main menu)\n"
                  << "4 - Manage animals\n5 - Check resources\n6 - View statistics and history\n"
                  << "7 - Save game\n8 - Load game\n";
        int choice = readChoice("Enter your choice: ", 1, 8);
        if (inputClosed) return;
        switch (choice) {
            case 1: {
                std::size_t first = ark.getHistory().size();
                ark.advanceMonth();
                clearScreen();
                std::cout << "\nMONTHLY REPORT - MONTH " << ark.getMonth() << '\n' << RULE << '\n';
                showNewEvents(first);
                pause();
                break;
            }
            case 2: clearScreen(); inventory(); pause(); break;
            case 3: if (leaveGame()) return; break;
            case 4: clearScreen(); manageAnimals(); break;
            case 5: clearScreen(); manageResources(); break;
            case 6: clearScreen(); statistics(); showHistory(); pause(); break;
            case 7: saveGame(); pause(); break;
            case 8: loadGame(true); if (!inputClosed) pause(); break;
        }
    }
}

void Game::run() {
    welcome();
    while (!inputClosed) {
        clearScreen();
        mainMenu();
        int choice = readChoice("Enter your choice: ", 1, 4);
        if (inputClosed) break;
        if (choice == 1) {
            ark = Ark();
            play();
        } else if (choice == 2) {
            if (loadGame(false)) { pause(); play(); }
            else pause();
        } else if (choice == 3) {
            clearScreen();
            howToPlay();
            pause();
        } else break;
    }
    std::cout << "Goodbye!\n";
}
