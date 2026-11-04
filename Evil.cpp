#include "Evil.h"

#include <iostream>
#include <utility>

using namespace std;

Evil::Evil()
{
    name = "Злодей";
    health = 10;
    damage = 5;
    armor = 3;
}

Evil::Evil(std::string name)
    : Evil()
{
    this->name = move(name);
}

Evil::Evil(std::string name, unsigned int damage)
    : Evil(move(name))
{
    this->damage = damage;
}

Evil::Evil(string name, unsigned int damage, unsigned int health)
    : Evil(move(name), damage)
{
    this->health = health;
}

Evil::Evil(
    string name,
    unsigned int damage,
    unsigned int health,
    unsigned int armor
)
    : Evil(std::move(name), damage, health)
{
    this->armor = armor;
}

void Evil::Create()
{
    std::cout << "Злодей: " << name << '\n';
}