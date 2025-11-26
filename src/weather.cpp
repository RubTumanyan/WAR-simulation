#include "../include/weather.h"
#include "../include/soldier.h"
#include "../include/archer.h"
#include "../include/swordsman.h"
#include <iostream>
#include <cstdlib>

// ===== Base Weather =====
Weather::Weather(const std::string& t) : type(t) {}

std::string Weather::getType() const {
    return type;
}

void Weather::playAmbientSound() const {
    std::cout << "🌍 Neutral battlefield weather.\n";
}

// ===== Sunny =====
Sunny::Sunny() : Weather("Sunny") {}

void Sunny::applyEffect(std::vector<Soldier*>& units) {
    std::cout << "☀️ Sunny weather! Morale +5 for all units.\n";
    for (Soldier* s : units) {
        s->increaseMorale(5);

        // If Archer, boost attack due to better visibility
        if (Archer* a = dynamic_cast<Archer*>(s)) {
            std::cout << "🏹 " << a->getName() << " gets better range in sunlight!\n";
            a->increaseAttack(5);
        }
    }
}

void Sunny::playAmbientSound() const {
    std::cout << "🎵 Birds chirping, sun shining!\n";
}

// Extra private method
void Sunny::boostArchersVision() const {
    std::cout << "🏹 Archers have increased vision in sunlight!\n";
}

// ===== Rainy =====

    Rainy::Rainy() : Weather("Rainy") {}
    void Rainy::applyEffect(std::vector<Soldier*>& units)  {
        std::cout << "🌧️ Rainy weather! Morale -5 for all units.\n";
        for (Soldier* s : units) {
            s->decreaseMorale(5);

            // If Swordsman, rain makes attacks slightly weaker
            if (Swordsman* sw = dynamic_cast<Swordsman*>(s)) {
                std::cout << "⚔️ " << sw->getName() << "'s attacks are slowed by mud!\n";
                sw->decreaseAttack(2);
            }
        }
    }

    void Rainy::playAmbientSound() const {
        std::cout << "🎵 Sound of raindrops hitting the battlefield...\n";
    }


    void decreaseFireEfficiency() {
        std::cout << "🔥 Fire attacks are weaker due to rain!\n";
    }


// ===== Storm =====

    Storm::Storm() : Weather("Storm") {}
    void Storm::applyEffect(std::vector<Soldier*>& units)  {
        std::cout << "⛈️ Storm! Morale -10 for all units, chance for lightning strike.\n";
        for (Soldier* s : units) {
            s->decreaseMorale(10);
        }

        // Random lightning strikes one random unit
        if (!units.empty()) {
            int idx = rand() % units.size();
            Soldier* struck = units[idx];
            std::cout << "⚡ Lightning strikes " << struck->getName() << " for 30 damage!\n";
            struck->defend(30);
        }
    }

    void Storm::playAmbientSound() const{
        std::cout << "🎵 Thunder rumbles across the battlefield!\n";
    }


    void Storm::randomLightningStrike(std::vector<Soldier*>& units) const {}


// ===== Foggy =====

    Foggy::Foggy() : Weather("Foggy") {}
    void Foggy::applyEffect(std::vector<Soldier*>& units) {
        std::cout << "🌫️ Foggy weather! Morale -2, stealth advantage for archers.\n";
        for (Soldier* s : units) {
            s->decreaseMorale(2);

            if (Archer* a = dynamic_cast<Archer*>(s)) {
                std::cout << "🏹 " << a->getName() << " can hide better in the fog!\n";
                a->increaseAttack(3);
            }
        }
    }

    void Foggy::playAmbientSound() const {
        std::cout << "🎵 Eerie silence, barely see ahead...\n";
    }

    void Foggy::hideUnitsBonus() const {};
