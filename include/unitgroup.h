#ifndef UNITGROUP_H
#define UNITGROUP_H
#include <vector>
#include <iostream>
#include "soldier.h"

// A group of Soldiers that can fight together
class UnitGroup {
protected:
    std::vector<Soldier*> soldiers; // Soldiers in this group

public:
    UnitGroup() = default;
    virtual ~UnitGroup();

    // Add a soldier to the group
    void addSoldier(Soldier* s);

    std::vector<Soldier*>& getSoldiers() ;
    // Attack another group
    virtual void groupAttack(UnitGroup& enemy);

    // Check if the group still has alive soldiers
    bool hasAliveSoldiers() const;

    // Print the status of the group
    void showStatus() const;
};

#endif // UNITGROUP_H
