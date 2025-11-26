#include "../include/swordsman.h"
#include <iostream>
#include <cstdlib> // for rand()

// base stats for a Swordsman
Swordsman::Swordsman(const std::string& n)
    : Soldier(n, 130, 30, 5) {} // Higher health than base Soldier

// Standard attack
void Swordsman::attack(Soldier& target) {
    int dmg = getEffectiveAttack();
    bool bonus = checkCriticalHit(); // check the bonus

    if (bonus) {
        dmg *= 2; // double damage
        std::cout << "🔥 **CRITICAL STRIKE!** " << name << " deals double damage!\n";
    }

    std::cout << name << " attacks " << target.getName()
              << " with morale (" << morale << ")! Effective damage: " << dmg << "\n";

    target.defend(dmg);

    if (bonus) increaseMorale(5);
    if (target.isFallen()) gainExperience(target.getLevel() * 50); // gain XP if target dies
}

// Special attack: consumes morale for extra damage
void Swordsman::specialAttack(Soldier& target) {
    if (morale < 10) {
        std::cout << name << " does not have enough morale for a Special Attack!\n";
        return;
    }

    int dmg = getEffectiveAttack() + morale; // extra damage based on morale
    morale -= 10; // reduce morale

    std::cout << "⚡ " << name << " performs a SPECIAL ATTACK on "
              << target.getName() << "! Damage: " << dmg
              << ", remaining morale: " << morale << "\n";

    target.defend(dmg); // target defends
    if (target.isFallen()) gainExperience(target.getLevel() * 50); // XP gain
}

// Heal self: restores some health based on morale
void Swordsman::healSelf() {
    if (morale < 10) {
        std::cout << name << " does not have enough morale for a Special Attack!\n";
        return;
    }
    int healAmount = 10 + morale / 2;
    health += healAmount;
    std::cout << name << " heals " << healAmount
              << " health! Current health: " << health << "\n";
    morale -= 10;
}

// Taunt enemy: lowers enemy morale
void Swordsman::taunt(Soldier& target) {
    int moraleDamage = 5 + level; // taunt power scales with level
    target.decreaseMorale(moraleDamage);

    std::cout << name << " taunts " << target.getName()
              << "! Enemy morale decreased by " << moraleDamage << "\n";
}
