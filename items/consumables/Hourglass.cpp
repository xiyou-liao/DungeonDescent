#include "Hourglass.h"

#include "../../entities/Player.h"

Hourglass::Hourglass(const std::string& name, Texture2D* texture) :
    Consumable(name, texture, HOURGLASS) {

}

void Hourglass::use(Player* player, const std::vector<Enemy*>& enemies) {
    player->resetCooldowns();

}