#include "../include/army.h"

Army::Army(const std::string& gen, int m)
    : general(gen), morale(m) {}

// Destructor: delete all UnitGroups if Army owns them
Army::~Army() {
    for (UnitGroup* g : groups) {
        delete g;
    }
    groups.clear();
}

const std::vector<UnitGroup*>& Army::getGroups() const {
    return groups; //
}
// Add a group to the army
void Army::addGroup(UnitGroup* g) {
    if (g) {
        groups.push_back(g);
        std::cout << "A new group has been added to General " << general << "'s army.\n";
    }
}

// Army attacks another army
void Army::armyAttack(Army& enemy) {
    std::cout << "Army of General " << general << " attacks!\n";
    for (UnitGroup* g : groups) {
        if (g->hasAliveSoldiers() && enemy.hasAliveUnits()) {
            // attack enemy army
            // we attack first alive group
            for (UnitGroup* eg : enemy.groups) {
                if (eg->hasAliveSoldiers()) {
                    g->groupAttack(*eg);
                    break;
                }
            }
        }
    }
}

// Check if any group in army still has alive soldiers
bool Army::hasAliveUnits() const {
    for (const UnitGroup* g : groups) {
        if (g->hasAliveSoldiers()) return true;
    }
    return false;
}

// Show status of all groups
void Army::showArmyStatus() const {
    std::cout << "Status of General " << general << "'s army:\n";
    for (const UnitGroup* g : groups) {
        g->showStatus();
    }
}
