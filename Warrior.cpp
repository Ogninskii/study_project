#include "Warrior.h"

#include <iostream>
// #include <utility>

using namespace std;

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl)
{
    this->name = name;

    for (unsigned int i = 1; i < lvl; i++)
    {
        LvlUp();
    }
    this->lvl = lvl;
}

void Warrior::Create()
{
    cout << "Вы создали воина\nЗадайте имя игрока\n";
    cin >> name;

    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    cout << "сила: " << strength << '\n';
}

void Warrior::GetWeapon()
{
    Weapon weapon;
    weapon.name = "кулаки";
    weapon.damage = 1;
    weapons.push_back(weapon);

    cout << name << " взял в руки оружие: " << weapons[0].name << '\n';
    cout << "добавка к урону = " << weapons[0].damage << '\n';
};

void Warrior::Recalculate()
{
    damage += (1 + lvl * strength * 0.1);
    health += (1 + lvl * strength * 0.1);
    armor += (1 + lvl * strength * 0.1);
}

Warrior::~Warrior()
{
    cout << name << " Пал смертью храбрых\n";
}