//
// Created by xiyou on 12/1/2026.
//

#ifndef LIGHTNINGFLAIL_H
#define LIGHTNINGFLAIL_H

#include "Weapon.h"

class LightningFlail : public Weapon{
public:
    LightningFlail(
        const std::string& name,
        float damage,
        Texture2D* singleTexture,
        Texture2D* combinedTexture,
        float attackRange
    ) ;

    ~LightningFlail() override;
    void render() override;
    void renderWeaponStatus() override;
    //  void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
 //   void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void useAbilityE(Entity* player, const std::vector<Enemy*>& enemies) override;
    void update(float deltaTime) override;
    void animateFrostShock(float deltaTime);
    void renderFrostShock();
    void dashToNextEnemy();
    void endAbilityE();
    bool isDoingMovementAbility() const override;
    void renderLightning();

private:

    float EDamage = 100.0f;
    float ERadius = 500.0f;
    float EDashInterval = 0.15f;
    float mEDashTime = 0.0f;
    int EMaxTargets = 6;
    int mECurrentTargetIndex = 0;
    std::vector<Enemy*> mETargets;
    Entity* mEPlayer = nullptr;

    float EDuration = 1.0f;
    float ECooldown = 15.0f;
    float mETimeRemaining = 0.0f;
    float mECooldownRemaining = 0.0f;
    bool mEActive = false;
    Vector2 mLightningChainPosition = {0.0f, 0.0f};

    Vector2 mLightningStart = {0.0f, 0.0f};
    Vector2 mLightningEnd = {0.0f, 0.0f};

    // Texture2D frostShockTexture = LoadTexture("assets/frostShock.png");
    // int frostShockRows = 4;
    // int frostShockCols = 6;
    // int frostShockFrameCount = 24;
    // int mECurrentFrameIndex = 0;
    // float mEAnimationTime = 0.0f;
};
#endif //LIGHTNINGFLAIL_H