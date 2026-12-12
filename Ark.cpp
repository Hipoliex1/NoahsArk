/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Ark.cpp - Monthly simulation, game rules and save/load implementation.
*/
#include "Ark.h"
#include <algorithm>
#include <istream>
#include <ostream>
#include <sstream>
#include <utility>

const std::vector<std::string>& Ark::speciesList() {
    static const std::vector<std::string> species = {
        "cat", "dog", "goldfish", "shark", "eagle", "parakeet"
    };
    return species;
}

Ark::Ark(unsigned int seed)
    : month(0), food(100), medicine(8), births(0), deaths(0),
      blockedBirths(0), randomEngine(seed) {
    for (const std::string& species : speciesList()) {
        animals.push_back(createAnimal(species, true));
        animals.push_back(createAnimal(species, false));
    }
    record("The ark begins its journey with 12 animals.");
}

int Ark::getMonth() const { return month; }
int Ark::population() const { return static_cast<int>(animals.size()); }
int Ark::getFood() const { return food; }
int Ark::getMedicine() const { return medicine; }
int Ark::getBirths() const { return births; }
int Ark::getDeaths() const { return deaths; }
int Ark::getBlockedBirths() const { return blockedBirths; }
const Animal& Ark::animalAt(int index) const { return *animals.at(index); }
const std::vector<std::string>& Ark::getHistory() const { return history; }

int Ark::randomNumber(int low, int high) {
    std::uniform_int_distribution<int> distribution(low, high);
    return distribution(randomEngine);
}

void Ark::record(const std::string& message) {
    history.push_back("Month " + std::to_string(month) + ": " + message);
}

SpeciesCount Ark::countSpecies(const std::string& species) const {
    SpeciesCount count;
    for (const auto& animal : animals) {
        if (animal->getSpecies() == species) {
            if (animal->isFemale()) count.females++;
            else count.males++;
        }
    }
    return count;
}

int Ark::countHealth(Health health) const {
    int count = 0;
    for (const auto& animal : animals)
        if (animal->getHealth() == health) count++;
    return count;
}

// Check extinction before checking breeding pairs
std::string Ark::lossReason() const {
    for (const std::string& species : speciesList()) {
        SpeciesCount count = countSpecies(species);
        if (count.males + count.females == 0)
            return "The " + species + " species is extinct.";
    }
    for (const std::string& species : speciesList()) {
        SpeciesCount count = countSpecies(species);
        if (count.males == 0 || count.females == 0)
            return "The " + species + " species cannot reproduce.";
    }
    return "";
}

GameStatus Ark::status() const {
    if (!lossReason().empty()) return GameStatus::Lost;
    if (month >= GOAL_MONTH) return GameStatus::Won;
    return GameStatus::Playing;
}

int Ark::score() const {
    return std::max(0, month * 100 + population() * 10 + food
                       + medicine * 5 - deaths * 20);
}

void Ark::changeHealth(Animal& animal, Health state) {
    if (animal.getHealth() == state) return;
    animal.setHealth(state);
    record("[HEALTH] A " + std::string(animal.isFemale() ? "female " : "male ")
           + animal.getSpecies() + " is now " + healthName(state) + ".");
}

// Apply one health transition or return false on death
bool Ark::updateHealth(Animal& animal, bool fed) {
    Health state = animal.getHealth();
    int chance = randomNumber(1, 100);
    if (!fed) {
        if (state == Health::Healthy) changeHealth(animal, Health::Sick);
        else if (state == Health::Sick) changeHealth(animal, Health::Critical);
        else if (chance <= 50) return false;
    } else if (state == Health::Healthy) {
        if (chance <= 2) changeHealth(animal, Health::Sick);
    } else if (state == Health::Sick) {
        if (chance <= 25) changeHealth(animal, Health::Critical);
        else if (chance <= 40) changeHealth(animal, Health::Healthy);
    } else {
        if (chance <= 30) return false;
        if (chance <= 40) changeHealth(animal, Health::Sick);
    }
    return true;
}

void Ark::removeAnimal(int index) {
    const Animal& animal = *animals[index];
    record("[DEATH] A " + std::string(animal.isFemale() ? "female " : "male ")
           + animal.getSpecies() + " died.");
    animals.erase(animals.begin() + index);
    deaths++;
}

// Roll for one monthly event
void Ark::monthlyEvent() {
    if (randomNumber(1, 100) > 25) return;
    switch (randomNumber(1, 4)) {
        case 1: {
            int lost = std::min(food, 15);
            food -= lost;
            record("[EVENT] A storm destroyed " + std::to_string(lost) + " food units.");
            break;
        }
        case 2: {
            int gained = std::min(MAX_FOOD - food, 20);
            food += gained;
            record("[EVENT] The crew recovered " + std::to_string(gained) + " food units.");
            break;
        }
        case 3: {
            int gained = std::min(MAX_MEDICINE - medicine, 2);
            medicine += gained;
            record("[EVENT] Found " + std::to_string(gained) + " medical supplies.");
            break;
        }
        case 4: {
            Animal& animal = *animals[randomNumber(0, population() - 1)];
            record("[EVENT] An illness affected a " + animal.getSpecies() + ".");
            if (animal.getHealth() == Health::Healthy)
                changeHealth(animal, Health::Sick);
            // Leave already ill animals unchanged
            break;
        }
    }
}

void Ark::advanceMonth() {
    if (status() != GameStatus::Playing) return;
    month++;
    record("A new month begins.");

    // Age existing animals before births
    for (auto& animal : animals) animal->ageOneMonth();
    food = std::min(MAX_FOOD, food + 40);
    medicine = std::min(MAX_MEDICINE, medicine + 2);

    // Randomize feeding so shortages affect animals fairly
    int fedCount = std::min(food, population());
    food -= fedCount;
    if (fedCount < population())
        record("[WARNING] Food shortage: " + std::to_string(population() - fedCount)
               + " animals could not be fed.");
    std::vector<int> order;
    for (int i = 0; i < population(); i++) order.push_back(i);
    std::shuffle(order.begin(), order.end(), randomEngine);
    std::vector<bool> fed(population(), false);
    for (int i = 0; i < fedCount; i++) fed[order[i]] = true;

    // Iterate backward to keep indices valid after removal
    for (int i = population() - 1; i >= 0; i--) {
        if (!updateHealth(*animals[i], fed[i])) {
            removeAnimal(i);
            if (!lossReason().empty()) {
                record("[GAME OVER] " + lossReason());
                return; // Stop before any later births
            }
        }
    }

    // Exclude newborns from this month's breeding loop
    int existing = population();
    int blocked = 0;
    for (int i = 0; i < existing; i++) {
        if (!animals[i]->canGiveBirth()) continue;
        if (population() >= ARK_CAPACITY) {
            blockedBirths++;
            blocked++;
            continue;
        }
        std::string species = animals[i]->getSpecies();
        bool female = randomNumber(0, 1) == 1;
        animals.push_back(createAnimal(species, female));
        births++;
        record("[BIRTH] A " + std::string(female ? "female " : "male ")
               + species + " was born.");
    }
    if (blocked > 0)
        record("[CAPACITY] " + std::to_string(blocked) + " births prevented by the limit.");
    monthlyEvent();
    if (status() == GameStatus::Won) record("[VICTORY] All six species survived 36 months.");
}

bool Ark::treatAnimal(int index) {
    if (status() != GameStatus::Playing || index < 0 || index >= population()
        || medicine == 0 || animals[index]->getHealth() == Health::Healthy) return false;
    Animal& animal = *animals[index];
    medicine--;
    record("[TREATMENT] Used one medical supply on a " + animal.getSpecies() + ".");
    changeHealth(animal, animal.getHealth() == Health::Critical ? Health::Sick : Health::Healthy);
    return true;
}

bool Ark::tradeMedicineForFood() {
    if (status() != GameStatus::Playing || medicine == 0 || food > MAX_FOOD - 10)
        return false;
    medicine--;
    food += 10;
    record("[TRADE] Exchanged one medical supply for 10 food units.");
    return true;
}

// Preserve the random sequence across saves
bool Ark::save(std::ostream& out) const {
    out << "NOAHS_ARK_V1\n" << month << ' ' << food << ' ' << medicine << ' '
        << births << ' ' << deaths << ' ' << blockedBirths << '\n';
    out << population() << '\n';
    for (const auto& animal : animals)
        out << animal->getSpecies() << ' ' << animal->isFemale() << ' '
            << animal->getAge() << ' ' << static_cast<int>(animal->getHealth()) << '\n';
    out << randomEngine << '\n' << history.size() << '\n';
    for (const std::string& entry : history) out << entry << '\n';
    out << "END\n";
    return static_cast<bool>(out);
}

// Validate a temporary ark before replacing the current game
bool Ark::load(std::istream& in) {
    Ark restored(0);
    std::string header;
    int count;
    if (!(in >> header) || header != "NOAHS_ARK_V1") return false;
    if (!(in >> restored.month >> restored.food >> restored.medicine >> restored.births
          >> restored.deaths >> restored.blockedBirths >> count)) return false;
    if (restored.month < 0 || restored.month > GOAL_MONTH || restored.food < 0
        || restored.food > MAX_FOOD || restored.medicine < 0 || restored.medicine > MAX_MEDICINE
        || count < 0 || count > ARK_CAPACITY || restored.births < 0 || restored.births > 1800
        || restored.deaths < 0 || restored.deaths > 1800 || restored.blockedBirths < 0
        || restored.blockedBirths > 1800 || 12 + restored.births - restored.deaths != count)
        return false;
    restored.animals.clear();
    for (int i = 0; i < count; i++) {
        std::string species;
        int female, age, health;
        if (!(in >> species >> female >> age >> health) || (female != 0 && female != 1)
            || age < 0 || age > restored.month || health < 0 || health > 2) return false;
        auto animal = createAnimal(species, female == 1, age, static_cast<Health>(health));
        if (!animal) return false;
        restored.animals.push_back(std::move(animal));
    }
    if (restored.month == 0) {
        if (restored.births != 0 || restored.deaths != 0 || restored.blockedBirths != 0
            || restored.countHealth(Health::Healthy) != 12) return false;
        for (const auto& species : speciesList()) {
            SpeciesCount pair = restored.countSpecies(species);
            if (pair.males != 1 || pair.females != 1) return false;
        }
    }
    int historyCount;
    if (!(in >> restored.randomEngine >> historyCount) || historyCount < 1 || historyCount > 10000)
        return false;
    std::string line;
    std::getline(in, line);
    restored.history.clear();
    for (int i = 0; i < historyCount; i++) {
        if (!std::getline(in, line) || line.empty() || line.size() > 500) return false;
        restored.history.push_back(line);
    }
    if (!(in >> line) || line != "END") return false;
    if (in >> line) return false;
    if (!in.eof() || in.bad()) return false;
    *this = std::move(restored);
    return true;
}
