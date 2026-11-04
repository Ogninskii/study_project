#pragma once

#include <string>

class NPC
{
protected:
    std::string name = "npc";
    unsigned int damage = 2;
    unsigned int health = 10;
    short lvl = 1;
    unsigned int armor = 2;

public:
    NPC();
    virtual ~NPC();

    unsigned int GetDamage() const;
    unsigned int GetHealth() const;
    void SetHealth(unsigned int health);

    void GetInfo() const;

    virtual void Create();

    void LvlUp();
    void Recalculate();
};