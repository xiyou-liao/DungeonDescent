#ifndef MAGICLICH_H
#define MAGICLICH_H

#include "Enemy.h"

class MagicLich : public Enemy {
public:
    MagicLich(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );

    void attack(Player* target) override;
    ~MagicLich();
    void AIActivate(Player* target, float deltaTime) override;

private:
    //float mLerpFactor = 2.0f;

};

#endif //MAGICLICH_H