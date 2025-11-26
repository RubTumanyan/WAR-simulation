#ifndef WAR_GAME_ARMY_H
#define WAR_GAME_ARMY_H

#include <vector>
#include <string>
#include <iostream>
#include "unitgroup.h"

class Army {
protected:
    std::vector<UnitGroup*> groups; // Groups in this army
    std::string general;            // Name of the general
    int morale;                      // Army morale

public:

    Army(const std::string& gen, int m = 50);
    ~Army(); // destructor to delete owned UnitGroups
    void addGroup(UnitGroup* g); // Add a group to the army

    const std::vector<UnitGroup*>& getGroups() const;


    void armyAttack(Army& enemy);  // Attack another army
    bool hasAliveUnits() const;    // Check if army still has alive soldiers
    void showArmyStatus() const;   // Display all groups' status
};

#endif // WAR_GAME_ARMY_H
