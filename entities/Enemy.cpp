#include "Enemy.h"
#include "Player.h"

Enemy::Enemy(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        float loot,
        float damage,
        Texture2D* texture,
        Vector2 spriteSheetDimensions,
        const std::map<Direction, std::vector<int>>& walkAnimationAtlas,
        const std::map<Direction, std::vector<int>>& attackAnimationAtlas
    ): Entity(position, scale, maxHealth, texture, spriteSheetDimensions,
              walkAnimationAtlas, attackAnimationAtlas),
        mLootAmount(loot), mDamage(damage) {}

Enemy::~Enemy() {}

void Enemy::render() {
    if (!isActive()) return;
    Entity::render();
    Vector2 barScale = {60.0f, 6.0f};

    Vector2 barPosition = {
        getPosition().x - barScale.x / 2.0f,
        getPosition().y - getScale().y / 2.0f - barScale.y - 10.0f
    };
    renderHealthBar(barPosition, barScale, RED);
}

void Enemy::update(float deltaTime) {
    if (!isAlive()) return;

    resetVelocity();

    if (mKnockbackTime > 0.0f) {
        Vector2 velocity = mKnockbackDir * mKnockbackSpeed;
        setVelocity(velocity);

        float movementTime = deltaTime;
        if (mKnockbackTime < deltaTime) movementTime = mKnockbackTime;

        move(movementTime);
        mKnockbackTime -= movementTime;
        return;
    }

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

    move(deltaTime);
    animate(deltaTime);
}

void Enemy::update(float deltaTime, Map* map) {
    if (!isAlive()) return;

    resetVelocity();

    std::vector<Entity*> collidableEntities;

    if (mTarget) collidableEntities.push_back(mTarget);

    //knockback
    if (mKnockbackTime > 0.0f) {
        Vector2 velocity = mKnockbackDir * mKnockbackSpeed;

        setVelocity(velocity);

        float movementTime = deltaTime;
        if (mKnockbackTime < deltaTime) movementTime = mKnockbackTime;

        move(movementTime, map, collidableEntities);
        mKnockbackTime -= movementTime;
        return;
    }
    //freeze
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

    move(deltaTime, map, collidableEntities);
    animate(deltaTime);
}

AIState Enemy::getAIState() const {return mAIState;}

void Enemy::setAIState(AIState state) {mAIState = state;}

void Enemy::setTarget(Player* tar) {mTarget = tar;}

Player* Enemy::getTarget() const {return mTarget;}

float Enemy::getDamage() const {return mDamage;}

void Enemy::freeze(float duration) {
    mFreezeTime = duration;
}

void Enemy::knockback(Vector2 sourcePosition, float speed, float duration) {
    mKnockbackDir = getPosition() - sourcePosition;
    Normalize(&mKnockbackDir);
    mKnockbackSpeed = speed;
    mKnockbackTime = duration;
    resetVelocity();
}

float Enemy::getLoot() const {
    return mLootAmount;
}