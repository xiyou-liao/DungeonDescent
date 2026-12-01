#include "Weapon.h"

#ifndef FIRESWORD_H
#define FIRESWORD_H

class FireSword : public Weapon{
public:
    FireSword(
        const std::string& name,
        float damage,
        Texture2D* singleTexture,
        Texture2D* combinedTexture,
        float attackRange
    ) ;

    ~FireSword() override;
    void render() override;
    void renderWeaponStatus() override;
    void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) override;
    void update(float deltaTime) override;
    void renderFireRing();
private:

    float EDamage = 75.0f;
    float ERadius = 150.0f;
    float EDuration = 1.0f;
    float ECooldown = 20.0f;
    float mETimeRemaining = 0.0f;
    float mECooldownRemaining = 0.0f;
    Vector2 mFireRingPosition = {0.0f, 0.0f};

    // float QDashLength = 50.0f;
    // float QDamage = 40.0f;
    // float QDuration = 5.0f;
    // float QCooldown = 10.0f;
    // float mQTimeRemaining = 0.0f;
    // float mQCooldownRemaining = 0.0f;


    Texture2D fireRingTexture = LoadTexture("assets/flameRing.png");
};
#endif //FIRESWORD_H