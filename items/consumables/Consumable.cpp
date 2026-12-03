#include "Consumable.h"

Consumable::Consumable(const std::string& name, Texture2D* texture, ConsumableID id, float price) :
    Item(name, texture), mConsumableID(id), mPrice(price) {}

Consumable::~Consumable() {}

ConsumableID Consumable::getConsumableID() const {
    return mConsumableID;
}

float Consumable::getPrice() const {
    return mPrice;
}