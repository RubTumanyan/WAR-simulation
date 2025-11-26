#ifndef WAR_GAME_ARCHER_H
#define WAR_GAME_ARCHER_H
#include "soldier.h"

class Archer : public Soldier {
protected:
    int range;      // destance
    int arrows;     // a count of arrows
public:
    Archer(const std::string& name, int initialArrows = 10);

    void attack(Soldier& target) override;
    void increaseAttack(int amount);
    int getRange() const { return range; }
    int getArrows() const { return arrows; }
    void addArrows(int n) { arrows += n; }
    void preciseShot(Soldier& enemy);
};

#endif // WAR_GAME_ARCHER_H
