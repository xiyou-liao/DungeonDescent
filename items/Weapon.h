
#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"
#include "../entities/Enemy.h"
#include <string>

class Enemy;
class Weapon : public Item {
public:
    Weapon(
     const std::string& name,
     float damage,
     const char* singleTextureFilepath,
     const char* combinedTextureFilepath,
     float attackRange
 ) ;
    // void animate(float deltaTime);
     virtual void update(float deltaTime) = 0;
     virtual void render();
     virtual void renderWeaponStatus();

    // void attack(Direction direction);
    //
    // bool isAttacking() const;
    ~Weapon() override;
    const char* getCombinedTextureFilepath() const;

    float getDamage() const;
    float getAttackRange() const;

    virtual void useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) = 0;
    virtual void useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) = 0;

private:
    float mAttackDamage;
    float mAttackRange;
    Vector2 mScale;

    Texture2D mSingleTexture;
    Vector2 mSpriteSheetDimensions;
    bool mIsAttacking = false;
    float mCooldown = 0.0f;
    Direction mDirection;
    const char* mCombinedTextureFilepath;
};
#endif //WEAPON_H