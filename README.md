//Запуск консоли
g++ main.cpp NPC.cpp Warrior.cpp Wizard.cpp Paladin.cpp Player.cpp -o main.exe

.\main.exe

//----------------------------------------------
//Полная пересборка
Remove-Item -Recurse -Force .\build        # удалить старую сборку
cmake -B build -S . -G "MinGW Makefiles"   # настроить проект заново
cmake --build build                         # собрать


// Запуск после правки
cmake --build build
.\build\study.exe