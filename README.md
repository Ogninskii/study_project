//Запуск консоли
g++ main.cpp NPC.cpp Warrior.cpp Wizard.cpp Paladin.cpp Player.cpp -o main.exe

.\main.exe

//----------------------------------------------

//Сборка
cmake -B build

//Пересборка
cmake --build build

//Запуск GUI
cd .\build
.\study.exe