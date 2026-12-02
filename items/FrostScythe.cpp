#include "FrostScythe.h"

using namespace std;

FrostScythe::FrostScythe(
    const std::string& name,
    float damage,
    Texture2D* singleTexture,
    Texture2D* combinedTexture,
    float attackRange
) : Weapon(name, damage, singleTexture,
            combinedTexture, attackRange)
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

    mFireStormPosition = playerPosition;
    for (Enemy* enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        float distance = fabs(GetLength(playerPosition - enemy->getPosition()));

        if (distance <= ERadius) {
            enemy->decreaseHealth(EDamage);
            enemy->freeze(EDuration);
        }
    }
}

void FrostScythe::update(float deltaTime) {
  //  animateFireStorm(deltaTime);
    mETimeRemaining -= deltaTime;
    if (mETimeRemaining <= 0.0f) mETimeRemaining = 0.0f;
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;
}

void FrostScythe::animateFireStorm(float deltaTime) {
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

void FrostScythe::renderIceShock() {
    // Rectangle textureArea = getUVRectangle(
    //    &iceShockTexture,
    //    mECurrentFrameIndex,
    //    fireStormRows,
    //    fireStormCols
    // );
    // Vector2 fireStormScale = {ERadius * 2.0f, ERadius * 2.0f};

  //  renderObject(&fireStormTexture, &mFireStormPosition, &fireStormScale, textureArea);
}

void FrostScythe::render() {
    if (mETimeRemaining > 0.0f) {
        renderIceShock();
    }
}

void FrostScythe::renderWeaponStatus() {
    DrawText(TextFormat("E Cooldown: %.0f", mECooldownRemaining), 0.0f,
        800.0f, 30, RED);
}


