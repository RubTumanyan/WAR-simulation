#include "../include/war.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

War::War(Location* loc, Weather* w) : location(loc), weather(w) {
    std::srand(static_cast<unsigned>(std::time(nullptr))); // Seed for randomness
}

// Add an army to the war
void War::addArmy(Army* army) {
    armies.push_back(army);
}

// Start the battle
void War::startBattle() {
    if (!location || !weather || armies.size() < 2) {
        std::cout << "Cannot start battle. Check location, weather, and armies.\n";
        return;
    }

    std::cout << "⚔️ Battle starts at " << location->getName()
              << " under " << weather->getType() << " weather!\n";

    // Apply weather effects on all armies
    for (Army* army : armies) {
        for (UnitGroup* group : army->getGroups()) {
            std::vector<Soldier*> units = group->getSoldiers(); // Assuming getter
            weather->applyEffect(units);
        }
    }

    // Simple battle loop (turn-based)
    int turn = 0;
    while (armies[0]->hasAliveUnits() && armies[1]->hasAliveUnits()) {
        std::cout << "\n--- Turn " << ++turn << " ---\n";

        armies[0]->armyAttack(*armies[1]);
        if (!armies[1]->hasAliveUnits()) break;

        armies[1]->armyAttack(*armies[0]);
    }

    // Battle result
    if (armies[0]->hasAliveUnits())
        std::cout << "🏆 Army 1 wins the battle!\n";
    else
        std::cout << "🏆 Army 2 wins the battle!\n";
}
