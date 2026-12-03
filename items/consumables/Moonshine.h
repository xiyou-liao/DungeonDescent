
#ifndef MOONSHINE_H
#define MOONSHINE_H
#include "Consumable.h"

class Moonshine : public Consumable {
public:
    Moonshine();
   // Moonshine(const std::string& name, Texture2D* texture);
    void use(Player* player, const std::vector<Enemy*>& enemies) override;

};

#endif //MOONSHINE_H