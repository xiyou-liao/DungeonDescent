#include "SystemAI.h"
#include "Player.h"

SystemAI::SystemAI(
    Vector2 position,
    Vector2 scale,
    float maxHealth = 8000.0f,
    float loot = 15000000.0f,
    float damage = 100.0f,
    Texture2D* texture = {},
    Vector2 spriteSheetDimensions = {8, 8}
): Enemy(position, scale, maxHealth, loot, damage, texture, spriteSheetDimensions,
          {
              {DOWN, {0, 1, 2, 3, 4, 5, 6, 7}},
              {UP, {8, 9, 10, 11, 12, 13, 14, 15}},
              {LEFT, {16, 17, 18, 19, 20, 21, 22, 23}},
              {RIGHT, {24, 25, 26, 27, 28, 29, 30, 31}}
          },
          {
              {DOWN, {32, 33, 34, 35, 36, 37, 38, 39}},
              {UP, {40, 41, 42, 43, 44, 45, 46, 47}},
              {LEFT, {48, 49, 50, 51, 52, 53, 54, 55}},
              {RIGHT, {56, 57, 58, 59, 60, 61, 62, 63}}
          }
    ) {
    setSpeed(100.0f);
}

SystemAI::~SystemAI() {}

void SystemAI::attack(Player* target) {
    if (!isAlive() || !target || !target->isAlive() || getAnimation() == ATTACK) return;
    setDirection(target->getPosition() - getPosition());
    resetVelocity();
    setAnimation(ATTACK);
    target->applyEffect(POISON, 0.03f, 15.0f);
}

void SystemAI::AIActivate(Player* target, float deltaTime) {
    if (!target || !target->isAlive() || getAnimation() == ATTACK) return;

}

void SystemAI::shootProjectile(float deltaTime) {

}
