/*
CIS 142 Programming Assignment #10 - Noah's Ark
Francisco Cisneros
12/11/2026
Animal.h - Animal hierarchy and shared attributes.
*/
#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include <memory>

enum class Health { Healthy, Sick, Critical };

class Animal {
private:
    std::string species;
    bool female;
    int age;
    Health health;

public:
    Animal(const std::string& name, bool isFemale, int months = 0,
           Health state = Health::Healthy);
    virtual ~Animal() = default;

    std::string getSpecies() const;
    bool isFemale() const;
    int getAge() const;
    Health getHealth() const;
    void setHealth(Health state);
    void ageOneMonth();
    bool canGiveBirth() const;
    std::string description() const;
    virtual int reproductionInterval() const = 0;
};

class Mammal : public Animal {
public:
    Mammal(const std::string& name, bool female, int age, Health health);
    int reproductionInterval() const override;
};

class Bird : public Animal {
public:
    Bird(const std::string& name, bool female, int age, Health health);
    int reproductionInterval() const override;
};

class Fish : public Animal {
public:
    Fish(const std::string& name, bool female, int age, Health health);
    int reproductionInterval() const override;
};

std::string healthName(Health health);
std::unique_ptr<Animal> createAnimal(const std::string& species, bool female,
                                     int age = 0, Health health = Health::Healthy);

#endif
