#include "FrostScythe.h"

using namespace std;

FrostScythe::FrostScythe(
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

FrostScythe::~FrostScythe() {
  //  UnloadTexture(fireStormTexture);
}

// void FrostScythe::useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
//
// }

void FrostScythe::useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
    if (mECooldownRemaining > 0.0f) return;
    mETimeRemaining = EDuration;
    mECooldownRemaining = ECooldown;

    mECurrentFrameIndex = 0;
    mEAnimationTime = 0.0f;

    mFrostShockPosition = playerPosition;
    for (Enemy* enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        float distance = fabs(GetLength(playerPosition - enemy->getPosition()));

        if (distance <= ERadius) {
            enemy->decreaseHealth(EDamage);
            if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());
            enemy->freeze(EDuration);
        }
    }
}

void FrostScythe::update(float deltaTime) {
    animateFrostShock(deltaTime);
    mETimeRemaining -= deltaTime;
    if (mETimeRemaining <= 0.0f) mETimeRemaining = 0.0f;
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;
}

void FrostScythe::animateFrostShock(float deltaTime) {
    if (mETimeRemaining <= 0.0f) return;

    mEAnimationTime += deltaTime;
    float secondsPerFrame = (EDuration - 7) / frostShockFrameCount;

    while (mEAnimationTime >= secondsPerFrame) {
        mEAnimationTime -= secondsPerFrame;
        mECurrentFrameIndex++;

        if (mECurrentFrameIndex >= frostShockFrameCount) {
            mECurrentFrameIndex = frostShockFrameCount - 1;
            return;
        }
    }
}

void FrostScythe::renderFrostShock() {
    Rectangle textureArea = getUVRectangle(
       &frostShockTexture,
       mECurrentFrameIndex,
       frostShockRows,
       frostShockCols
    );
    Vector2 fireStormScale = {ERadius * 2.0f, ERadius * 2.0f};

   renderObject(&frostShockTexture, &mFrostShockPosition, &fireStormScale, textureArea);
}

void FrostScythe::render() {
    if (mETimeRemaining > 0.0f) {
        renderFrostShock();
    }
}

void FrostScythe::renderWeaponStatus() {
    if (mECooldownRemaining > 0.0f) {
        DrawText(TextFormat("E: %.0fs", mECooldownRemaining), 190.0f,
        950.0f, 30, RED);
    }
}

void FrostScythe::resetCooldown() {
    mECooldownRemaining = 0.0f;
}
