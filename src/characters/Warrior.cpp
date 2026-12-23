#include "Warrior.h"
#include <algorithm>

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

    GetWeapon();
    AddStarterWeapons();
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

 //ДЗ - добавить хаотично 5 разных видов оружия, потом отсортировать
 void Warrior::AddStarterWeapons()
{
    weapons.clear();

    weapons.push_back({ "Кулаки",       1,  WeaponQuality::Common });
    weapons.push_back({ "Кинжал",       5,  WeaponQuality::Uncommon });
    weapons.push_back({ "Топор",        12, WeaponQuality::Rare });
    weapons.push_back({ "Меч",          18, WeaponQuality::Epic });
    weapons.push_back({ "Клинок тьмы",  25, WeaponQuality::Legendary });

    cout << name << " получил набор оружия:\n";
    for (const auto& w : weapons)
        cout << "  " << w.name << " (урон " << w.damage << ")\n";

    SortWeapons();
}

void Warrior::SortWeapons()
{
    //1.сортировка по возрастанию урона/качества
    std::sort(weapons.begin(), weapons.end());
    //ДЗ - сделать свои методы для сравнения персонажей(делается внутри нпс, реализовать как мы сделали в Weapon)
    //2. наиболее лучшее оружие
    //auto best = std::max_element(weapions.begin(), weapons.end());
    //3.одинаковое оружие
    //auto result = std::find(weapions.begin(), weapons.end(), newWeapon);
    
}

void Warrior::PrintWeapons() const
{
    for (const auto& w : weapons)
    {
        cout << "  " << w.name
             << " | урон: " << w.damage
             << " | качество: " << static_cast<int>(w.quality) << '\n';
    }
}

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