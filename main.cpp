#include "Paladin.h"
#include "Player.h"
#include "Warrior.h"
#include "Wizard.h"

#include <iostream>

#include <windows.h>

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Warrior warrior("друг воина", 5);
    // warrior.GetInfo();

    // cout << "\nЗдоровье воина: "
    //           << warrior.GetHealth() << '\n';

    // Paladin paladin;
    // paladin.GetInfo();

    // Wizard wizard;
    // wizard.GetInfo();

    Player player;

    player.SelectCharacter();
    player.SelectWeaponQuality();

    player.CreateCharacter();

    return 0;
}