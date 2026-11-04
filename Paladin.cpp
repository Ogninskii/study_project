#include "Paladin.h"

#include <iostream>

using namespace std;

Paladin::Paladin()
{
    intellect = 25;
    strength = 19;
    health = 25;
    damage = 25;

    // В исходном коде создание персонажа и запрос имени
    // выполняются прямо из конструктора.
    Create();
}

void Paladin::Create()
{
    cout << "Вы создали Паладина\nЗадайте имя игрока\n";
    cin >> name;

    GetInfo();
    GetWeapon();

    if (!spells.empty())
    {
        cout << "Заклинание: " << spells[0].name << '\n';
    }
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    cout << "интеллект: " << intellect << '\n';
}

Paladin::~Paladin()
{
    cout << "Паладин отправляется к праотцам\n";
}