#include "Wizard.h"

#include "NPC.h"
#include "Spell.h"

#include <iostream>

using namespace std;

Wizard::Wizard()
{
    cout << "конструктор волшебника\n";
    damage = 27;
    health = 21;
    armor = 10;
}

void Wizard::Create()
{
    cout << "Вы создали волшебника\nЗадайте имя игрока\n";
    cin >> name;

    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << '\n';
}

void Wizard::LearnSpell()
{  
    Spell spell;
    spell.damage = 2;
    spell.name = "Вспышка";
    spells.push_back(spell);

    cout << name << " изучил заклинание " << spells[0].name << endl;
    cout << "добавка к урону = " << spells[0].damage << endl; 
}

void Wizard::Recalculate()
{
    damage += (1 + lvl * intellect * 0.1);
    health += (1 + lvl * intellect * 0.1);
    armor += (1 + lvl * intellect * 0.1);
}

Wizard::~Wizard()
{
    cout << name << " испускает дух\n";
}