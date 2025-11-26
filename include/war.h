#ifndef WAR_GAME_WAR_H
#define WAR_GAME_WAR_H

#include <vector>
#include "army.h"
#include "weather.h"
#include "location.h"

// Class representing a war
class War {
protected:
    std::vector<Army*> armies;   // Armies participating in the war
    Location* location;          // Location of the battle
    Weather* weather;            // Weather affecting the battle

public:
    War(Location* loc, Weather* w);

    // Add an army to the war
    void addArmy(Army* army);

    // Start the battle simulation
    void startBattle();
};

#endif // WAR_GAME_WAR_H
