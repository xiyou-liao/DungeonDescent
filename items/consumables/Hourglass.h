//
// Created by xiyou on 12/2/2026.
//

#ifndef HOURGLASS_H
#define HOURGLASS_H
#include "Consumable.h"

class Hourglass : public Consumable {
public:
    Hourglass();
    //Hourglass(const std::string& name, Texture2D* texture, float price);
    void use(Player* player, const std::vector<Enemy*>& enemies) override;

};

#endif //HOURGLASS_H