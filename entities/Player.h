

#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "../items/Weapon.h"
#include "Enemy.h"

class Player : public Entity {
public:
    //Player(Vector2 position, Vector2 scale, const char* textureFilePath);
    Player(
        Vector2 position,
        Vector2 scale,
        float maxHealth,
        const char* textureFilePath,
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

    void handleInput(const std::vector<Enemy*>& enemies, Vector2 mousePosition);

    void equipWeapon(Weapon* weapon);
    float getAttackDamage() const;
    float getAttackRange() const;

    // void unequipWeapon();
    ~Player();
    //void useConsumable(int itemID);


  //  Inventory& getInventory();
private:
    Weapon* mWeapon = nullptr;

    Vector2 mDashDirection = {0.0f, 0.0f};
    float mDashTimeRemaining = 0.0f;
    float mDashSpeed = 500.0f;

};


#endif //PLAYER_H