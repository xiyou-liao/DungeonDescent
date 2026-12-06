#include "Missile.h"
#include "Player.h"

Missile::Missile(
    Vector2 position,
    Vector2 scale,
    float maxHealth = 1000.0f,
    float loot = 60.0f,
    float damage = 200.0f,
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
    setSpeed(400.0f);
}

Missile::~Missile() {}

void Missile::attack(Player* target) {
    if (!isAlive() || !target || !target->isAlive() || mHasHitPlayer) return;
    // setDirection(target->getPosition() - getPosition());
    // resetVelocity();
    //setAnimation(ATTACK);
    target->decreaseHealth(getDamage());
    mHasHitPlayer = true;
}

void Missile::AIActivate(Player* target, float deltaTime) {
    // std::cout << "Missile position: "
    //       << getPosition().x << ", "
    //       << getPosition().y << std::endl;
    // setVelocityDirection({1.0f, 0.0f});
    // if (!target || !target->isAlive()) return;
    //
    // float attackRange = 75.0f;
    // float distance = GetLength(getPosition() - target->getPosition());
    // if (distance < attackRange) attack(target);
}

void Missile::knockback(Vector2 sourcePosition, float speed, float duration) {}
void Missile::freeze(float deltaTime) {}

void Missile::update(float deltaTime) {
    if (!isActive()) return;
    resetVelocity();

    setVelocityDirection({1.0f, 0.0f});
    move(deltaTime);

    Player* target = getTarget();

    if (target && target->isAlive()) {
        float distance = GetLength(getPosition() - target->getPosition());

        if (distance < 40.0f) attack(target);
    }

}

void Missile::render() {
    Entity::render();
}