#include <iostream> // i - in ввод/ o - out вывод/ stream - поток
#include <string>
#include <random>
using namespace std; // пространство имён чтобы не писать std::

int main()
{
     setlocale(LC_ALL, "ru-RU.utf-8");
     const int maxHeroHP = 100; // const апрещает менять это значение после его задания
     const int swordDamage = 10;
     const int guarDamage = 11;
     const int pontionHealing = 18;
     const int maxMana = 30;
     int heroHP = maxHeroHP; // Задаём изменяемое здоровье по умолчанию макимум
     int mana = maxMana;
     int guardHP = 50;
     int pontions = 2;
     
     srand((static_cast<unsigned int>(time(nullptr))));
     // guardHP -= swordDamage;
     //
     // cout << "Hero:" << heroHP << "\n";
     // cout << "Guard after punch:" << guardHP << "\n";
     // cout << "Pontions:" << pontions << "\n";
     //
     
     // cout << "Write 1 for punch or 0 for leave: ";
     //
     // if (action == "1")
     // {
     //      guardHP -= swordDamage;
     //      cout << "You punch" <<  "\n";
     // }else if (action == "0")
     // {
     //      cout << "You leave" <<  "\n";
     //      return 0;
     // }else
     // {
     //      cout << "Unknow command" << action << "\n";
     // }
     //
     for (int strike = 1; strike <= 3; strike++)
     {
          cout << "Strike:" << strike << "\n";
     }
     
     while (heroHP > 0 && guardHP > 0)
    {
        cout << "\n Hero:" << heroHP << "/" << maxHeroHP << "Hp"
            << "| Guard:" << guardHP << "HP"
            << "| Potion:" << pontions
            << "| Mana:" << mana << "/" << maxMana << "\n";

        cout << "1 - Punch, 2 - drink potion, 3 - block, 4 - fireball, 0 - go home\n";
        cout << "Your turn: ";

        string action;
        cin >> action;

        int block = 0;

        if (action == "1")
        {
            guardHP -= swordDamage;
            cout << "Your punch " << swordDamage << " damage\n";
            cout << "Hp guard: " << guardHP << "\n";
        }
        else if (action == "2")
        {
            if (pontions == 0)
            {
                cout << "Potion left 0\n";
                continue; // Заканчивает условие if и перейдёт к выбору
            }

            if (heroHP == maxHeroHP)
            {
                cout << "Hp already full\n";
                continue;
            }

            heroHP += pontionHealing;

            if (heroHP > maxHeroHP)
            {
                heroHP = maxHeroHP;
            }

            --pontions;

            cout << "You drink potion. Now your HP: "
                << heroHP << "/" << maxHeroHP << "\n";
        }
        else if (action == "3")
        {
            block = 1;
            cout << "You are trying to block the attack!\n";
        }
        else if (action == "4")
        {
            if (mana < 15)
            {
                cout << "Not enough mana!\n";
                continue;
            }

            mana -= 15;

            int fireballDamage = 5 + rand() % 11;

            guardHP -= fireballDamage;

            cout << "You cast a fireball!\n";
            cout << "Fireball damage: " << fireballDamage << "\n";
            cout << "Mana left: " << mana << "/" << maxMana << "\n";
            cout << "Hp guard: " << guardHP << "\n";
        }
        else if (action == "0")
        {
            cout << "You leave\n";
            return 0;
        }
        else
        {
            cout << "Invalid command\n";
            continue;
        }

        if (guardHP > 0)
        {
            if (block == 1 && rand() % 2 == 0)
            {
                cout << "You blocked the guard attack!\n";
            }
            else
            {
                heroHP -= guarDamage;

                if (heroHP < 0)
                {
                    heroHP = 0;
                }

                cout << "Guard punch, left Hp: "
                    << heroHP << "/" << maxHeroHP << "\n";
            }
        }
    }

    if (guardHP <= 0)
    {
        cout << "\nYou win!";
    }
    else
    {
        cout << "\nYou lose!";
    }

    return 0;
}
