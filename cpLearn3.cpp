#include <iostream>
#include <string>
#include <random>

using namespace std;

int Random(int max)
{
    return rand() % max;
}

int CalculateDamage(int baseDamage, int armor)
{
    if (armor < 0)
    {
        armor = 0;
    }

    int damage = baseDamage - armor;

    if (damage < 0)
    {
        return 0;
    }

    return damage;
}

int CalculateHeal(int currentHp, int maxHp, int healing)
{
    const int healedHp = currentHp + healing;

    if (healedHp > maxHp)
    {
        return maxHp;
    }

    return healedHp;
}

int HealthAfterHit(int currentHp, int damage)
{
    const int remainingHp = currentHp - damage;

    if (remainingHp < 0)
    {
        return 0;
    }

    return remainingHp;
}

void PrintCombatResult(int guardHp, int heroHp, int turns)
{
    cout << "Count turns: " << turns << "\n";

    if (guardHp <= 0)
    {
        cout << "\n WIN! Gate is open\nYour HP:" << heroHp << "\n";
    }
    else
    {
        cout << "\nYou lose\n";
    }
}

int main()
{
    srand((static_cast<unsigned int>(time(nullptr))));

    const int maxHeroHP = 100;
    const int swordDamage = 10;
    const int guarDamage = 11;
    const int pontionHealing = 18;
    const int maxMana = 30;

    int heroHP = maxHeroHP;
    int guardHP = 50;
    int pontions = 2;
    int mana = maxMana;
    int turns = 0;

    while (heroHP > 0 && guardHP > 0)
    {
        cout << "\nHero: " << heroHP << "/" << maxHeroHP
            << " HP | Guard: " << guardHP
            << " HP | Potions: " << pontions
            << " | Mana: " << mana << "/" << maxMana << "\n";

        cout << "1 - Punch\n";
        cout << "2 - Drink potion\n";
        cout << "3 - Block\n";
        cout << "4 - Fireball\n";
        cout << "0 - Go home\n";

        cout << "Your turn: ";

        string action;
        cin >> action;

        int armor = 0;

        if (action == "1")
        {
            guardHP -= swordDamage;

            cout << "Your punch: " << swordDamage << " damage\n";
        }
        else if (action == "2")
        {
            if (pontions == 0)
            {
                cout << "Potion left 0\n";
                continue;
            }

            if (heroHP == maxHeroHP)
            {
                cout << "HP already full\n";
                continue;
            }

            heroHP = CalculateHeal(heroHP, maxHeroHP, pontionHealing);

            --pontions;

            cout << "You drink potion. HP: "
                << heroHP << "/" << maxHeroHP << "\n";
        }
        else if (action == "3")
        {
            if (Random(2) == 0)
            {
                armor = Random(15) + 1;

                cout << "Block successful!\n";
                cout << "Blocked damage: " << armor << "\n";
            }
            else
            {
                cout << "Block failed!\n";
            }
        }
        else if (action == "4")
        {
            if (mana < 15)
            {
                cout << "Not enough mana!\n";
                continue;
            }

            mana -= 15;

            int fireballDamage = Random(11) + 5;

            guardHP -= fireballDamage;

            cout << "You cast fireball!\n";
            cout << "Fireball damage: " << fireballDamage << "\n";
            cout << "Mana left: " << mana << "/" << maxMana << "\n";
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

        turns++;

        if (guardHP > 0)
        {
            int damage = CalculateDamage(guarDamage, armor);

            heroHP = HealthAfterHit(heroHP, damage);

            cout << "Guard damage: " << damage << "\n";
            cout << "Your HP: " << heroHP << "/" << maxHeroHP << "\n";
        }
    }

    PrintCombatResult(guardHP, heroHP, turns);

    return 0;
}