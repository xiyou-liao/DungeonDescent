//
// Created by xiyou on 12/2/2026.
//

#ifndef CONSUMABLES_H
#define CONSUMABLES_H
#include "../Item.h"
#include "../../entities/Entity.h"

class Player;
class Enemy;

class Consumable : public Item {
public:
    Consumable(const std::string& name, Texture2D* texture, ConsumableID id);
    ~Consumable() override;
    ConsumableID getConsumableID() const;
    virtual void use(Player* player, const std::vector<Enemy*>& enemies) = 0;

private:
    ConsumableID mConsumableID;

};

#endif //CONSUMABLES_H