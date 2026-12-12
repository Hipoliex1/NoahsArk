/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Animal.cpp - Animal behavior and species creation.
*/
#include "Animal.h"
#include <sstream>

Animal::Animal(const std::string& name, bool isFemale, int months, Health state)
    : species(name), female(isFemale), age(months), health(state) {}

std::string Animal::getSpecies() const { return species; }
bool Animal::isFemale() const { return female; }
int Animal::getAge() const { return age; }
Health Animal::getHealth() const { return health; }
void Animal::setHealth(Health state) { health = state; }
void Animal::ageOneMonth() { age++; }

// Use the interval defined by the animal category
bool Animal::canGiveBirth() const {
    return female && age > 0 && age % reproductionInterval() == 0;
}

std::string Animal::description() const {
    std::ostringstream out;
    out << "I am a " << (female ? "female " : "male ") << species
        << ", " << age << (age == 1 ? " month old | Health: " : " months old | Health: ") << healthName(health);
    return out.str();
}

Mammal::Mammal(const std::string& name, bool female, int age, Health health)
    : Animal(name, female, age, health) {}
int Mammal::reproductionInterval() const { return 12; }

Bird::Bird(const std::string& name, bool female, int age, Health health)
    : Animal(name, female, age, health) {}
int Bird::reproductionInterval() const { return 9; }

Fish::Fish(const std::string& name, bool female, int age, Health health)
    : Animal(name, female, age, health) {}
int Fish::reproductionInterval() const { return 6; }

std::string healthName(Health health) {
    switch (health) {
        case Health::Healthy: return "Healthy";
        case Health::Sick: return "Sick";
        case Health::Critical: return "Critical";
    }
    return "Unknown";
}

// Create the subclass that matches the species
std::unique_ptr<Animal> createAnimal(const std::string& species, bool female,
                                     int age, Health health) {
    if (species == "cat" || species == "dog")
        return std::unique_ptr<Animal>(new Mammal(species, female, age, health));
    if (species == "eagle" || species == "parakeet")
        return std::unique_ptr<Animal>(new Bird(species, female, age, health));
    if (species == "goldfish" || species == "shark")
        return std::unique_ptr<Animal>(new Fish(species, female, age, health));
    return nullptr;
}
