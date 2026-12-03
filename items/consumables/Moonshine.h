
#ifndef ENERGYDRINK_H
#define ENERGYDRINK_H
#include "Consumable.h"

class Moonshine : public Consumable {
public:
    Moonshine(const std::string& name, Texture2D* texture);
   // float getStrengthMultiplier() const;
    void use(Player* player, const std::vector<Enemy*>& enemies) override;

private:

};

#endif //ENERGYDRINK_H