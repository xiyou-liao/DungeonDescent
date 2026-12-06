//
// Created by xiyou on 12/5/2026.
//

#ifndef CHAOSCRYSTAL_H
#define CHAOSCRYSTAL_H

#include "Enemy.h"

class ChaosCrystal : public Enemy {
public:
    //SystemAI(Vector2 position, Vector2 scale, const char* textureFilePath);
    ChaosCrystal(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    // void update(float deltaTime) override;
    void knockback(Vector2 sourcePosition, float speed, float duration);
    void freeze(float deltaTime);
    void attack(Player* target) override;
    ~ChaosCrystal();
    //void useConsumable(int itemID);
    void AIActivate(Player* target, float deltaTime) override;
    //  Inventory& getInventory();
private:

};
#endif //SYSTEMAI_H