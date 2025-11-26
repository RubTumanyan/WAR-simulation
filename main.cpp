#include <iostream>
#include <cstdlib>
#include <ctime>

#include "include/soldier.h"
#include "include/archer.h"
#include "include/swordsman.h"
#include "include/unitgroup.h"
#include "include/army.h"
#include "include/building.h"
#include "include/location.h"
#include "include/weather.h"
#include "include/war.h"

int main() {
    srand(static_cast<unsigned>(time(nullptr))); // Random seed

    // ===== Create Soldiers =====
    Soldier* s1 = new Swordsman("Arthur");
    Soldier* s2 = new Swordsman("Lancelot");
    Soldier* a1 = new Archer("Robin");
    Soldier* a2 = new Archer("Marian");

    // ===== Create Unit Groups =====
    UnitGroup* group1 = new UnitGroup();
    group1->addSoldier(s1);
    group1->addSoldier(a1);

    UnitGroup* group2 = new UnitGroup();
    group2->addSoldier(s2);
    group2->addSoldier(a2);

    // ===== Create Armies =====
    Army* army1 = new Army("Kingdom of North");
    army1->addGroup(group1);

    Army* army2 = new Army("Empire of South");
    army2->addGroup(group2);

    // ===== Create Buildings =====
    Tower* tower = new Tower("North Watch Tower", 100, 10);
    Barracks* barracks = new Barracks("North Barracks", 150, 2);
    barracks->addSoldier(s1);
    barracks->addSoldier(a1);
    Forge* forge = new Forge("Blacksmith Forge", 120, 3);
    forge->addNearbyUnit(s1);
    forge->addNearbyUnit(a1);

    // ===== Create Location =====
    Location battlefield("Green Field");
    battlefield.assignBuilding(tower); // assign one building to location
    battlefield.addBuilding(barracks);
    battlefield.addBuilding(forge);

    // ===== Create Weather =====
    Sunny* sunny = new Sunny();
    Rainy* rainy = new Rainy();
    Storm* storm = new Storm();

    // ===== Create War =====
    War war(&battlefield, sunny);
    war.addArmy(army1);
    war.addArmy(army2);

    // ===== Print Status =====
    std::cout << "🌍 Battle is about to begin at " << battlefield.getName() << " under " 
              << sunny->getType() << " weather!\n\n";

    // Apply weather effects
    for (UnitGroup* g : army1->getGroups()) {
        sunny->applyEffect(g->getSoldiers());
    }
    for (UnitGroup* g : army2->getGroups()) {
        sunny->applyEffect(g->getSoldiers());
    }

    sunny->playAmbientSound();
    std::cout << "\n";

    // ===== Buildings defend =====
    std::cout << "🏰 Buildings taking action:\n";
    for (Building* b : battlefield.getBuildings()) {
        // if Tower, target a random enemy soldier
        if (Tower* t = dynamic_cast<Tower*>(b)) {
            std::vector<Soldier*> enemies = army2->getGroups()[0]->getSoldiers();
            t->defend(enemies[ rand() % enemies.size() ]);
        } else {
            b->defend();
        }
    }
    std::cout << "\n";

    // ===== Start battle =====
    std::cout << "⚔️ Battle Start!\n\n";
    war.startBattle();

    // ===== Clean Up =====
    delete s1; delete s2; delete a1; delete a2;
    delete group1; delete group2;
    delete army1; delete army2;
    delete tower; delete barracks; delete forge;
    delete sunny; delete rainy; delete storm;

    return 0;
}
