#include "Moonshine.h"

#include "../../entities/Player.h"

Moonshine::Moonshine(const std::string& name, Texture2D* texture) :
    Consumable(name, texture, MOONSHINE) {

}

// EnergyDrinkEffect Moonshine::chooseEffect() {
//     int chance = rand() % 2;
//     if (chance == 0) return STRENGTH_BOOST;
//     return BLINDNESS;
// }

void Moonshine::use(Player* player, const std::vector<Enemy*>& enemies) {
    int chance = rand() % 2;
    if (chance == 0) {
        player->applyEffect(STRENGTH_BOOST, 3.0f, 10.0f);
    }
    else {
        player->applyEffect(BLINDNESS, 1.0f, 10.0f);
    }
}