#include "ChaosCrystal.h"
#include "Player.h"

ChaosCrystal::ChaosCrystal(
    Vector2 position,
    Vector2 scale,
    float maxHealth = 8000.0f,
    float loot = 15000000.0f,
    float damage = 100.0f,
    Texture2D* texture = {},
    Vector2 spriteSheetDimensions = {8, 8}
): Enemy(position, scale, maxHealth, loot, damage, texture, spriteSheetDimensions,
    {
      {DOWN,  {0}},
      {UP,    {0}},
      {LEFT,  {0}},
      {RIGHT, {0}}
      },
      {
      {DOWN,  {0}},
      {UP,    {0}},
      {LEFT,  {0}},
      {RIGHT, {0}}
      }
    ) {
    setSpeed(0.0f);
}

ChaosCrystal::~ChaosCrystal() {}

void ChaosCrystal::attack(Player* target) {
    // if (!isAlive() || !target || !target->isAlive() || getAnimation() == ATTACK) return;
    // setDirection(target->getPosition() - getPosition());
    // resetVelocity();
    // setAnimation(ATTACK);
    // target->applyEffect(POISON, 0.03f, 15.0f);
}

void ChaosCrystal::AIActivate(Player* target, float deltaTime) {
    // if (!target || !target->isAlive() || getAnimation() == ATTACK) return;

}


void ChaosCrystal::knockback(Vector2 sourcePosition, float speed, float duration) {}
void ChaosCrystal::freeze(float deltaTime) {}
