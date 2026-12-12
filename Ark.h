/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Ark.h - Simulation, resources and persistent game state.
*/
#ifndef ARK_H
#define ARK_H

#include "Animal.h"
#include <vector>
#include <random>
#include <string>
#include <iosfwd>

const int ARK_CAPACITY = 50;
const int GOAL_MONTH = 36;
const int MAX_FOOD = 150;
const int MAX_MEDICINE = 12;

enum class GameStatus { Playing, Won, Lost };

struct SpeciesCount {
    int males = 0;
    int females = 0;
};

class Ark {
private:
    // Own all animal subclasses in one vector
    std::vector<std::unique_ptr<Animal>> animals;
    int month;
    int food;
    int medicine;
    int births;
    int deaths;
    int blockedBirths;
    std::vector<std::string> history;
    std::mt19937 randomEngine;

    int randomNumber(int low, int high);
    void record(const std::string& message);
    void monthlyEvent();
    void changeHealth(Animal& animal, Health state);
    bool updateHealth(Animal& animal, bool fed);
    void removeAnimal(int index);

public:
    explicit Ark(unsigned int seed = std::random_device{}());
    static const std::vector<std::string>& speciesList();
    int getMonth() const;
    int population() const;
    int getFood() const;
    int getMedicine() const;
    int getBirths() const;
    int getDeaths() const;
    int getBlockedBirths() const;
    const Animal& animalAt(int index) const;
    const std::vector<std::string>& getHistory() const;
    SpeciesCount countSpecies(const std::string& species) const;
    int countHealth(Health health) const;
    std::string lossReason() const;
    GameStatus status() const;
    int score() const;

    // Advance only while the game is active
    void advanceMonth();
    // Spend one supply to improve health by one level
    bool treatAnimal(int index);
    bool tradeMedicineForFood();
    // Serialize the complete game state
    bool save(std::ostream& out) const;
    // Leave the current state unchanged if loading fails
    bool load(std::istream& in);
};

#endif
