#include "Paladin.h"

#include <iostream>

using namespace std;

Paladin::Paladin()
{
    intellect = 25;
    strength = 19;
    health = 25;
    damage = 25;
}

void Paladin::Create()
{
    cout << "Вы создали Паладина\nЗадайте имя игрока\n";
    cin >> name;

    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << endl;
    cout << "Сила: " << strength << endl;
}

Paladin::~Paladin()
{
    cout << name << " отправляется к праотцам" << endl;
}