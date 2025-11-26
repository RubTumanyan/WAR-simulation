#ifndef WAR_GAME_WEATHER_H
#define WAR_GAME_WEATHER_H

#include <string>
#include <vector>

// Forward declaration
class Soldier;

// ===== Base Weather =====
class Weather {
protected:
    std::string type; // Type of the weather

public:
    Weather(const std::string& t);
    virtual ~Weather() = default;

    std::string getType() const;

    // Apply effects to a group of soldiers
    virtual void applyEffect(std::vector<Soldier*>& units) = 0;

    // Play ambient weather sound
    virtual void playAmbientSound() const;
};

// ===== Sunny Weather =====
class Sunny : public Weather {
public:
    Sunny();
    void applyEffect(std::vector<Soldier*>& units) override;
    void playAmbientSound() const override;

private:
    void boostArchersVision() const;
};

// ===== Rainy Weather =====
class Rainy : public Weather {
public:
    Rainy();
    void applyEffect(std::vector<Soldier*>& units) override;
    void playAmbientSound() const override;

private:
    void decreaseFireEfficiency() const;
};

// ===== Storm Weather =====
class Storm : public Weather {
public:
    Storm();
    void applyEffect(std::vector<Soldier*>& units) override;
    void playAmbientSound() const override;

private:
    void randomLightningStrike(std::vector<Soldier*>& units) const;
};

// ===== Foggy Weather =====
class Foggy : public Weather {
public:
    Foggy();
    void applyEffect(std::vector<Soldier*>& units) override;
    void playAmbientSound() const override;

private:
    void hideUnitsBonus() const;
};

#endif // WAR_GAME_WEATHER_H
