#include "Hourglass.h"

#include "../../entities/Player.h"

Hourglass::Hourglass() : Consumable("Hourglass", getConsumableTexture(HOURGLASS), HOURGLASS, 450.0f) {}

// Hourglass::Hourglass(const std::string& name, Texture2D* texture, float price) :
//     Consumable(name, texture, HOURGLASS, price) {
//
// }

void Hourglass::use(Player* player, const std::vector<Enemy*>& enemies) {
    player->resetCooldowns();

}