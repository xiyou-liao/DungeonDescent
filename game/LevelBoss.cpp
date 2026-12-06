//Xiyou Liao
//LevelBoss.cpp

#include "LevelBoss.h"

#include "../items/weapons/FrostScythe.h"
#include "../items/weapons/LightningFlail.h"
#include "../items/consumables/Moonshine.h"
#include "../items/consumables/Hourglass.h"

LevelBoss::LevelBoss() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

LevelBoss::LevelBoss(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelBoss::~LevelBoss() {
    shutdown();
    UnloadTexture(codingGoblinTexture);
    UnloadTexture(gymTrollTexture);
    UnloadTexture(magicLichTexture);
    UnloadTexture(bossArenaTexture);
    UnloadTexture(missileTexture);
    UnloadTexture(crystalTexture);
}

void LevelBoss::initialize(){
    mGameState.nextSceneID = NO_SCENE;

    mGameState.player->prepareForLevel({750, 830});

    Vector2 crystalPosition = {
        (mArenaTopLeft.x + mArenaBottomRight.x) / 2.0f,
        (mArenaTopLeft.y + mArenaBottomRight.y) / 2.0f
    };
    ChaosCrystal* chaosCrystal = new ChaosCrystal(
        crystalPosition, {200.0f, 200.0f}, 10000.0f, 1000000.0f, 0.0f, &crystalTexture, {1, 1}
    );
    mGameState.enemies.push_back(chaosCrystal);
}

void LevelBoss::update(float deltaTime){
    if (mGameState.player != nullptr) {
        mGameState.player->update(deltaTime, mArenaTopLeft, mArenaBottomRight, mGameState.enemies);
    }
    mCrystalChargingAmount += deltaTime;
    if (mCrystalChargingAmount >= mMaxCrystalCharge) {
        mGameState.nextSceneID = LOSE;
    }
    if (mGameState.enemies[0]->getHealth() <= 0.0f) {
        mGameState.nextSceneID = WIN;
    }

    mMissileTimer += deltaTime;
    if (mMissileTimer >= mMissileCooldown) {
        for (Missile* missile : mMissiles) {
            delete missile;
        }
        mMissiles.clear();
        shootMissiles();
        mMissileTimer = 0.0f;
    }
    for (size_t i = 0; i < mMissiles.size(); i++) {
        Missile* missile = mMissiles[i];
        if (!missile->isActive()) continue;
        missile->update(deltaTime);

        if (missile->getPosition().x > mArenaBottomRight.x + 25.0f){
            missile->deactivate();
        }
    }

    mCrystalTimer += deltaTime;
    Enemy* crystal = mGameState.enemies[0];
    if (mCrystalTimer >= mCrystalMaxTimer + mCrystalCooldown) {
        mCrystalTimer = 0.0f;
    }
    if (crystal->isAlive()) {
        if (mCrystalTimer < mCrystalMaxTimer) {
            crystal->activate();
        } else {
            crystal->deactivate();
            int minY = static_cast<int>(mArenaTopLeft.y);
            int maxY = static_cast<int>(mArenaBottomRight.y);
            float crystalY = minY + rand() % (maxY - minY + 1);
            int minX = static_cast<int>(mArenaTopLeft.x);
            int maxX = static_cast<int>(mArenaBottomRight.x);
            float crystalX = minX + rand() % (maxX - minX + 1);
            Vector2 spawnPosition = {crystalX, crystalY};
            crystal->setPosition(spawnPosition);
            spawnCodingGoblin(10, &codingGoblinTexture);
            spawnGymTroll(4, &gymTrollTexture);
            spawnMagicLich(1, &magicLichTexture);
        }
    }
}

void LevelBoss::shootMissiles() {
    int minY = static_cast<int>(mArenaTopLeft.y);
    int maxY = static_cast<int>(mArenaBottomRight.y);

    for (int i = 0; i < 7; i++) {
        float missileY = minY + rand() % (maxY - minY + 1);
        Vector2 spawnPosition = {mArenaTopLeft.x, missileY};
        Missile* missile = new Missile(
            spawnPosition,
            {100.0f, 100.0f},
            1000.0f,
            0.0f,
            200.0f,
            &missileTexture,
            {1, 1}
        );
        missile->setSpeed(400.0f);
        missile->setTarget(mGameState.player);
        mMissiles.push_back(missile);
    }
}

void LevelBoss::render(){
    ClearBackground(ColorFromHex(mBGColourHexCode));
    Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
    renderObject(&bossArenaTexture, &ORIGIN, &scale);
    mGameState.player->render();
    for (Missile* missile : mMissiles) {
        missile->render();
    }
    for (Enemy* enemy : mGameState.enemies) {
        enemy->render();
    }

}


void LevelBoss::shutdown() {
    for (Missile* missile : mMissiles) {
        delete missile;
    }

    mMissiles.clear();
    mMissileTimer = 0.0f;
    for (Enemy* enemy : mGameState.enemies) {
        delete enemy;
    }
    mGameState.enemies.clear();
    mCrystalTimer = 0.0f;
    mGameState.map = nullptr;
    mGameState.player = nullptr;
}