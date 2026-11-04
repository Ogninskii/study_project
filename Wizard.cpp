#include "Wizard.h"

#include "NPC.h"
#include "Spell.h"

#include <iostream>

Wizard::Wizard()
{
    std::cout << "конструктор волшебника\n";

    damage = 27;
    health = 21;
    armor = 10;

    Spell spell;
    spell.name = "Вспышка";
    spells.push_back(spell);
}

void Wizard::Create()
{
    std::cout << "Вы создали волшебника\nЗадайте имя игрока\n";
    std::cin >> name;

    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Интеллект: " << intellect << '\n';
}

void Wizard::LearnSpell()
{
    Spell spell;
    spell.damage = 2;
    spell.name = "Новое заклинание";
    spells.push_back(spell);

    std::cout << name << " изучил заклинание "
              << spells[0].name << '\n';
    std::cout << "добавка к урону = "
              << spells[0].damage << '\n';
}

Wizard::~Wizard()
{
    std::cout << name << " испускает дух\n";
}