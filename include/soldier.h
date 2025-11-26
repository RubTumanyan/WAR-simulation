#ifndef SOLDIER_H
#define SOLDIER_H

#include <string>
#include <iostream>

class Soldier {
protected:
    std::string name;
    int health;
    int attackPower;
    int defensePower;
    int morale;
    int experience;
    int level;

    // Level up the soldier and improve stats
    void levelUp();

public:
    // Constructor
    Soldier(const std::string& n, int hp = 100, int atk = 10, int def = 5);
    int getHealth() const { return health; }
    virtual ~Soldier() = default;
    void increaseAttack(int amount);
    void decreaseAttack(int amount);

    virtual int getEffectiveAttack() const;
    virtual int getEffectiveDefense() const;

    // Morale management
    void increaseMorale(int value);
    void decreaseMorale(int value);
    int getLevel() const { return level; }
    // Take damage
    virtual void defend(int damage);

    // Attack another soldier (can be overridden in derived classes)
    virtual void attack(Soldier& enemy);

    // Check if alive or fallen
    bool isAlive() const;
    bool isFallen() const;

    // Chance for critical hit
    bool checkCriticalHit() const;

    // Gain experience
    void gainExperience(int xp);

    // Get name
    std::string getName() const;
};

#endif // SOLDIER_H
