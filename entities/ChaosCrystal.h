#ifndef CHAOSCRYSTAL_H
#define CHAOSCRYSTAL_H

#include "Enemy.h"

class ChaosCrystal : public Enemy {
public:
    ChaosCrystal(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    void knockback(Vector2 sourcePosition, float speed, float duration);
    void freeze(float deltaTime);
    void attack(Player* target) override;
    ~ChaosCrystal();
    void AIActivate(Player* target, float deltaTime) override;

};

#endif //SYSTEMAI_H