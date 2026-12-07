#include "LightningFlail.h"

using namespace std;

LightningFlail::LightningFlail(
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

LightningFlail::~LightningFlail() {
  //  UnloadTexture(fireStormTexture);
}

// void LightningFlail::useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
//
// }

void LightningFlail::useAbilityE(Entity* player, const std::vector<Enemy*>& enemies) {
    if (mECooldownRemaining > 0.0f) return;
    if (mEActive || !player) return;
    // mECurrentFrameIndex = 0;
    // mEAnimationTime = 0.0f;

    mETargets.clear();

    mLightningChainPosition = player->getPosition();
    for (Enemy* enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        float distance = fabs(GetLength(mLightningChainPosition - enemy->getPosition()));

        if (distance <= ERadius) {
            mETargets.push_back(enemy);
        }
    }
    if (mETargets.empty()) return;
    mEPlayer = player;
    mEActive = true;
    mECooldownRemaining = ECooldown;
    mECurrentTargetIndex = 0;
    mEDashTime = EDashInterval;
}

void LightningFlail::dashToNextEnemy() {
    if (mETargets.empty() || mECurrentTargetIndex >= EMaxTargets) {
        endAbilityE();
        return;
    }

    int closestIndex = -1;
    float closestDistance = 0.0f;

    for (int i = 0; i < mETargets.size(); i++) {
        Enemy* enemy = mETargets[i];

        if (!enemy || !enemy->isAlive()) continue;

        float distance = GetLength(mEPlayer->getPosition() - enemy->getPosition());

        if (closestIndex == -1 || distance < closestDistance) {
            closestIndex = i;
            closestDistance = distance;
        }
    }

    if (closestIndex == -1) {
        endAbilityE();
        return;
    }

    Enemy* enemy = mETargets[closestIndex];

    mLightningStart = mEPlayer->getPosition();
    mLightningEnd = enemy->getPosition();

    mEPlayer->setPosition(mLightningEnd);

    enemy->decreaseHealth(EDamage);
    if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());

    mETargets.erase(mETargets.begin() + closestIndex);

    mECurrentTargetIndex++;

    // if (mECurrentTargetIndex >= EMaxTargets || mETargets.empty()) {
    //     endAbilityE();
    // }
}

void LightningFlail::renderLightning() {
    Vector2 difference = mLightningEnd - mLightningStart;
    float distance = GetLength(difference);

    if (distance <= 0.0f) return;

    Vector2 perpendicular = {
        -difference.y / distance,
        difference.x / distance
    };

    Vector2 previous = mLightningStart;

    int segments = 8;

    for (int i = 1; i <= segments; i++) {
        float t = static_cast<float>(i) / segments;

        Vector2 point = mLightningStart + difference * t;

        if (i < segments) {
            float offset;
            if (i % 2 == 0) offset = 10.0f;
            else offset = -10.0f;
            point = point + perpendicular * offset;
        }

        DrawLineEx(previous, point, 6.0f, YELLOW);
        DrawLineEx(previous, point, 2.0f, WHITE);

        previous = point;
    }
}

void LightningFlail::endAbilityE() {
    if (mEPlayer) mEPlayer->setPosition(mLightningChainPosition);

    mEActive = false;
    mEDashTime = 0.0f;
    mECurrentTargetIndex = 0;

    mETargets.clear();

    mEPlayer = nullptr;
}

bool LightningFlail::isDoingMovementAbility() const {
    return mEActive;
}

void LightningFlail::update(float deltaTime) {
   // animateFrostShock(deltaTime);
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;

    if (!mEActive) return;

    mEDashTime -= deltaTime;

    if (mEDashTime <= 0.0f) {
        mEDashTime = EDashInterval;
        dashToNextEnemy();
    }
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;
}

void LightningFlail::animateFrostShock(float deltaTime) {
    // if (mETimeRemaining <= 0.0f) return;
    //
    // mEAnimationTime += deltaTime;
    // float secondsPerFrame = (EDuration - 7) / frostShockFrameCount;
    //
    // while (mEAnimationTime >= secondsPerFrame) {
    //     mEAnimationTime -= secondsPerFrame;
    //     mECurrentFrameIndex++;
    //
    //     if (mECurrentFrameIndex >= frostShockFrameCount) {
    //         mECurrentFrameIndex = frostShockFrameCount - 1;
    //         return;
    //     }
    // }
}

void LightningFlail::renderFrostShock() {
   //  Rectangle textureArea = getUVRectangle(
   //     &frostShockTexture,
   //     mECurrentFrameIndex,
   //     frostShockRows,
   //     frostShockCols
   //  );
   //  Vector2 fireStormScale = {ERadius * 2.0f, ERadius * 2.0f};
   //
   // renderObject(&frostShockTexture, &mLightningChainPosition, &fireStormScale, textureArea);
}

void LightningFlail::render() {
    if (mEActive) {
        renderLightning();
    }
}

void LightningFlail::renderWeaponStatus() {
    if (mECooldownRemaining > 0.0f) {
        DrawText(TextFormat("E: %.0fs", mECooldownRemaining), 190.0f,
        950.0f, 30, RED);
    }

}

void LightningFlail::resetCooldown() {
    mECooldownRemaining = 0.0f;
}

