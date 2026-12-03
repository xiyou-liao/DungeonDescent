#include "Consumable.h"

Consumable::Consumable(
    const std::string& name, Texture2D* texture, ConsumableID id) :
    Item(name, texture), mConsumableID(id) {}

Consumable::~Consumable() {}

ConsumableID Consumable::getConsumableID() const {
    return mConsumableID;
}