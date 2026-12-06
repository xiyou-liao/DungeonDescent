
#ifndef FIRESWORD_H
#define FIRESWORD_H

#include "Weapon.h"

class FireSword : public Weapon{
public:
    FireSword(
        const std::string& name,
        float damage,
        Texture2D* singleTexture,
        Texture2D* combinedTexture,
        float attackRange,
        float knockbackSpeed,
        float knockbackDuration
    );

    ~FireSword() override;
    void render() override;
    void renderWeaponStatus() override;
 //   void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void update(float deltaTime) override;
    void animateFireStorm(float deltaTime);
    void renderFireStorm();
    void resetCooldown();

private:

    float EDamage = 250.0f;
    float ERadius = 200.0f;
    float EDuration = 1.5f;
    float ECooldown = 20.0f;
    float mETimeRemaining = 0.0f;
    float mECooldownRemaining = 0.0f;
    Vector2 mFireStormPosition = {0.0f, 0.0f};

    Texture2D fireStormTexture = LoadTexture("assets/sprites/fireStorm.png");
    int fireStormRows = 4;
    int fireStormCols = 6;
    int fireStormFrameCount = 24;
    int mECurrentFrameIndex = 0;
    float mEAnimationTime = 0.0f;
};
#endif //FIRESWORD_H