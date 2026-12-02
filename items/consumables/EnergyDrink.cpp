#include "EnergyDrink.h"

EnergyDrink::EnergyDrink(const std::string& name, Texture2D* texture) :
    Consumable(name, texture) {}

void EnergyDrink::chooseEffect() {
    int chance = rand() % 2;
    if (chance == 0) mEffect = STRENGTH_BOOST;
    else mEffect = BLINDNESS;
}

void EnergyDrink::affectPlayer(Entity* player) {
    chooseEffect();
    if (mEffect == STRENGTH_BOOST) {
        player->
    }
}
