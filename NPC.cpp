#include "NPC.h"

#include <iostream>

NPC::NPC()
{
    name = "npc";
    damage = 2;
    health = 10;
    lvl = 1;
    armor = 2;
}

NPC::~NPC()
{
    std::cout << "NPC уничтожен";
}

unsigned int NPC::GetDamage() const
{
    return damage;
}

unsigned int NPC::GetHealth() const
{
    return health;
}

void NPC::SetHealth(unsigned int health)
{
    this->health = health;
}

void NPC::GetInfo() const
{
    std::cout << "имя: " << name << '\n';
    std::cout << "здоровье: " << health << '\n';
    std::cout << "урон: " << damage << '\n';
    std::cout << "уровень: " << lvl << '\n';
    std::cout << "броня: " << armor << '\n';
}

void NPC::Create()
{
}

void NPC::LvlUp()
{
    std::cout << name << " получил новый уровень\n";
    ++lvl;
    Recalculate();
}

void NPC::Recalculate()
{
    damage += static_cast<unsigned int>(1 + lvl * 0.1);
    health += static_cast<unsigned int>(1 + lvl * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * 0.1);
}