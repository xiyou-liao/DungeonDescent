#ifndef HOURGLASS_H
#define HOURGLASS_H
#include "Consumable.h"

class Hourglass : public Consumable {
public:
    Hourglass();
    void use(Player* player, const std::vector<Enemy*>& enemies) override;
};

#endif //HOURGLASS_H