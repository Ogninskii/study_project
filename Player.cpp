#include "Player.h"

#include "Paladin.h"
#include "Warrior.h"
#include "Wizard.h"

#include <iostream>
#include <memory>
#include <utility>

using namespace std;

void Player::Create(unique_ptr<NPC> character)
{
    currentCharacter = move(character);
    currentCharacter->Create();
}

void Player::CreateCharacter()
{
    std::cout << "Выберите персонажа:\n"
              << "1 — воин\n"
              << "2 — волшебник\n"
              << "3 — паладин\n";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        Create(std::make_unique<Warrior>());
        break;

    case 2:
        Create(std::make_unique<Wizard>());
        break;

    case 3:
        Create(std::make_unique<Paladin>());
        break;

    default:
        std::cout << "Таких героев еще не было в наших краях.\n"
                     "Попытай удачу позже\n";
        break;
    }
}