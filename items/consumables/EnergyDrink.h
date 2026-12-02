
#ifndef ENERGYDRINK_H
#define ENERGYDRINK_H
#include "Consumable.h"

enum EnergyDrinkEffect {NO_EFFECT, STRENGTH_BOOST, BLINDNESS};
class EnergyDrink : public Consumable {
public:
    EnergyDrink(const std::string& name, Texture2D* texture);
    void chooseEffect();
    void affectPlayer(Entity *player) override;

private:
    float mDuration = 10.0f;
    float mEffectTimeRemaining = 0.0f;
    float mStrengthMultiplier = 1.0f;
    EnergyDrinkEffect mEffect = NO_EFFECT;
};

#endif //ENERGYDRINK_H