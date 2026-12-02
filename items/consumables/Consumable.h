//
// Created by xiyou on 12/2/2026.
//

#ifndef CONSUMABLES_H
#define CONSUMABLES_H
#include "../Item.h"
#include "../../entities/Entity.h"

class Consumable : public Item {
public:
    Consumable(const std::string& name, Texture2D* texture);
    virtual void affectPlayer(Entity* player);
private:
    Entity* mPlayer;
};

#endif //CONSUMABLES_H