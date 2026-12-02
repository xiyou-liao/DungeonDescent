
#ifndef ITEM_H
#define ITEM_H
#include "../game/Game.h"


class Item {
public:
    Item(const std::string& name, Texture2D* texture);
    Status getStatus() const;
    virtual ~Item();
    Texture2D getTexture() const;
    void deactivate();

private:
    std::string mName;
    Status mStatus = ACTIVE;

    Texture2D mTexture;
};
#endif //ITEM_H