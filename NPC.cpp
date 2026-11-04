#include "NPC.h"
#include <iostream>

using namespace std;

unsigned int NPC::GetDamage()
{
    return damage;
}

void NPC::SetDamage(unsigned int damage)
{
    this->damage = damage;
}

unsigned int NPC::GetHealth()
{
    return health;
}

void NPC::SetHealth(unsigned int health)
{
    this->health = health;
}

void NPC::GetInfo()
{
    cout << "имя: " << name << '\n';
    cout << "здоровье: " << health << '\n';
    cout << "урон: " << damage << '\n';
    cout << "уровень: " << lvl << '\n';
    cout << "броня: " << armor << '\n';
}

void NPC::Create()
{
}

void NPC::LvlUp()
{
    cout << name << " получил новый уровень\n";
    lvl++;
    Recalculate();
}

void NPC::Recalculate()
{
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);
}

// void TakeDamage(NPC* npc, unsigned int damage)
// {
//     npc->SetHealth(npc->GetHealth() - damage);
//     cout << npc->name << " получил урон " << damage << endl;
//     cout << "Оставшееся здоровье =" << npc->GetHealth() << endl;
// }