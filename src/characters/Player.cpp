#include "CharacterFactory.h"
#include "Player.h"

#include "Paladin.h"
#include "Warrior.h"
#include "Wizard.h"


#include <iostream>
#include <limits>
#include <memory>
#include <utility>

using namespace std;

namespace
{
    bool ReadChoice(int& choice)
    {
        if (cin >> choice)
            return true;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка: нужно ввести число.\n";
        return false;
    }

    unsigned int GetDamageBonus(WeaponQuality quality)
    {
        switch (quality)
        {
        case WeaponQuality::Common:    return 0;
        case WeaponQuality::Uncommon:  return 1;
        case WeaponQuality::Rare:      return 3;
        case WeaponQuality::Epic:      return 5;
        case WeaponQuality::Legendary: return 10;
        }

        return 0;
    }
}

void Player::Create(unique_ptr<NPC> character)
{
    currentCharacter = move(character);
    currentCharacter->Create();
}

void Player::CreatePlayerCharacter()
{
    // Если выборы не были сделаны или пользователь ввёл некорректный номер,
    // программа попросит выбрать ещё раз.
    while (!characterSelected)
    {
        cout << "Сначала выберите персонажа.\n";
        SelectCharacter();
    }

    while (!qualitySelected)
    {
        cout << "Сначала выберите качество оружия.\n";
        SelectWeaponQuality();
    }

    // Создаём персонажа через фабрику
    auto character = CreateCharacter(selectedCharacter);
    if (!character)
    {
        cout << "Не удалось создать персонажа.\n";
        return;
    }

    Create(std::move(character));

    if (currentCharacter)
    {
        unsigned int bonus = GetDamageBonus(selectedQuality);
        currentCharacter->SetDamage(currentCharacter->GetDamage() + bonus);

        cout << "Бонус к урону от качества оружия: +" << bonus << '\n';
    }
}

void Player::SelectCharacter()
{
    int choice;

    cout << "\nВыберите персонажа:\n"
         << "1 — Воин\n"
         << "2 — Маг\n"
         << "3 — Паладин\n"
         << "Ваш выбор: ";

    if (!ReadChoice(choice))
        return;

    switch (choice)
    {
    case 1:
        selectedCharacter = PlayerClass::Warrior;
        cout << "Выбран воин.\n";
        std::cout << "Воин: сражается в ближнем бою и хорошо защищён.\n";
        break;

    case 2:
        selectedCharacter = PlayerClass::Wizard;
        cout << "Выбран маг.\n";
        std::cout << "Маг: использует заклинания и наносит магический урон.\n";
        break;

    case 3:
        selectedCharacter = PlayerClass::Paladin;
        cout << "Выбран паладин.\n";
        std::cout << "Паладин: сочетает силу воина и магические способности.\n";
        break;

    default:
        cout << "Такого персонажа нет.\n";
        return;
    }

    std::cout << "Числовой индекс выбранного персонажа: "
              << static_cast<int>(selectedCharacter) << '\n';

    characterSelected = true;
}

void Player::SelectWeaponQuality()
{
    int choice;

    cout << "\nВыберите качество оружия:\n"
         << "1 — Обычное\n"
         << "2 — Необычное\n"
         << "3 — Редкое\n"
         << "4 — Эпическое\n"
         << "5 — Легендарное\n"
         << "Ваш выбор: ";

    if (!ReadChoice(choice))
        return;

    switch (choice)
    {
    case 1:
        selectedQuality = WeaponQuality::Common;
        break;
    case 2:
        selectedQuality = WeaponQuality::Uncommon;
        break;
    case 3:
        selectedQuality = WeaponQuality::Rare;
        break;
    case 4:
        selectedQuality = WeaponQuality::Epic;
        break;
    case 5:
        selectedQuality = WeaponQuality::Legendary;
        break;
    default:
        cout << "Такого качества нет.\n";
        return;
    }

    switch (selectedQuality)
    {
    case WeaponQuality::Common:
        std::cout << "Обычное оружие: без дополнительных бонусов.\n";
        break;
    case WeaponQuality::Uncommon:
        std::cout << "Необычное оружие: небольшой бонус к урону.\n";
        break;
    case WeaponQuality::Rare:
        std::cout << "Редкое оружие: заметный бонус к урону.\n";
        break;
    case WeaponQuality::Epic:
        std::cout << "Эпическое оружие: большой бонус к урону.\n";
        break;
    case WeaponQuality::Legendary:
        std::cout << "Легендарное оружие: мощный бонус и высокая ценность.\n";
        break;
    }

    qualitySelected = true;
    std::cout << "Числовой индекс качества оружия: "
              << static_cast<int>(selectedQuality) << '\n';
    cout << "Качество оружия сохранено.\n";
}