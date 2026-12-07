#include "Player.h"
#include "Enemy.h"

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
    ) {
    SetSoundVolume(enemyHitSound, 0.2f);
    SetSoundVolume(playerFootsteps, 0.3f);
}

Player::~Player() {
    delete mWeapon;
    mWeapon = nullptr;
    for (auto& item : mInventory) {
        delete item.first;
    }

    mInventory.clear();
    UnloadSound(enemyHitSound);
    UnloadSound(playerFootsteps);
}
void Player::handleMovement(float deltaTime) {
    resetVelocity();
    if (IsKeyDown(KEY_W)) moveUp();
    if (IsKeyDown(KEY_S)) moveDown();
    if (IsKeyDown(KEY_A)) moveLeft();
    if (IsKeyDown(KEY_D)) moveRight();
    normalizeVelocity();

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_S) ||
       IsKeyDown(KEY_A) || IsKeyDown(KEY_D)) {

        mFootstepTimer -= deltaTime;

        if (mFootstepTimer <= 0.0f) {
            PlaySound(playerFootsteps);
            mFootstepTimer = mFootstepInterval;
        }
       }
    else {
        mFootstepTimer = 0.0f;
    }
}

bool Player::isDescendingStairs(Vector2 staircaseTopLeft, Vector2 staircaseBottomRight) const {
    if (!isAlive()) return false;
    if (getPosition().x >= staircaseTopLeft.x && getPosition().x <= staircaseBottomRight.x) {
        if (getPosition().y <= staircaseBottomRight.y && getPosition().y >= staircaseTopLeft.y) {
            return true;
        }
    }
    return false;
}
void Player::update(float deltaTime) {

}
void Player::update(float deltaTime, const vector<Enemy*>& enemies, Map* map) {
    if (!updatePlayerState(deltaTime)) return;

    std::vector<Entity*> collidableEntities;

    for (Enemy* enemy : enemies) {
        collidableEntities.push_back(enemy);
    }

    move(deltaTime, map, collidableEntities);
    //PlaySound(playerFootsteps);
    animate(deltaTime);
}
void Player::update(float deltaTime, Vector2 topLeft, Vector2 bottomRight, const std::vector<Enemy*>& enemies) {
    if (!updatePlayerState(deltaTime)) return;

    std::vector<Entity*> collidableEntities;

    for (Enemy* enemy : enemies) {
        collidableEntities.push_back(enemy);
    }

    move(deltaTime, topLeft, bottomRight, collidableEntities);
   // PlaySound(playerFootsteps);
    animate(deltaTime);
}

bool Player::updatePlayerState(float deltaTime) {
    if (!isAlive()) return false;
    increaseHealth(0.015);
    if (hasEffect(POISON)) decreaseHealth(getEffectMultiplier(POISON));
    if (mWeapon) mWeapon->update(deltaTime);
    if (mWeapon && mWeapon->isDoingMovementAbility()) {
        resetVelocity();
        return false;
    }

    mRTimeRemaining -= deltaTime;
    if (mRTimeRemaining <= 0.0f) {
        mRTimeRemaining = 0.0f;
        setSpeed(DEFAULT_SPEED);
        setFootstepInterval(0.35f);
    }
    mRCooldownRemaining -= deltaTime;
    if (mRCooldownRemaining <= 0.0f) mRCooldownRemaining = 0.0f;

    mQCooldownRemaining -= deltaTime;
    if (mQCooldownRemaining <= 0.0f) mQCooldownRemaining = 0.0f;

    updateEffects(deltaTime);
    handleMovement(deltaTime);

    return true;
}
void Player::updateEffects(float deltaTime) {
    for (size_t i = 0; i < mActiveEffects.size();) {
        mActiveEffects[i].timeRemaining -= deltaTime;

        if (mActiveEffects[i].timeRemaining <= 0.0f) {
            mActiveEffects.erase(mActiveEffects.begin() + i);
        }else {
            i++;
        }
    }
}

void Player::applyEffect(EffectType type, float value, float duration) {
    if (duration <= 0.0f || type == NO_EFFECT) return;

    for (ActiveEffect& effect : mActiveEffects) {
        if (effect.type == type) {
            effect.value = value;
            effect.timeRemaining = duration;
            return;
        }
    }
    mActiveEffects.push_back({type, value, duration});
}

void Player::equipWeapon(Weapon* weapon) {
    if (!weapon || mWeapon == weapon) return;
    delete mWeapon;

    mWeapon = weapon;
    setTexture(mWeapon->getCombinedTexture());
}

void Player::basicAttack(Enemy* enemy) {
    if (!mWeapon || !isAlive() || !enemy || !enemy->isAlive() || !enemy->isActive() || getAnimation() == ATTACK) return;
    float distance = GetLength(getPosition() - enemy->getPosition());
    if (distance <= getAttackRange()) {
        setDirection(enemy->getPosition() - getPosition());
        setAnimation(ATTACK);
        enemy->decreaseHealth(getAttackDamage());
        enemy->knockback(getPosition(), mWeapon->getKnockbackSpeed(), mWeapon->getKnockbackDuration());
        PlaySound(enemyHitSound);
    }
}

void Player::handleInput(const std::vector<Enemy*>& enemies, Vector2 mousePosition) {
    if (!isAlive()) return;
    if (!mWeapon) return;
    handleAttack(enemies, mousePosition);
    handleSpecialAbilities(enemies);
    addGold(mWeapon->cashOutGoldCollectedFromSpecialAttack());
    handleConsumableUse(enemies);
}

void Player::handleAttack(const vector<Enemy*>& enemies, Vector2 mousePosition) {

    if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT) || !isAlive() || !mWeapon || getAnimation() == ATTACK) return;

    for (Enemy* enemy : enemies) {
      //  cout << "checking enemy" << endl;
        if (!enemy || !enemy->isAlive() || !enemy->isActive()) continue;
        if (isMouseClickedOnEntity(mousePosition, enemy)) {
          //  cout << "mouse clicked on entity" << endl;
            basicAttack(enemy);
            if (enemy->getHealth() <= 0.0f) addGold(enemy->getLoot());
            break;
        }
    }

}

float Player::getAttackDamage() const {
    float damage = 5.0f;
    if (mWeapon) damage = mWeapon->getDamage();
    return damage * getEffectMultiplier(STRENGTH_BOOST);

}

float Player::getEffectMultiplier(EffectType type) const {
    for (const ActiveEffect& effect : mActiveEffects) {
        if (effect.type == type) {
            return effect.value;
        }
    }
    return 1.0f;
}

bool Player::hasEffect(EffectType type) const {
    for (const ActiveEffect& effect : mActiveEffects) {
        if (effect.type == type) return true;
    }
    return false;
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
void Player::handleConsumableUse(const std::vector<Enemy*>& enemies) {
    for (size_t i = 0; i < mInventory.size(); i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            useConsumable(i, enemies);
        }
    }
}

void Player::useAbilityR() {
    if (mRCooldownRemaining > 0.0f) return;
    mRTimeRemaining = RDuration;
    mRCooldownRemaining = RCooldown;
    setSpeed(mRSpeed);
    setFootstepInterval(0.20f);
}

void Player::useAbilityQ() { //maybe screen flashes green for a bit
    if (mQCooldownRemaining > 0.0f) return;
    mQCooldownRemaining = QCooldown;
    increaseHealth(mQHealthIncrease);
}
void Player::render() {
    Entity::render();

    Vector2 barScale = {60.0f, 6.0f};

    Vector2 barPosition = {
        getPosition().x - barScale.x / 2.0f,
        getPosition().y - getScale().y / 2.0f - barScale.y - 10.0f
    };

    renderHealthBar(barPosition, barScale, GREEN);
    if (isAlive() && mWeapon) mWeapon->render();
}

void Player::renderPlayerStatus() const {
    if (!isAlive()) return;

    if (mRCooldownRemaining > 0.0f) {
        DrawText(TextFormat("R: %.1fs", mRCooldownRemaining), 360.0f,
        950.0f, 30, RED);
    }

    if (mQCooldownRemaining > 0.0f) {
        DrawText(TextFormat("Q: %.1fs", mQCooldownRemaining), 20.0f,
        950.0f, 30, RED);
    }

    const char* goldText = TextFormat("Gold: %.0f", mCoinBag);
    DrawText(
        goldText,
        (SCREEN_WIDTH - MeasureText(goldText, 30)) / 2,
        950, 30, GOLD
    );
}

void Player::renderWeaponStatus() const {
    if (isAlive() && mWeapon) mWeapon->renderWeaponStatus();
}

void Player::renderInventory() const {
    float desiredHeight = 60.0f;
    float spacing = 85.0f;

    for (size_t i = 0; i < mInventory.size(); i++) {
        Consumable* item = mInventory[i].first;
        int quantity = mInventory[i].second;

        Texture2D texture = item->getTexture();
        float ratio = static_cast<float>(texture.width) / texture.height;
        float desiredWidth = desiredHeight * ratio;

        Vector2 position = {
            SCREEN_WIDTH - 75.0f,
            200.0f + spacing * i
        };
        Vector2 scale = {desiredWidth, desiredHeight};
        Rectangle slotArea = {
            position.x - 60.0f,
            position.y - 40.0f,
            120.0f, 80.0f
        };
        if (quantity <= 0) {
            DrawRectangleRec(slotArea, RED);
        }else DrawRectangleRec(slotArea, LIGHTGRAY);

        DrawRectangleLinesEx(slotArea, 2.0f, BLACK);

        renderObject(&texture, &position, &scale);

        // Hotkey
        DrawText(
            TextFormat("%d", i + 1),
            position.x - 50.0f,
            position.y - 10.0f,
            20, BLACK
        );

        // Quantity
        DrawText(
            TextFormat("x%d", quantity),
            position.x + 25.0f,
            position.y - 10.0f,
            20, BLACK
        );
    }
}

void Player::renderEffects() const {
    float spacing = 40.0f;
    for (size_t i = 0; i < mActiveEffects.size(); i++) {
        ActiveEffect effect = mActiveEffects[i];
        Color color;
        std::string effectName;
        switch (effect.type) {
            case (STRENGTH_BOOST):
                effectName = "STRENGTH";
                color = RED;
                break;
            case (BLINDNESS):
                effectName = "BLINDNESS";
                color = BLUE;
                break;
            case (POISON):
                effectName = "POISON";
                color = GREEN;
                break;
            default:
                break;
        }

        DrawText(TextFormat("%s: %.1fs", effectName.c_str(), effect.timeRemaining),
            1000.0f, 10.0f + spacing * i,
            30, color
        );
    }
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

float Player::getGold() const {
    return mCoinBag;
}

void Player::setFootstepInterval(float footsteps) {
    mFootstepInterval = footsteps;
}


bool Player::addConsumableToInventory(Consumable* consumable) {
    if (!consumable) return false;

    for (pair<Consumable*, int>& item : mInventory) {
        if (item.first && item.first->getConsumableID() == consumable->getConsumableID()) {
            item.second++;
            return true;
        }
    }
    if (mInventory.size() >= 9) return false; //max inventory size is 9
    mInventory.push_back({consumable, 1});
    return true;
}

void Player::useConsumable(int index, const std::vector<Enemy*>& enemies) {
    if (index < 0 || index >= mInventory.size()) return;
    pair<Consumable*, int>& item = mInventory[index];
    if (!item.first || item.second <= 0) return;
    item.first->use(this, enemies);
    item.second--;
}

void Player::resetCooldowns() {
    mQCooldownRemaining = 0.0f;
    mRCooldownRemaining = 0.0f;
    if (mWeapon) mWeapon->resetCooldown();
}

void Player::prepareForLevel(Vector2 spawnPosition) {
    setPosition(spawnPosition);
    resetVelocity();
    setAnimation(WALK);
    setDirection(DOWN);
}