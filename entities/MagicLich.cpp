#include "MagicLich.h"
#include "Player.h"

MagicLich::MagicLich(
    Vector2 position,
    Vector2 scale,
    float maxHealth = 850.0f,
    float loot = 60.0f,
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

MagicLich::~MagicLich() {}

void MagicLich::attack(Player* target) {
    if (!isAlive() || !target || !target->isAlive() || getAnimation() == ATTACK) return;
    setDirection(target->getPosition() - getPosition());
    resetVelocity();
    setAnimation(ATTACK);
    target->applyEffect(POISON, 0.03f, 15.0f);
}

void MagicLich::AIActivate(Player* target, float deltaTime) {
    if (!target || !target->isAlive() || getAnimation() == ATTACK) return;

    float attackRange = 150.0f;
    float distance = Vector2Distance(getPosition(), target->getPosition());
    Vector2 positionDifference = target->getPosition() - getPosition();
    switch (getAIState()) {
        case IDLE:
            if (distance < 200.0f)
                 setAIState(FOLLOWING);
            break;
        case FOLLOWING:
            setDirection(positionDifference);
            if (distance > 300.0f) {
                setAIState(IDLE);
                break;
            }
            if (distance > attackRange) {
                Normalize(&positionDifference);
                setVelocityDirection(positionDifference);
            }else {
                attack(target);
                setAIState(IDLE);
                break;
            }
            break;
        default:
            break;
    }
}