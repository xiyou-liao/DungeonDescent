#include "Weapon.h"

using namespace std;

Weapon::Weapon(
    const std::string& name,
    float damage,
    Texture2D* singleTexture,
    Texture2D* combinedTexture,
    float attackRange
) :
    Item(name, combinedTexture),
    mAttackDamage{damage},
    mSingleTexture{singleTexture},
    mCombinedTexture{combinedTexture},
    mAttackRange(attackRange)
{}

float Weapon::getDamage() const {
    return mAttackDamage;
}
float Weapon::getAttackRange() const {
    return mAttackRange;
}


Weapon::~Weapon() {}
Texture2D* Weapon::getCombinedTexture() const {return mCombinedTexture;}

void Weapon::render() {}

void Weapon::renderWeaponStatus() {}

bool Weapon::isDoingMovementAbility() const {
    return false;
}

void Weapon::useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {}

void Weapon::useAbilityE(Entity *player, const std::vector<Enemy *> &enemies) {
    if (!player) return;
    useAbilityE(player->getPosition(), enemies);
}

