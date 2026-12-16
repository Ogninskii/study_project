#include "NPC.h"
#include "GameEvents.h"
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

void NPC::SetEvents(GameEvents &events)
{
    this->events = &events;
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

// Интерфейс - программный контракт определящий операции, доступные другим компонентам программы
void NPC::LvlUp()
{
    cout << name << " повысил уровень персонажа\n";
    lvl++;
    Recalculate();

    if (events != nullptr)
        events->NotifyLvlUp(name, lvl);
}

void NPC::Recalculate()
{
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);
}

bool NPC::operator==(const NPC& other) const
{
    return this->lvl == other.lvl;
}

bool NPC::operator!=(const NPC& other) const
{
    return !(*this == other);
}

bool NPC::operator<(const NPC& other) const
{
    return this->lvl < other.lvl;
}

bool NPC::operator>(const NPC& other) const
{
    return other < *this;
}

bool NPC::operator<=(const NPC& other) const
{
    return !(other < *this);
}

bool NPC::operator>=(const NPC& other) const
{
    return !(*this < other);
}

void TakeDamage(NPC* npc, unsigned int damage)
{
    npc->SetHealth(npc->GetHealth() - damage);
    cout << npc->name << " получил урон " << damage << endl;
    cout << "Оставшееся здоровье =" << npc->GetHealth() << endl;
}
