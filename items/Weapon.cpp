#include "Weapon.h"
#include "FireSword.h"
#include "FrostScythe.h"
#include "LightningFlail.h"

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

Weapon* createWeapon(WeaponID id) {
    if (id == NO_WEAPON) return nullptr;

    if (id == FIRE_SWORD){
        WeaponTextures& textures = getWeaponTextures(id);
        return new FireSword(
            "Fire Sword",
            250.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            100.0f
        );
    }else if (id == FROST_SCYTHE){
        WeaponTextures& textures = getWeaponTextures(id);
        return new FrostScythe(
            "Frost Scythe",
            200.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            150.0f
        );
    }else if (id == LIGHTNING_FLAIL){
        WeaponTextures& textures = getWeaponTextures(id);

        return new LightningFlail(
            "Lightning Flail",
            300.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            170.0f
        );
    }
}

