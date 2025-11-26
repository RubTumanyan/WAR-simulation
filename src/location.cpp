#include "../include/location.h"
#include "../include/soldier.h"
#include "../include/unitgroup.h"
#include "../include/building.h"
#include "../include/archer.h"
#include <algorithm>

// ===== Base Location =====

Location::Location(const std::string& n)
    : name(n), controlPoints(0) {}

const std::string& Location::getName() const {
    return name;
}

void Location::placeSoldier(Soldier* s) {
    stationedSoldiers.push_back(s);
}

void Location::removeDeadSoldiers() {
    stationedSoldiers.erase(
        std::remove_if(stationedSoldiers.begin(), stationedSoldiers.end(),
                       [](Soldier* s){ return s->isFallen(); }),
        stationedSoldiers.end()
    );
}

void Location::assignBuilding(Building* b) {
    buildings.push_back(b);
}

void Location::onEnter(UnitGroup& group) {
    std::cout << name
              << " enters " << name << ". Nothing special happens.\n";
}

void Location::onBattle() {
    std::cout << "Battle at " << name << ". No terrain effects.\n";
}

void Location::showStatus() const {
    std::cout << "Location: " << name << "\n";
    std::cout << "Control points: " << controlPoints << "\n";

    std::cout << "Buildings:\n";
    for (Building* b : buildings) {
        if (b)
            std::cout << " - " << b->getName() << "\n";
    }

    std::cout << "Stationed Soldiers:\n";
    for (Soldier* s : stationedSoldiers) {
        if (s)
            std::cout << " - " << s->getName() << " HP: " << s->getHealth() << "\n";
    }
}


// ===== Forest =====

Forest::Forest(const std::string& n) : Location(n) {}

void Forest::onEnter(UnitGroup& group) {
    std::cout << "Group enters the Forest: stealth increased!\n";
}

void Forest::onBattle() {
    std::cout << "Battle in the Forest: Archers get +20% attack!\n";

    for (Soldier* s : stationedSoldiers) {
        // Проверяем, является ли солдат лучником
        if (Archer* a = dynamic_cast<Archer*>(s)) {
            a->increaseAttack(5); // увеличиваем атаку только лучникам
            std::cout << a->getName() << " gains +5 attack in the forest!\n";
        }
    }
}


// ===== Hill =====

Hill::Hill(const std::string& n) : Location(n) {}

void Hill::onEnter(UnitGroup& group) {
    std::cout << "Group climbs a Hill: visibility increased.\n";
}

void Hill::onBattle() {
    std::cout << "Battle on the Hill: Soldiers gain +15% defense!\n";

    for (Soldier* s : stationedSoldiers) {
        s->increaseAttack(3);
    }
}


// ===== Swamp =====

Swamp::Swamp(const std::string& n) : Location(n) {}

void Swamp::onEnter(UnitGroup& group) {
    std::cout << "Group enters a Swamp: movement slowed.\n";
}

void Swamp::onBattle() {
    std::cout << "Battle in the Swamp: All units lose 10% attack!\n";

    for (Soldier* s : stationedSoldiers) {
        s->decreaseAttack(2);
    }
}


// ===== City =====

City::City(const std::string& n) : Location(n) {}

void City::onEnter(UnitGroup& group) {
    std::cout << "Group enters the City: morale boosted!\n";
}

void City::onBattle() {
    std::cout << "Battle in the City: Buildings defend harder!\n";

    for (Building* b : buildings) {
        if (b) {
            std::cout << b->getName() << " durability boosted!\n";
            b->setDurability(b->getDurability() + 20);
        }
    }
}

