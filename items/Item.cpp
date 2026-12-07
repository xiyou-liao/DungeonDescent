#include "Item.h"

using namespace std;

Item::Item(const string& name, Texture2D* texture) :
    mName(name), mTexture(*texture) {}

Status Item::getStatus() const {
    return mStatus;
}

Texture2D Item::getTexture() const {
    return mTexture;
}

Item::~Item() {}

void Item::deactivate() {
    mStatus = INACTIVE;
}


