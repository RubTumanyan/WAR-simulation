#ifndef SWORDSMAN_H
#define SWORDSMAN_H

#include "soldier.h"

// Swordsman is a melee fighter
class Swordsman : public Soldier {
public:
    Swordsman(const std::string& n);

    // Standard attack
    void attack(Soldier& target) override;

    // Special attack
    void specialAttack(Soldier& target);

    // Heal self
    void healSelf();

    // Taunt enemy to lower their morale
    void taunt(Soldier& target);
};

#endif // SWORDSMAN_H
