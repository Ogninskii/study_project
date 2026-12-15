#pragma once

#include "GameEnums.h"

#include <string>

struct Weapon
{
    std::string name{"Оружие"};
    unsigned int damage{ 1 };
    WeaponQuality  quality{ WeaponQuality::Common };
    //реализуем сравнение обычным методом
    //bool isEqual(const Weapon& other) const;
    //cout << axe.isEqual(sword) << endl;

    //реализация через классический оператор сравнения
    bool operator== (const Weapon& other) const
    {
        return this->name == other.name
            && this->damage == other.damage
            && this->quality == other.quality; 
    };
    bool operator!= (const Weapon& other) const
    {
        return !(*this == other);
    };
    bool operator<(const Weapon& other) const
    {
        if(this->damage != other.damage)
            return this->damage < other.damage;
        return this->quality < other.quality;

    }
    bool operator>(const Weapon& other) const
    {
        return this->damage < other.damage;
    }
    bool operator<= (const Weapon& other) const
    {
        return  !(other < *this);
    }
    bool operator>= (const Weapon& other) const
    {
        return  !(other < *this);
    }
    //cout << (axe == sword) << endl;
};
