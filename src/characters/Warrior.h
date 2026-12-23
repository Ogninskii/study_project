#pragma once

#include "NPC.h"
#include "Weapon.h"

#include <string>
#include <vector>


class Warrior : virtual public NPC
{
protected:
    short strength { 21 };
    std::vector<Weapon> weapons;

public:
    Warrior();
    Warrior(std::string name, unsigned int lvl);
    ~Warrior() override;

    void Create() override; 
    void GetInfo() override;
    void GetWeapon();
    void Recalculate();
    void AddStarterWeapons();
    void PrintWeapons() const;
    void SortWeapons();
};