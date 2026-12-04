
#ifndef GYMTROLL_H
#define GYMTROLL_H

#include "Enemy.h"

class GymTroll : public Enemy {
public:
    //GymTroll(Vector2 position, Vector2 scale, const char* textureFilePath);
    GymTroll(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    // void update(float deltaTime) override;

    void attack(Entity* target) override;
    ~GymTroll();
    //void useConsumable(int itemID);
    void AIActivate(Entity* target, float deltaTime) override;
    //  Inventory& getInventory();
private:
    float mLerpFactor = 2.0f;

};


#endif //GYMTROLL_H