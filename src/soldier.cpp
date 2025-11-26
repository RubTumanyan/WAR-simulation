#include "../include/soldier.h"
#include <iostream>
#include <cstdlib>
#include <string>


Soldier::Soldier(const std::string& n, int hp , int atk , int def)
    : name(n), health(hp), attackPower(atk), defensePower(def), morale(50), experience(0), level(1) {}

void Soldier::levelUp() {
    level++;
    attackPower += 2;
    defensePower += 1;
    health += 10;
    experience = 0;

    std::cout << "🎉 " << name << " reached Level " << level << "! Stats increased!\n";
}

int Soldier::getEffectiveAttack() const {
    return attackPower + morale / 5;
}


std::string Soldier::getName() const { return name; }

// Defense with morale
int Soldier::getEffectiveDefense() const{
    return defensePower + morale / 10;
}
void Soldier::increaseAttack(int amount) { attackPower += amount; }
void Soldier::decreaseAttack(int amount) { attackPower -= amount; }
// Morale control
void Soldier::increaseMorale(int value) {
    morale += value;
    std::cout << name << " morale increased to ->" << morale << "\n";
}

void Soldier::decreaseMorale(int value) {
    morale -= value;
    if (morale < 0) morale = 0;
    std::cout << name << " morale decreased to " << morale << "\n";
}

// FUNCTION::Real damage = defense - AttackPower(enemy)
void Soldier::defend(int damage) {
    int defense = getEffectiveDefense();
    int actualDamage = damage - defense;
    if (actualDamage < 0) actualDamage = 0;

    health -= actualDamage;
    if (health < 0) health = 0;
    if (health == 0) {
        std::cout << "💀 " << name << " has fallen in battle!\n";
    }else {
        std::cout << name
                  << " defends with morale (" << morale << ")! "
                  << "Effective defense: " << defense
                  << ", took damage: " << actualDamage
                  << ", health: " << health << "\n";
    }
}

bool Soldier::isAlive() const {
    return health > 0;
}

bool Soldier::isFallen() const {
    return health <= 0;
}

bool Soldier::checkCriticalHit() const {
    // we write a chance for X2 attack
    int chance = 10 + morale / 10;

    return (rand() % 100) < chance;
}

// Attack another soldier
void Soldier::attack(Soldier& enemy) {
    int dmg = getEffectiveAttack();
    bool bonus = checkCriticalHit(); // check for bonus
    if (bonus) {
        dmg *= 2; // X2
        std::cout << "🔥 **КРИТИЧЕСКИЙ УДАР!** " << name << " наносит двойной урон!\n";
    }

    std::cout << name << " attacks with morale (" << morale
              << ")! Effective attack: " << dmg << "\n";

    enemy.defend(dmg);
    if (bonus) {
        increaseMorale(5);
    }
    if (enemy.isFallen()) {
        int xpGained = enemy.level * 50; // XP for experience
        gainExperience(xpGained);
    }
}

void Soldier::gainExperience(int xp) {
    experience += xp;
    std::cout << name << " gained " << xp << " XP.\n";

    if (experience >= level * 100) {
        levelUp();
    }
}

