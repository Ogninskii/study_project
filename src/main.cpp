#include "Paladin.h"
#include "Player.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Weapon.h"
#include "GameState.h"
#include "CharacterFactory.h"
#include "GameEvents.h"
#include "GameLog.h"
#include "GameStatistics.h"

#include <iostream>
#include <windows.h>

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

using namespace std;

//реализуем сравнение обычным методом
//bool isEqual(const Weapon& other) const;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Weapon axe, sword;
    axe.damage = 25;
    sword.damage = 25;
    axe.quality = WeaponQuality::Common; sword.quality = WeaponQuality::Common;
    axe.name = "Топор"; sword.name = "Меч";
    if (axe != sword)
        cout << "Разное оружие" << endl;
    else 
        cout << "Оружие одинаковое" << endl;

    if(axe <= sword)
        cout << "меч лучше топора" << endl;
    else
        cout << "топор лучше меча" << endl;


    Player player;
    GameState currentState = GameState::MainMenu;

    GameLog Log;
    GameEvents events;
    GameStatistics stats;

    events.Subscribe(Log);
    events.Subscribe(stats);
    
   
    int selectedClass = 0;
    const char* classes[] = { "Warrior","Wizard", "Paladin" };

    const PlayerClass classValue[] = {
        PlayerClass::Warrior, 
        PlayerClass::Wizard, 
        PlayerClass::Paladin
    };

    sf::RenderWindow window(
        sf::VideoMode({ 1000,700 }), "study");
    window.setFramerateLimit(60);
    
    if (!ImGui::SFML::Init(window))
    {
        return 1;
    }

    sf::Clock clock;

    while (window.isOpen() && currentState != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
            {
                currentState = GameState::Exit;
                window.close();
                break;
            }
        }

        if (currentState == GameState::Exit)
        {
            break;
        }

        ImGui::SFML::Update(window, clock.restart());

      
        switch (currentState)
        {
        case GameState::MainMenu:
        {
            ImGui::Begin("Main Menu");
            ImGui::Text("study");
            ImGui::Separator();

            if (ImGui::Button("Create chatacter"))
            {
                currentState = GameState::CharacterCreation;
            }
            if (ImGui::Button("Story"))
            {
                currentState = GameState::Story;
            }
            if (ImGui::Button("Charecter Info"))
            {
                currentState = GameState::CharacterInfo;
            }
            if (ImGui::Button("Exit"))
            {
                currentState = GameState::Exit;
            }
        
            ImGui::End();          // ← обязательно закрыть окно
            break;                 // ← без break проваливаемся дальше
        }


        case GameState::CharacterCreation:
        {
            ImGui::Begin("Character creation");
            ImGui::Combo("Class", &selectedClass, classes, 3);
            if (ImGui::Button("Create"))
            {
                auto newHero = ::CreateCharacter(classValue[selectedClass]);
                if (newHero)
                {
                    player.Create(std::move(newHero));

                    if (player.HasCharacter())
                        player.GetCurrentCharacter()->SetEvents(events);

                    currentState = GameState::MainMenu;
                }
            }

            ImGui::SameLine();

            // === ДЗ: возврат в главное меню без создания персонажа ===
            if (ImGui::Button("Back"))
                currentState = GameState::MainMenu;

            ImGui::End();
            break;
        }

        case GameState::Story:
        {
            ImGui::Begin("Story");
            ImGui::TextWrapped(
                "Пропал караван с припасами. Стража отправляется на поиски.");
            if (ImGui::Button("Back to menu"))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }

        case GameState::CharacterInfo:
        {
            ImGui::Begin("Character Info");
            if (player.HasCharacter())
            {
                NPC* ch = player.GetCurrentCharacter();
                ImGui::Text("Name: %s", ch->GetName().c_str());
                ImGui::Text("Level: %d", static_cast<int>(ch->GetLvl()));
                ImGui::Text("Health: %u", ch->GetHealth());
                ImGui::Text("Damage: %u", ch->GetDamage());
                ImGui::Separator();

                if (ImGui::Button("Level Up"))
                    ch->LvlUp();

                if (ImGui::Button("Show Statistics"))
                    stats.Show();

                if (ImGui::Button("Print Info to Console"))
                ch->GetInfo();   // ← выводит в cout, не в окно ImGui
            }
            else
            {
                ImGui::Text("Персонаж не создан.");
            }
            if (ImGui::Button("Back to menu"))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }

        case GameState::Exit:
            break;
        }

        
        // ImGui::Begin("Test");
        // ImGui::Text("Game is running");
        // ImGui::End();

        window.clear(sf::Color(30, 30, 40));
        ImGui::SFML::Render(window);
        window.display();
    }


    ImGui::SFML::Shutdown();
    return 0;
}


    // while (currentState != GameState::Exit)
    // {
    //     switch (currentState)
    //     {
    //     case GameState::CharacterCreation:
    //     {
    //         player.SelectCharacter();
    //         player.SelectWeaponQuality();
    //         player.CreatePlayerCharacter();

    //         if (player.HasCharacter())
    //             currentState = GameState::MainMenu;
    //         else
    //             currentState = GameState::CharacterCreation; // пробуем ещё раз
    //         break;
    //     }

    //     case GameState::MainMenu:
    //     {
    //         int choice;
    //         cout << "\n========== Главное меню ==========\n"
    //              << "1 — Сюжет\n"
    //              << "2 — Характеристики\n"
    //              << "3 — Выход\n"
    //              << "Ваш выбор: ";

    //         if (!(cin >> choice))
    //         {
    //             cin.clear();
    //             cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //             cout << "Ошибка: введите число.\n";
    //             break;   // остаёмся в MainMenu
    //         }

    //         switch (choice)
    //         {
    //         case 1: 
    //             currentState = GameState::Story;         
    //             break;
    //         case 2:
    //             currentState = GameState::CharacterInfo; 
    //             break;
    //         case 3: 
    //             currentState = GameState::Exit;          
    //             break;
    //         default:
    //             cout << "Такого пункта нет.\n";
    //             // currentState не меняем -> снова MainMenu
    //             break;
    //         }
    //         break;
    //     }

    //     case GameState::Story:
    //     {
    //         cout << "\n---------- Сюжет ----------\n"
    //              << "Пропал караван с припасами. Стража отправляется на поиски.\n";
    //         cout << "Нажмите Enter, чтобы вернуться в меню...\n";
    //         cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //         cin.get();
    //         currentState = GameState::MainMenu;
    //         break;
    //     }

    //     case GameState::CharacterInfo:
    //     {
    //         cout << "================ ХАРАКТЕРИСТИКИ ================" << endl;
    //         NPC* character = player.GetCurrentCharacter();
    //         if (character)
    //             character->GetInfo();
    //         else
    //             cout << "Персонаж не создан.\n";

    //         cout << "Нажмите Enter, чтобы вернуться в меню...\n";
    //         cin.ignore(numeric_limits<streamsize>::max(), '\n');
    //         cin.get();
    //         currentState = GameState::MainMenu;
    //         break;
    //     }

    //     case GameState::Exit:
    //         // сюда не попадём — условие while остановит цикл
    //         break;
    //     }
    // }

    // cout << "Игра завершена.\n";
    // return 0;
// }