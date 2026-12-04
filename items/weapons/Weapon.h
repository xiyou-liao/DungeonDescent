
#ifndef WEAPON_H
#define WEAPON_H

#include "../Item.h"
#include "../../entities/Enemy.h"
#include <string>

class Enemy;
class Weapon : public Item {
public:
    Weapon(
     const std::string& name,
     float damage,
     Texture2D* singleTexture,
     Texture2D* combinedTexture,
     float attackRange,
     float knockbackSpeed,
     float knockbackDuration
 ) ;
    // void animate(float deltaTime);
     virtual void update(float deltaTime) = 0;
     virtual void render();
     virtual void renderWeaponStatus();

    ~Weapon() override;
    Texture2D* getCombinedTexture() const;

    float getDamage() const;
    float getAttackRange() const;
    float getKnockbackSpeed() const;
    float getKnockbackDuration() const;
   // virtual void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) = 0;
    virtual void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies);
    virtual void useAbilityE(Entity* player, const std::vector<Enemy*>& enemies);
    virtual bool isDoingMovementAbility() const;
    float cashOutGoldCollectedFromSpecialAttack();
    void addGold(float loot);
    void displayGold() const {std::cout<<mGoldCollectedFromSpecialAttack<<std::endl;}
    virtual void resetCooldown() = 0;

private:
    float mAttackDamage;
    float mAttackRange;
    Vector2 mScale;
    float mKnockbackSpeed;
    float mKnockbackDuration;
    float mGoldCollectedFromSpecialAttack = 0.0f;

    Texture2D* mSingleTexture;
    Vector2 mSpriteSheetDimensions;
    bool mIsAttacking = false;
    float mCooldown = 0.0f;
    Direction mDirection;
    Texture2D* mCombinedTexture;
};

Weapon* createWeapon(WeaponID id);
#endif //WEAPON_H