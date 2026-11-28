#include "Paladin.h"
#include "Player.h"
#include "Warrior.h"
#include "Wizard.h"
#include "GameState.h"

#include <iostream>

#include <windows.h>

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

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
    GameState currentState = GameState::CharacterCreation;
   
    while (currentState != GameState::Exit)
    {
        switch (currentState)
        {
        case GameState::CharacterCreation:
        {
            player.SelectCharacter();
            player.SelectWeaponQuality();
            player.CreateCharacter();

            if (player.HasCharacter())
                currentState = GameState::MainMenu;
            else
                currentState = GameState::CharacterCreation; // пробуем ещё раз
            break;
        }

        case GameState::MainMenu:
        {
            int choice;
            cout << "\n========== Главное меню ==========\n"
                 << "1 — Сюжет\n"
                 << "2 — Характеристики\n"
                 << "3 — Выход\n"
                 << "Ваш выбор: ";

            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка: введите число.\n";
                break;   // остаёмся в MainMenu
            }

            switch (choice)
            {
            case 1: 
                currentState = GameState::Story;         
                break;
            case 2:
                currentState = GameState::CharacterInfo; 
                break;
            case 3: 
                currentState = GameState::Exit;          
                break;
            default:
                cout << "Такого пункта нет.\n";
                // currentState не меняем -> снова MainMenu
                break;
            }
            break;
        }

        case GameState::Story:
        {
            cout << "\n---------- Сюжет ----------\n"
                 << "Пропал караван с припасами. Стража отправляется на поиски.\n";
            cout << "Нажмите Enter, чтобы вернуться в меню...\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            currentState = GameState::MainMenu;
            break;
        }

        case GameState::CharacterInfo:
        {
            cout << "================ ХАРАКТЕРИСТИКИ ================" << endl;
            NPC* character = player.GetCurrentCharacter();
            if (character)
                character->GetInfo();
            else
                cout << "Персонаж не создан.\n";

            cout << "Нажмите Enter, чтобы вернуться в меню...\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            currentState = GameState::MainMenu;
            break;
        }

        case GameState::Exit:
            // сюда не попадём — условие while остановит цикл
            break;
        }
    }

    cout << "Игра завершена.\n";
    return 0;
}