//
// Created by xiyou on 12/3/2026.
//

#ifndef MAGICLICH_H
#define MAGICLICH_H


#include "Enemy.h"

class MagicLich : public Enemy {
public:
    //MagicLich(Vector2 position, Vector2 scale, const char* textureFilePath);
    MagicLich(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    // void update(float deltaTime) override;

    void attack(Player* target) override;
    ~MagicLich();
    //void useConsumable(int itemID);
    void AIActivate(Player* target, float deltaTime) override;
    //  Inventory& getInventory();
private:
    float mLerpFactor = 2.0f;

};

#endif //MAGICLICH_H