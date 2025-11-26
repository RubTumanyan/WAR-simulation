#include "../include/building.h"
#include "../include/soldier.h"

// ===== Building =====
Building::Building(const std::string& n, int d) : name(n), durability(d) {}

int Building::getDurability() const { return durability; }
void Building::setDurability(int d) { durability = d; }
std::string Building::getName() const { return name; }

void Building::defend() {
    std::cout << name << " is defending with " << durability << " durability.\n";
}

// ===== Tower =====
Tower::Tower(const std::string& n, int d, int arrows)
    : Building(n, d), arrowCount(arrows) {}

void Tower::defend(Soldier* target) {
    if (arrowCount > 0) {
        int damage = 20; // пример урона
        std::cout << "Tower " << name << " shoots " << target->getName()
                  << " for " << damage << " damage! Arrows left: "
                  << arrowCount - 1 << "\n";
        target->defend(damage); // вызываем defend цели
        arrowCount--;
    } else {
        std::cout << "Tower " << name << " has no arrows left!\n";
    }
}

int Tower::getArrows() const { return arrowCount; }
void Tower::setArrows(int arrows) { arrowCount = arrows; }

// ===== Barracks =====


   Barracks::Barracks(const std::string& n, int d , int level )
        : Building(n, d), soldierTrainingLevel(level) {}

    void Barracks::addSoldier(Soldier* s) {
        stationedUnits.push_back(s);
    }

    void Barracks::defend() {
        std::cout << "Barracks " << name
                  << " defends troops with training level "
                  << soldierTrainingLevel
                  << " and durability " << durability << "\n";

        // Усиливаем солдат
        for (Soldier* s : stationedUnits) {
            int moraleBoost = 5 * soldierTrainingLevel;
            s->increaseMorale(moraleBoost);
            std::cout << "  -> " << s->getName()
                      << " morale increased by " << moraleBoost << "\n";
        }

        // Логика повреждения казармы
        if (durability < 50) {
            std::cout << "Barracks " << name << " is heavily damaged! Soldiers fight harder!\n";
            for (Soldier* s : stationedUnits) {
                s->increaseAttack(2); // повышаем силу атаки в опасной ситуации
            }
        }
    }



    Forge::Forge(const std::string& n, int d , int quality)
        : Building(n, d), weaponQuality(quality) {}

    void Forge::addNearbyUnit(Soldier* s) {
        nearbyUnits.push_back(s);
    }

    void Forge::defend() {
        std::cout << "Forge " << name
                  << " protects weapons with quality "
                  << weaponQuality
                  << " and durability " << durability << "\n";


        for (Soldier* s : nearbyUnits) {
            int weaponBoost = 2 * weaponQuality;
            s->increaseAttack(weaponBoost);
            s->increaseAttack(weaponBoost / 2);
            std::cout << "  -> " << s->getName()
                      << " attack increased by " << weaponBoost
                      << ", defense increased by " << weaponBoost / 2 << "\n";
        }

        if (durability < 50) {
            std::cout << "Forge " << name << " is damaged! Weapons efficiency drops!\n";
            for (Soldier* s : nearbyUnits) {
                s->decreaseAttack(5); // временно снижает силу атаки
            }
        }
    }

    int Forge::getWeaponQuality() const { return weaponQuality; }
    void Forge::setWeaponQuality(int q) { weaponQuality = q; }


