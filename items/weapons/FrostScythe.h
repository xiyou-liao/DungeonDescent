//
// Created by xiyou on 12/1/2026.
//

#ifndef FROSTSCYTHE_H
#define FROSTSCYTHE_H

#include "Weapon.h"

class FrostScythe : public Weapon{
public:
    FrostScythe(
        const std::string& name,
        float damage,
        Texture2D* singleTexture,
        Texture2D* combinedTexture,
        float attackRange,
        float knockbackSpeed,
        float knockbackDuration
    );

    ~FrostScythe() override;
    void render() override;
    void renderWeaponStatus() override;
  //  void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void update(float deltaTime) override;
    void animateFrostShock(float deltaTime);
    void renderFrostShock();
    void resetCooldown();

private:

    float EDamage = 150.0f;
    float ERadius = 400.0f;
    float EDuration = 8.0f;
    float ECooldown = 25.0f;
    float mETimeRemaining = 0.0f;
    float mECooldownRemaining = 0.0f;

    Vector2 mFrostShockPosition = {0.0f, 0.0f};

    Texture2D frostShockTexture = LoadTexture("assets/sprites/frostShock.png");
    int frostShockRows = 4;
    int frostShockCols = 6;
    int frostShockFrameCount = 24;
    int mECurrentFrameIndex = 0;
    float mEAnimationTime = 0.0f;
};
#endif //FROSTSCYTHE_H