//
// Created by xiyou on 12/6/2026.
//

#ifndef MISSILE_H
#define MISSILE_H

#include "Enemy.h"

class Missile : public Enemy {
public:
    //Missile(Vector2 position, Vector2 scale, const char* textureFilePath);
    Missile(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    void update(float deltaTime) override;
    void render() override;
    void attack(Player* target) override;
    void freeze(float deltaTime) override;
    void knockback(Vector2 sourcePosition, float speed, float duration) override;
    //void takeDamage(float damage) override;
    ~Missile();
    //void useConsumable(int itemID);
    void AIActivate(Player* target, float deltaTime) override;
    //  Inventory& getInventory();
private:
    bool mHasHitPlayer = false;


};

#endif //MISSILE_H