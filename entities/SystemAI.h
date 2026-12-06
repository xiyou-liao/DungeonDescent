//
// Created by xiyou on 12/5/2026.
//

#ifndef SYSTEMAI_H
#define SYSTEMAI_H

#include "Enemy.h"

class SystemAI : public Enemy {
public:
    //SystemAI(Vector2 position, Vector2 scale, const char* textureFilePath);
    SystemAI(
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
    ~SystemAI();
    //void useConsumable(int itemID);
    void AIActivate(Player* target, float deltaTime) override;
    void shootProjectile(float deltaTime);
    //  Inventory& getInventory();
private:
    float mLerpFactor = 2.0f;
    Texture2D mProjectile = LoadTexture("assets/sprites/bossProjectiles");

};
#endif //SYSTEMAI_H