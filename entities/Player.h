

#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "../items/weapons/Weapon.h"
#include "Enemy.h"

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
    void update(float deltaTime, const std::vector<Enemy*>& enemies, Map* map);
    void handleMovement();
    void handleAttack(const std::vector<Enemy*>& enemies, Vector2 mousePosition);
    void render() override;
    void renderWeaponStatus() const;
    void basicAttack(Enemy* enemy);
    void handleSpecialAbilities(const std::vector<Enemy*>& enemies);

    void renderPlayerStatus() const;
    void handleInput(const std::vector<Enemy*>& enemies, Vector2 mousePosition);

    void equipWeapon(Weapon* weapon);
    float getAttackDamage() const;
    float getAttackRange() const;
    void addGold(float gold);
    void spendGold(float gold);
    void increaseWeaponStrength(int multiplier);

    // void unequipWeapon();
    ~Player();
    //void useConsumable(int itemID);
    void useAbilityR();
    void useAbilityQ();
    void decreaseHealth(float damage) override;
  //  Inventory& getInventory();
private:
    Weapon* mWeapon = nullptr;
    bool isRunning = false;
    float RDuration = 3.0f;
    float RCooldown = 5.0f;
    float mRTimeRemaining = 0.0f;
    float mRCooldownRemaining = 0.0f;
    float mRSpeed = 400.0f;

    float QCooldown = 50.0f;
    float mQCooldownRemaining = 0.0f;
    float mQHealthIncrease = 200.0f;

    float mCoinBag = 0.0f;

};


#endif //PLAYER_H