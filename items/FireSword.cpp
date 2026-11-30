#include "FireSword.h"

using namespace std;

FireSword::FireSword(
    const std::string& name,
    float damage,
    const char* singleTextureFilepath,
    const char* combinedTextureFilepath,
    float attackRange
) : Weapon(name, damage, singleTextureFilepath,
            combinedTextureFilepath, attackRange)
{}

FireSword::~FireSword() {
    UnloadTexture(fireRingTexture);
}

void FireSword::useAbilityQ(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {

}

void FireSword::useAbilityE(Vector2 playerPosition, const std::vector<Enemy*>& enemies) {
    if (mECooldownRemaining > 0.0f) return;
    mETimeRemaining = EDuration;
    mECooldownRemaining = ECooldown;
    //cout <<"inside firesword::useAbilityE " << endl;
    mFireRingPosition = playerPosition;
    for (Enemy* enemy : enemies) {
        if (!enemy || !enemy->isAlive()) continue;

        float distance = fabs(GetLength(playerPosition - enemy->getPosition()));

        if (distance <= ERadius) {
            enemy->decreaseHealth(EDamage);
        }
    }
}

void FireSword::update(float deltaTime) {
    mETimeRemaining -= deltaTime;
    if (mETimeRemaining <= 0.0f) mETimeRemaining = 0.0f;
    mECooldownRemaining -= deltaTime;
    if (mECooldownRemaining <= 0.0f) mECooldownRemaining = 0.0f;
}

void FireSword::renderFireRing() {
    Vector2 fireRingScale = {ERadius * 2.0f, ERadius * 2.0f };
    renderObject(&fireRingTexture, &mFireRingPosition, &fireRingScale);
}

void FireSword::render() {
    if (mETimeRemaining > 0.0f) {
        renderFireRing();
    }


}

void FireSword::renderWeaponStatus() {
    DrawText(TextFormat("E Cooldown: %.0f", mECooldownRemaining), 200.0f,
        900.0f, 40, RED);
}


