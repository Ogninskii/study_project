#include "Warrior.h"

#include "Spell.h"
#include "Weapon.h"
#include <iostream>
#include <utility>

Warrior::Warrior()
    : Warrior("Воин", 1)
{
}

Warrior::Warrior(std::string name, unsigned int lvl)
{
    std::cout << "Создан воин\n";

    this->name = std::move(name);
    damage = 20;
    health = 30;
    armor = 15;
    this->lvl = 1;

    Weapon weapon;
    weapon.name = "кулаки";
    weapons.push_back(weapon);

    for (unsigned int i = 1; i < lvl; ++i)
    {
        LvlUp();
    }
}

Warrior::~Warrior()
{
    std::cout << name << " Пал смертью храбрых\n";
}

void Warrior::Create()
{
    std::cout << "Вы создали воина\nЗадайте имя игрока\n";
    std::cin >> name;

    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    std::cout << "сила: " << strength << '\n';
}

void Warrior::GetWeapon()
{
    std::cout << name << " взял в руки оружие: "
              << weapons[0].name << '\n';
    std::cout << "добавка к урону = "
              << weapons[0].damage << '\n';
}