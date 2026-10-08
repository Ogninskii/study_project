
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <clocale>
#include <windows.h>

using namespace std;
//ключевые понятия (принципы) ООП:
//1)наследование
//2)полиморфизм
//3)абстракция
//4)инкапсуляция (геттер и сеттер)

//public - публичный (доступен внутри класса, внутри наследника и в основном потоке программы)
//protected - защищенный (можно изменять в исходном классе и в классах наследниках)
//private - приватный (доступен только в исходном классе)
//private - НЕ НАСЛЕДУЕТСЯ
class NPC
{
protected:
    string name = "npc";
    unsigned int damage = { 2 };
    unsigned int health = { 10 };
    short lvl = { 1 };
    unsigned int armor = { 2 };

public:
    //конструктор по умолчанию
    NPC()
    {
        name = { "npc" };
        damage = 2;
        health = 10;
        lvl = 1;
        armor = 2;
    };
    virtual ~NPC() // Виртуальный деструктор нужен для корректного удаления через указатель на базовый класс.
    {
        cout << "NPC уничтожен";
    };
    unsigned int GetDagame() { return damage; };
    unsigned int GetHealth() { return health; }; //геттер
    void SetHealth(unsigned int health) { this->health = health; }; // сеттер

    void GetInfo()
    {
        cout << "имя: " << name << endl;
        cout << "здоровье: " << health << endl;
        cout << "урон: " << damage << endl;
        cout << "уровень: " << lvl << endl;
        cout << "броня: " << armor << endl;
    }
    //создать NPC нельзя, поэтому он виртуальный
    virtual void Create() {};//хотя бы 1 метод виртуальный, значит весь класс виртуальный
    void lvlUp()
    {
        cout << name << "получил новый уровень" << endl;
        lvl++;
        Recalculate();
    }
    void Recalculate() // кастомизировать для война и волшебника в зависимости от инт/силы;
    {
        damage += (1 + lvl * 0.1);
        health += (1 + lvl * 0.1);
        armor += (1 + lvl * 0.1);
    }
};

struct Weapon
{
    string name{ "Оружие" };
    unsigned int damage = 1;
};

class Warrior : virtual public NPC
{
protected:
    short strength = 21;
    vector<Weapon> weapons;
public:
    Warrior() :Warrior("Воин", 1) {}
    Warrior(string name, unsigned int lvl)
    {
        cout << "Создан воин\n";
        this->name = name; //такой способ задания поля уместен только для сеттер
        damage = 20;
        health = 30;
        armor = 15;
        this->lvl = 1;
        Weapon weapon;
        weapon.name = "кулаки";
        weapons.push_back(weapon);
        for (unsigned int i = 1; i < lvl; ++i)
        {
            lvlUp();
        }
        //this->lvl = lvl; // this - указывает на  конкретный экземпляр класса
    };
    void Create() override
    {
        cout << "Вы создали воина \nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
    };
    void GetInfo()
    {
        NPC::GetInfo();
        cout << "сила: " << strength << endl;
    };
    void GetWeapon()
    {
        cout << name << " взял в руки оружие: " << weapons[0].name << endl;
        cout << "добавка к урону = " << weapons[0].damage << endl;

    };
    virtual ~Warrior() // деструктор (вызывается сам в момент высвоения)
    {
        cout << name << "Пал смертью храбрых" << endl;
    }

};

struct Spell
{
    string name{ "spell" };
    unsigned int damage{ 1 };
};

class Wizard : virtual public NPC
{
protected:
    short intellect{ 29 };
    vector<Spell> spells;
public:
    //конструктор по умолчанию
    Wizard()
    {
        cout << "конструктор волшебника" << endl;
        damage = 27;
        health = 21;
        armor = 10;
        Spell spell;
        spell.name = "Вспышка";
        spells.push_back(spell);
    }
    void Create() override
    {
        cout << "Вы создали волшебника \nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        LearnSpell();
    };
    void GetInfo()
    {
        NPC::GetInfo();
        cout << "Интеллект: " << intellect << endl;
    };

    void LearnSpell()
    { 
        Spell spell;
        spell.damage = 2;
        spell.name = " Новое заклинание ";
        spells.push_back(spell);
        cout << name << " изучил заклинание " << spells[0].name << endl;
        cout << " добавка к урону = " << spells[0].damage << endl;
    };
    virtual ~Wizard() // Деструктор
    {
        cout << name << " испускает дух" << endl;
    }
};

class Evil : public NPC
{
public:
    Evil()
    {
        name = "Злодей";
        health = 10;
        damage = 5;
        armor = 3;
    }
    Evil(string name) : Evil() // делегирование конструктора (то есть вызовется вначале базовый)
    {
        this->name = name;
    }
    Evil(string name, unsigned int damage) : Evil(name)
    {
        this->damage = damage;
    }
    Evil(string name, unsigned int damage, unsigned int health) : Evil(name, damage)
    {
        this->health = health;
    }
    Evil(string name, unsigned int damage, unsigned int health, unsigned int armor) : Evil(name, damage, health)
    {
        this->armor = armor;
    }
    void Create()
    {
        cout << "Злодей" << name << endl;

    }
};

// множественное наследование
class Paladin : public Warrior, public Wizard
{
public:
    Paladin()
    {
        intellect = 25;
        strength = 19;
        health = 25;
        damage = 25;
        Create();
    }

    void Create() override
    {
        //реализуйте это в NPC (храните название класса в каком то поле)
        cout << "Вы создали Паладина \nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
        if (!spells.empty())
        {
            cout << "Заклинание" << spells[0].name << endl;
        }
    };
    void GetInfo()
    {
        NPC::GetInfo();
        cout << "интеллект: " << intellect << endl;
    }
    ~Paladin() // Деструктор
    {
        cout << "Паладин Отправляется к праотцам" << endl;
    }
};

//дружественные класса
class Player
{
private:
    unique_ptr<NPC> currentCharacter{ nullptr };
public:
    void Create(unique_ptr<NPC> character)
    {
        currentCharacter = move(character);
        currentCharacter->Create();
    }
    void CreateCharacter()
    {
        cout << "Выберите персонажа:\n"
            << "1 — воин\n"
            << "2 — волшебник\n"
            << "3 — паладин\n";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            Create(make_unique<Warrior>());
            break;
        case 2:
            Create(make_unique<Wizard>());
            break;
        case 3:
            Create(make_unique<Paladin>());
            break;
        default:
            cout << "Таких героев еще не было в наших краях.\nПопытай удачу позже\n";
            break;
        }
    }
    };
    
    // дружественная к NPC функция - может использовать даже private
    //void TakeDamage(NPC& npc, unsigned int damage)
    //{
    //    npc.SetHealth(npc.GetHealth() - damage);
    //    cout << "Вам нанесли урон: " << damage << endl;
    //    cout << "Оставшееся здоровье = " << npc.GetHealth() << endl;
    //}

    int main() {

        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        Warrior warrior("друг воина", 5);
        warrior.GetInfo();

        cout << "\nЗдоровье воина: " << warrior.GetHealth() << endl;

        Paladin paladin;
        paladin.GetInfo();

        Wizard wizard;
        wizard.GetInfo();

        Player player;
        player.CreateCharacter();

        //TakeDamage(player.CreateCharacter(), 2);

        //cout << "Присядь путник у костра и расскажи, кто ты: " << endl;
        //cout << "\t1 - воин\n\t2 - волшебник\n\t3 - паладин" << endl;
        //short choise = 0;
        //cin >> choise;
        //switch (choise)
        //{
        //case 1:
        //    player.Create(make_unique<Warrior>());
        //    break;
        //case 2:
        //    player.Create(make_unique<Wizard>());
        //    break;
        //case 3:
        //    player.Create(make_unique<Paladin>());
        //    break;
        //default:
        //    cout << "Таких героев еще не было в наших краях.\nПопытай удачу позже";

        //}

        // превратить злодеев в вектор (указателей, умных)
        //Evil evil1,
        //    evil2("Кабанчик"),
        //    evil3("Гнолл", 12),
        //    evil4("Гнолл Дробитель", 15, 20),
        //    evil5("Дракон", 20, 25, 30);

        //evil1.GetInfo();
        //evil2.GetInfo();
        //evil3.GetInfo();
        //evil4.GetInfo();
        //evil5.GetInfo();

        return 0;
    }