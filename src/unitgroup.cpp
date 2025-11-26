#include "../include/unitgroup.h"

// Destructor: deletes all Soldier pointers if needed
UnitGroup::~UnitGroup() {
    for (Soldier* s : soldiers) {
        delete s; // assuming UnitGroup owns the Soldier objects
    }
    soldiers.clear();
}

// Add a Soldier to the group
void UnitGroup::addSoldier(Soldier* s) {
    if (s) {
        soldiers.push_back(s);
        std::cout << s->getName() << " added to the group.\n";
    }
}

std::vector<Soldier*>& UnitGroup::getSoldiers() {
    return soldiers; // the link of vector
}

// Attack another group
void UnitGroup::groupAttack(UnitGroup& enemy) {
    std::cout << "UnitGroup attacks the enemy group!\n";
    for (Soldier* s : soldiers) {
        if (s->isAlive() && enemy.hasAliveSoldiers()) {
            // find the first alive enemy soldier
            for (Soldier* e : enemy.soldiers) {
                if (e->isAlive()) {
                    s->attack(*e); // use Soldier's attack
                    break;
                }
            }
        }
    }
}

// Check if any soldiers are alive
bool UnitGroup::hasAliveSoldiers() const {
    for (const Soldier* s : soldiers) {
        if (s->isAlive()) return true;
    }
    return false;
}

// Print status of all soldiers in the group
void UnitGroup::showStatus() const {
    std::cout << "UnitGroup status:\n";
    for (const Soldier* s : soldiers) {
        std::cout << " - " << s->getName()
                  << (s->isAlive() ? " is alive" : " has fallen")
                  << "\n";
    }
}

