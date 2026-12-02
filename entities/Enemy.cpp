#include "Enemy.h"

Enemy::Enemy(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        Texture2D* texture,
        Vector2 spriteSheetDimensions,
        const std::map<Direction, std::vector<int>>& walkAnimationAtlas,
        const std::map<Direction, std::vector<int>>& attackAnimationAtlas
    ): Entity(position, scale, maxHealth, texture, spriteSheetDimensions,
              walkAnimationAtlas,
                attackAnimationAtlas
          ) {}

Enemy::~Enemy() {}

void Enemy::update(float deltaTime) {
    if (!isAlive()) return;

    resetVelocity();

    if (getTarget() && getTarget()->isAlive()) {
        AIActivate(getTarget(), deltaTime);
    }

    move(deltaTime);
    animate(deltaTime);
}
void Enemy::update(float deltaTime, Map* map) {
    if (!isAlive()) return;

    resetVelocity();

    if (mFreezeTime > 0.0f) {
        mFreezeTime -= deltaTime;
        setTint(ColorFromHex("#B9E7FF"));
        if (mFreezeTime < 0.0f) mFreezeTime = 0.0f;
        return;
    }
    setTint(WHITE);

    if (getTarget() && getTarget()->isAlive()) {
        AIActivate(getTarget(), deltaTime);
    }
    std::vector<Entity*> collidableEntities;

    if (mTarget)
        collidableEntities.push_back(mTarget);

    move(deltaTime, map, collidableEntities);
   // move(deltaTime);
    animate(deltaTime);
}

AIState Enemy::getAIState() const {return mAIState;}

void Enemy::setAIState(AIState state) {mAIState = state;}

void Enemy::setTarget(Entity* tar) {mTarget = tar;}

Entity* Enemy::getTarget() const {return mTarget;}

float Enemy::getDamage() const {return mDamage;}

void Enemy::freeze(float duration) {
    mFreezeTime = duration;
}

