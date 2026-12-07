#include "Hourglass.h"

#include "../../entities/Player.h"

Hourglass::Hourglass() : Consumable("Hourglass", getConsumableTexture(HOURGLASS), HOURGLASS, 30.0f) {}

void Hourglass::use(Player* player, const std::vector<Enemy*>& enemies) {
    player->resetCooldowns();
}