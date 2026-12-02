#include "Consumable.h"

Consumable::Consumable(const std::string& name, Texture2D* texture) :
    Item(name, texture) {}

void affectPlayer(Entity* player) {}