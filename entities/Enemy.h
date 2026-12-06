//
// Created by xiyou on 11/24/2026.
//

#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"

class Player;

enum AIState {IDLE, FOLLOWING};
class Enemy : public Entity {
public:
    Enemy(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions,
        const std::map<Direction, std::vector<int>>& walkAnimationAtlas,
        const std::map<Direction, std::vector<int>>& attackAnimationAtlas
    );
   void update(float deltaTime) override;
    void update(float deltaTime, Map* map);

    virtual void AIActivate(Player* target, float deltaTime) = 0;

    ~Enemy() override;

    void setTarget(Player* tar);
    virtual void attack(Player* target) = 0;
   // virtual void takeDamage(float damage);
    virtual void freeze(float duration);

    virtual void knockback(Vector2 sourcePosition, float speed, float duration);

   float getLoot() const;
    void render() override;

protected:
    AIState getAIState() const;
    void setAIState(AIState state);
    Player* getTarget() const;
    float getDamage() const;

private:
    Player* mTarget = nullptr;
    AIState mAIState = IDLE;
    float mDamage = 10.0f;
    float mFreezeTime = 0.0f;
    Vector2 mKnockbackDir = {0.0f, 0.0f};
    float mKnockbackTime = 0.0f;
    float mKnockbackSpeed = 0.0f;
    float mLootAmount = 0.0f;
};

#endif //ENEMY_H