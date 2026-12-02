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
        float attackRange
    ) ;

    ~FrostScythe() override;
    void render() override;
    void renderWeaponStatus() override;
  //  void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void update(float deltaTime) override;
    void animateFireStorm(float deltaTime);
    void renderIceShock();

private:

    float EDamage = 5.0f;
    float ERadius = 400.0f;
    float EDuration = 8.0f;
    float ECooldown = 25.0f;
    float mETimeRemaining = 0.0f;
    float mECooldownRemaining = 0.0f;

    Vector2 mFireStormPosition = {0.0f, 0.0f};

  //  Texture2D fireStormTexture = LoadTexture("assets/fireStorm.png");
    int fireStormRows = 4;
    int fireStormCols = 6;
    int fireStormFrameCount = 24;
    int mECurrentFrameIndex = 0;
    float mEAnimationTime = 0.0f;
};
#endif //FROSTSCYTHE_H