#include "Player.h"

using namespace std;

Player::Player(
    Vector2 position,
    Vector2 scale,
    float maxHealth = 1000.0f,
    Texture2D* texture = {},
    Vector2 spriteSheetDimensions = {8, 8}
): Entity(position, scale, maxHealth, texture, spriteSheetDimensions,
          {
              {DOWN, {0, 1, 2, 3, 4, 5, 6, 7}},
              {UP, {16, 17, 18, 19, 20, 21, 22, 23}},
              {LEFT, {32, 33, 34, 35, 36, 37, 38, 39}},
              {RIGHT, {48, 49, 50, 51, 52, 53, 54, 55}}
          },
          {
              {DOWN, {8, 9, 10, 11, 12, 13, 14, 15}},
              {UP, {24, 25, 26, 27, 28, 29, 30, 31}},
              {LEFT, {40, 41, 42, 43, 44, 45, 46, 47}},
              {RIGHT, {56, 57, 58, 59, 60, 61, 62, 63}}
          }
    ) {}

Player::~Player() {
    delete mWeapon;
}
void Player::handleMovement() {
    resetVelocity();
    if (IsKeyDown(KEY_W)) moveUp();
    if (IsKeyDown(KEY_S)) moveDown();
    if (IsKeyDown(KEY_A)) moveLeft();
    if (IsKeyDown(KEY_D)) moveRight();
    normalizeVelocity();
}
void Player::update(float deltaTime) {
    // if (!isAlive()) return;
    // if (mWeapon) mWeapon->update(deltaTime);
    // if (getAnimation() == ATTACK) resetVelocity();
    // else handleMovement();
    //
    // move(deltaTime);
    // animate(deltaTime);
}

void Player::update(float deltaTime, const vector<Enemy*>& enemies, Map* map) {
    if (!isAlive()) return;
    increaseHealth(0.05);
    if (mWeapon) mWeapon->update(deltaTime);
    if (mWeapon && mWeapon->isDoingMovementAbility()) {
        resetVelocity();
        return;
    }
    handleMovement();
    mRTimeRemaining -= deltaTime;
    if (mRTimeRemaining <= 0.0f) {
        mRTimeRemaining = 0.0f;
        setSpeed(DEFAULT_SPEED);
    }
    mRCooldownRemaining -= deltaTime;
    if (mRCooldownRemaining <= 0.0f) mRCooldownRemaining = 0.0f;

    mQCooldownRemaining -= deltaTime;
    if (mQCooldownRemaining <= 0.0f) mQCooldownRemaining = 0.0f;

    std::vector<Entity*> collidableEntities;

    for (Enemy* enemy : enemies) {
        collidableEntities.push_back(enemy);
    }
    move(deltaTime, map, collidableEntities);
    animate(deltaTime);
}
void Player::equipWeapon(Weapon* weapon) {
    if (weapon) {
        setTexture(weapon->getCombinedTexture());
        mWeapon = weapon;
    }
}

void Player::basicAttack(Enemy* enemy) {
    if (!mWeapon || !isAlive() || !enemy || !enemy->isAlive() || getAnimation() == ATTACK) return;
    float distance = GetLength(getPosition() - enemy->getPosition());
    if (distance <= getAttackRange()) {
        setDirection(enemy->getPosition() - getPosition());
        setAnimation(ATTACK);
        enemy->decreaseHealth(getAttackDamage());
        enemy->knockback(getPosition(), mWeapon->getKnockbackSpeed(), mWeapon->getKnockbackDuration());
        //if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());
    }
}

void Player::handleInput(const std::vector<Enemy*>& enemies, Vector2 mousePosition) {
    if (!isAlive()) return;
    if (!mWeapon) return;
    handleAttack(enemies, mousePosition);
    handleSpecialAbilities(enemies);
    addGold(mWeapon->cashOutGoldCollectedFromSpecialAttack());
}

void Player::handleAttack(const vector<Enemy*>& enemies, Vector2 mousePosition) {

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT) || !isAlive() || !mWeapon || getAnimation() == ATTACK) return;


    for (Enemy* enemy : enemies) {
      //  cout << "checking enemy" << endl;
        if (!enemy || !enemy->isAlive()) continue;
        if (isMouseClickedOnEntity(mousePosition, enemy)) {
          //  cout << "mouse clicked on entity" << endl;
            basicAttack(enemy);
            if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());
            break;
        }
    }

}

float Player::getAttackDamage() const {
    if (mWeapon) return mWeapon->getDamage();
    return 5.0f;
}
float Player::getAttackRange() const {
    if (mWeapon) return mWeapon->getAttackRange();
    return 30.0f;
}

void Player::handleSpecialAbilities(const std::vector<Enemy *> &enemies) {
    if (!mWeapon) return;
    if (IsKeyPressed(KEY_E)) {
        mWeapon->useAbilityE(this, enemies);
    }
    if (IsKeyPressed(KEY_R)) {
        useAbilityR();
    }
    if (IsKeyPressed(KEY_Q)) {
        useAbilityQ();
    }
}

void Player::useAbilityR() {
    if (mRCooldownRemaining > 0.0f) return;
    mRTimeRemaining = RDuration;
    mRCooldownRemaining = RCooldown;
    setSpeed(mRSpeed);
}

void Player::useAbilityQ() { //maybe screen flashes green for a bit
    if (mQCooldownRemaining > 0.0f) return;
    mQCooldownRemaining = QCooldown;
    increaseHealth(mQHealthIncrease);
}
void Player::render() {
    Entity::render();
    if (isAlive() && mWeapon) mWeapon->render();
}

void Player::renderPlayerStatus() const {
    if (!isAlive()) return;
    DrawText(TextFormat("R Cooldown: %.0f", mRCooldownRemaining), 0.0f,
        900.0f, 30, RED);

    DrawText(TextFormat("Q Cooldown: %.0f", mQCooldownRemaining), 0.0f,
        700.0f, 30, RED);

    DrawText(TextFormat("Gold: %.0f", mCoinBag), 0.0f,
        200.0f, 30, YELLOW);

}

void Player::renderWeaponStatus() const {
    if (isAlive() && mWeapon) mWeapon->renderWeaponStatus();
}

void Player::decreaseHealth(float damage) {
    if (mWeapon && mWeapon->isDoingMovementAbility()) return;
    Entity::decreaseHealth(damage);
}

void Player::addGold(float gold) {
    mCoinBag += gold;
}
void Player::spendGold(float gold) {
    mCoinBag -= gold;
}

void Player::increaseWeaponStrength(int multiplier) {
    mWeapon->
}
