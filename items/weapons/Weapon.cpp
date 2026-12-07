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
    float attackRange,
    float knockbackSpeed,
    float knockbackDuration
) :
    Item(name, combinedTexture),
    mAttackDamage(damage),
    mSingleTexture(singleTexture),
    mCombinedTexture(combinedTexture),
    mAttackRange(attackRange),
    mKnockbackSpeed(knockbackSpeed),
    mKnockbackDuration(knockbackDuration) {}

float Weapon::getDamage() const {
    return mAttackDamage;
}

float Weapon::getAttackRange() const {
    return mAttackRange;
}

float Weapon::getKnockbackSpeed() const {
    return mKnockbackSpeed;
}

float Weapon::getKnockbackDuration() const {
    return mKnockbackDuration;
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
            300.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            100.0f,
            300.0f,
            0.15f
        );
    }else if (id == FROST_SCYTHE){
        WeaponTextures& textures = getWeaponTextures(id);
        return new FrostScythe(
            "Frost Scythe",
            350.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            150.0f,
            450.0f,
            0.15f
        );
    }else if (id == LIGHTNING_FLAIL){
        WeaponTextures& textures = getWeaponTextures(id);

        return new LightningFlail(
            "Lightning Flail",
            270.0f,
            &textures.singleTexture,
            &textures.combinedTexture,
            170.0f,
            600.0f,
            0.20f
        );
    }
    return nullptr;
}

float Weapon::cashOutGoldCollectedFromSpecialAttack() {
    float gold = mGoldCollectedFromSpecialAttack;
    mGoldCollectedFromSpecialAttack = 0.0f;
    return gold;
}

void Weapon::addGold(float loot) {
    mGoldCollectedFromSpecialAttack += loot;
}


