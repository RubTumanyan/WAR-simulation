#ifndef WAR_GAME_LOCATION_H
#define WAR_GAME_LOCATION_H

#include <string>
#include <vector>
#include <iostream>

class Soldier;
class UnitGroup;
class Building;

// ===== Base Location =====
class Location {
protected:
    std::string name;
    int controlPoints;       // who controls the location?
    std::vector<Soldier*> stationedSoldiers;
    std::vector<Building*> buildings;
    // optional building here

public:
    Location(const std::string& n);

    virtual ~Location() = default;

    const std::string& getName() const;
    void placeSoldier(Soldier* s);
    void removeDeadSoldiers();

    void assignBuilding(Building* b);

    void addBuilding(Building* b) {
        buildings.push_back(b);
    }

    const std::vector<Building*>& getBuildings() const {
        return buildings;
    }

    virtual void onEnter(UnitGroup& group);
    virtual void onBattle();            // battle effects of the terrain
    virtual void showStatus() const;
};


// ===== Forest Location =====
class Forest : public Location {
public:
    Forest(const std::string& n);

    void onEnter(UnitGroup& group) override;
    void onBattle() override;           // archers stronger here
};


// ===== Hill Location =====
class Hill : public Location {
public:
    Hill(const std::string& n);

    void onEnter(UnitGroup& group) override;
    void onBattle() override;           // higher defense
};


// ===== Swamp Location =====
class Swamp : public Location {
public:
    Swamp(const std::string& n);

    void onEnter(UnitGroup& group) override;
    void onBattle() override;           // slower, weaker attacks
};


// ===== City Location =====
// This is a fortified area that boosts buildings
class City : public Location {
public:
    City(const std::string& n);

    void onEnter(UnitGroup& group) override;
    void onBattle() override;
};

#endif // WAR_GAME_LOCATION_H
