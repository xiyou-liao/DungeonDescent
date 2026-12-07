

#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "../items/weapons/Weapon.h"
#include "../items/consumables/Consumable.h"

class Enemy;
class Player : public Entity {
public:
    //Player(Vector2 position, Vector2 scale, const char* textureFilePath);
    Player(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        Texture2D* texture,
        Vector2 spriteSheetDimensions
    );
    void update(float deltaTime) override;
    void update(float deltaTime, Vector2 topLeft, Vector2 bottomRight, const std::vector<Enemy*>& enemies);
    void update(float deltaTime, const std::vector<Enemy*>& enemies, Map* map);
    bool updatePlayerState(float deltaTime);
    void handleMovement(float deltaTime);
    void handleAttack(const std::vector<Enemy*>& enemies, Vector2 mousePosition);
    void render() override;
    void renderWeaponStatus() const;
    void basicAttack(Enemy* enemy);
    void handleSpecialAbilities(const std::vector<Enemy*>& enemies);
    void handleConsumableUse(const std::vector<Enemy*>& enemies);

    void renderPlayerStatus() const;
    void renderInventory() const;
    void renderEffects() const;

    void handleInput(const std::vector<Enemy*>& enemies, Vector2 mousePosition);

    void equipWeapon(Weapon* weapon);
    float getAttackDamage() const;
    float getAttackRange() const;
    void addGold(float gold);
    void spendGold(float gold);
    float getGold() const;
    void setFootstepInterval(float footsteps);

    ~Player();
    void useConsumable(int index, const std::vector<Enemy*>& enemies);
    void useAbilityR();
    void useAbilityQ();
    void decreaseHealth(float damage) override;
    bool addConsumableToInventory(Consumable* consumable);
    void updateEffects(float deltaTime);
    void applyEffect(EffectType type, float magnitude, float duration);
    float getEffectMultiplier(EffectType type) const;
    bool hasEffect(EffectType type) const;

    void resetCooldowns();

    void prepareForLevel(Vector2 spawnPosition);
    bool isDescendingStairs(Vector2 staircaseTopLeft, Vector2 staircaseBottomRight) const;
  //  Inventory& getInventory();
private:
    Weapon* mWeapon = nullptr;
    bool isRunning = false;
    float RDuration = 3.0f;
    float RCooldown = 9.0f;
    float mRTimeRemaining = 0.0f;
    float mRCooldownRemaining = 0.0f;
    float mRSpeed = 400.0f;

    float QCooldown = 30.0f;
    float mQCooldownRemaining = 0.0f;
    float mQHealthIncrease = 1500.0f;

    float mCoinBag = 0.0f;

    Sound enemyHitSound = LoadSound("assets/audio/enemyHit.wav");
    Sound playerFootsteps = LoadSound("assets/audio/footsteps.ogg");
    float mFootstepTimer = 0.0f;
    float mFootstepInterval = 0.35f;
    std::vector<std::pair<Consumable*, int>> mInventory;
    std::vector<ActiveEffect> mActiveEffects;
};


#endif //PLAYER_H