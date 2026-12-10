#pragma once

#include <string>

class NPC
{
protected:
    std::string name = "npc";
    unsigned int damage{ 2 };
    unsigned int health{ 10 };
    short lvl{ 1 };
    unsigned int armor{ 2 };

public:
    bool isEnemy = true;

    virtual ~NPC() = default;

    unsigned int GetDamage();
    void SetDamage(unsigned int damage);
    unsigned int GetHealth();
    void SetHealth(unsigned int health);

    virtual void GetInfo();
    virtual void Create();
    void LvlUp();
    void Recalculate();

    //Сравнение персонажей (по образцу Weapon) 
    bool isEqual(const NPC& other) const;

    bool operator==(const NPC& other) const;
    bool operator!=(const NPC& other) const;
    bool operator<(const NPC& other) const;
    bool operator>(const NPC& other) const;
    bool operator<=(const NPC& other) const;
    bool operator>=(const NPC& other) const;

    friend void TakeDamage(NPC* npc, unsigned int damage);
};

void TakeDamage(NPC* npc, unsigned int damage);