#include "../include/archer.h"
#include "../include/soldier.h"
#include <iostream>
#include <cstdlib>

Archer::Archer(const std::string& n, int initialArrows)
    : Soldier(n, 80, 20 , 5), range(10), arrows(initialArrows) {}

void Archer::increaseAttack(int amount) {
    attackPower += amount;
    std::cout << name << " attack increased by " << amount
              << ", now attack is " << attackPower << "\n";
}


// function attack on taget
void Archer::attack(Soldier& target) {
    if (arrows <= 0) {
        std::cout << name << " has no arrows left and cannot attack!\n";
        return;
    }

    int dmg = getEffectiveAttack();
    bool bonus = checkCriticalHit(); //check the bonussss
    if (bonus) {
        dmg *= 2;
        std::cout << "🔥 **CRITICAL HIT!** " << name << " shoots a deadly arrow!\n";
    }

    std::cout << name << " shoots an arrow at " << target.getName()
              << " with morale (" << morale << ")! Effective damage: " << dmg << "\n";

    target.defend(dmg);
    arrows--;  // тратим стрелу

    if (bonus) increaseMorale(5); // Критический удар повышает мораль
    if (target.isFallen()) {
        int xpGained = target.getLevel() * 50;
        gainExperience(xpGained);
    }
}

void Archer::preciseShot(Soldier& enemy) {
    // ------------------An archer sacrifices morality for accuracy----------------------
    decreaseMorale(2);

    int baseDmg = getEffectiveAttack();

    // without enemy->defense
    int penetrationValue = enemy.getEffectiveDefense(); // 100 %
    std::cout << "🎯 " << name << " executes a Precise Shot, ignoring "
              << penetrationValue << " defense!\n";

    enemy.defend(baseDmg + penetrationValue);

    if (enemy.isFallen()) {
        int xpGained = enemy.getLevel() * 50;
        gainExperience(xpGained);
    }
    gainExperience(10);
}

