#include "FireSword.h"

using namespace std;

FireSword::FireSword(
    const std::string& name,
    float damage,
    Texture2D* singleTexture,
    Texture2D* combinedTexture,
    float attackRange,
    float knockbackSpeed,
    float knockbackDuration
) : Weapon(name, damage, singleTexture,
            combinedTexture, attackRange, knockbackSpeed, knockbackDuration)
{}

FireSword::~FireSword() {
    UnloadTexture(fireStormTexture);
}

// void FireSword::useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
//
// }

void FireSword::useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
    if (mECooldownRemaining > 0.0f) return;
    mETimeRemaining = EDuration;
    mECooldownRemaining = ECooldown;

    mECurrentFrameIndex = 0;
    mEAnimationTime = 0.0f;

    mFireStormPosition = playerPosition;
    for (Enemy* enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        float distance = fabs(GetLength(playerPosition - enemy->getPosition()));

        if (distance <= ERadius) {
            enemy->decreaseHealth(EDamage);
            if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());
        }
    }
}

void FireSword::update(float deltaTime) {
    animateFireStorm(deltaTime);
    mETimeRemaining -= deltaTime;
    if (mETimeRemaining <= 0.0f) mETimeRemaining = 0.0f;
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;
}

void FireSword::animateFireStorm(float deltaTime) {
    if (mETimeRemaining <= 0.0f) return;

    mEAnimationTime += deltaTime;
    float secondsPerFrame = EDuration / fireStormFrameCount;

    while (mEAnimationTime >= secondsPerFrame) {
        mEAnimationTime -= secondsPerFrame;
        mECurrentFrameIndex++;

        if (mECurrentFrameIndex >= fireStormFrameCount) {
            mECurrentFrameIndex = fireStormFrameCount - 1;
            return;
        }
    }
}

void FireSword::renderFireStorm() {
    Rectangle textureArea = getUVRectangle(
       &fireStormTexture,
       mECurrentFrameIndex,
       fireStormRows,
       fireStormCols
    );
    Vector2 fireStormScale = {ERadius * 2.0f, ERadius * 2.0f};

    renderObject(&fireStormTexture, &mFireStormPosition, &fireStormScale, textureArea);
}

void FireSword::render() {
    if (mETimeRemaining > 0.0f) {
        renderFireStorm();
    }
}

void FireSword::renderWeaponStatus() {
    if (mECooldownRemaining > 0.0f) {
        DrawText(TextFormat("E: %.0fs", mECooldownRemaining), 190.0f,
        950.0f, 30, RED);
    }
}

void FireSword::resetCooldown() {
    mECooldownRemaining = 0.0f;
}

