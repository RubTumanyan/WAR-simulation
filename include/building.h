#ifndef WAR_GAME_BUILDING_H
#define WAR_GAME_BUILDING_H

#include <string>
#include <iostream>
#include <vector>

class Soldier; // forward declaration

// ===== Building (BASE CLASS) =====
class Building {
protected:
    std::string name;
    int durability;

public:
    Building(const std::string& n, int d);

    virtual ~Building() = default;        // IMPORTANT: base destructor virtual

    int getDurability() const;
    void setDurability(int d);
    std::string getName() const;

    virtual void defend();               // ★ virtual for polymorphism
};


// ===== Tower =====
class Tower : public Building {
private:
    int arrowCount;

public:
    Tower(const std::string& n, int d, int arrows);

    void defend(Soldier* target);        // Tower-specific defend
    int getArrows() const;
    void setArrows(int arrows);
};


// ===== Barracks =====
class Barracks : public Building {
private:
    int soldierTrainingLevel;
    std::vector<Soldier*> stationedUnits;

public:
    Barracks(const std::string& n, int d = 150, int level = 1);

    void addSoldier(Soldier* s);

    void defend() override;              // override keyword
};


// ===== Forge =====
class Forge : public Building {
private:
    int weaponQuality;
    std::vector<Soldier*> nearbyUnits;

public:
    Forge(const std::string& n, int d = 100, int quality = 5);

    void addNearbyUnit(Soldier* s);

    void defend() override;

    int getWeaponQuality() const;
    void setWeaponQuality(int q);
};

#endif // WAR_GAME_BUILDING_H
