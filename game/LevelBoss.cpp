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
    UnloadMusicStream(mBGM);
}

void LevelBoss::initialize(){
    mGameState.nextSceneID = NO_SCENE;
    mBGM = LoadMusicStream("assets/audio/Burnt_Spirit.mp3");
    mBGM.looping = true;
    SetMusicVolume(mBGM, 0.2f);
    PlayMusicStream(mBGM);

    mGameState.player->prepareForLevel({750, 830});

    Vector2 crystalPosition = getRandomPosition();
    ChaosCrystal* chaosCrystal = new ChaosCrystal(
        crystalPosition, {200.0f, 200.0f}, 10000.0f, 1000000.0f, 0.0f, &crystalTexture, {1, 1}
    );
    mGameState.enemies.push_back(chaosCrystal);
}

void LevelBoss::update(float deltaTime){
    UpdateMusicStream(mBGM);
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
        } else if (crystal->isActive()){
            crystal->deactivate();
            crystal->setPosition(getRandomPosition());

            spawnEnemies();
        }
    }
    for (Enemy* enemy : mGameState.enemies) {
        if (!enemy || !enemy->isActive() || !enemy->isAlive()) continue;
        if (enemy == crystal) continue;
        enemy->update(deltaTime);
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
    //render crystal health and charging amount
    if (!mGameState.enemies.empty()) {
        DrawText("Crystal Health", 10.0f, 50.0f, 30, RED );
        mGameState.enemies[0]->renderHealthBar(
            {100.0f, 50.0f},
            {600.0f, 30.0f}, RED
        );

        DrawText("Crystal Charge", 10.0f, 90.0f, 30, YELLOW );
        float healthPercentage = mCrystalChargingAmount / mMaxCrystalCharge;
        //entire charging bar
        DrawRectangle(
            100.0f, 90.0f,
            600.0f, 30.0f,
            DARKGRAY
        );
        //remaining health
        DrawRectangle(
        100.0f, 90.0f,
            600.0f * healthPercentage, 30.0f,
            YELLOW
        );

        DrawRectangleLines(
        100.0f, 90.0f,
        600.0f, 30.0f,
            WHITE
        );
    }
}

Vector2 LevelBoss::getRandomPosition() {
    int minX = static_cast<int>(mArenaTopLeft.x + 50.0f);
    int maxX = static_cast<int>(mArenaBottomRight.x - 50.0f);

    int minY = static_cast<int>(mArenaTopLeft.y + 50.0f);
    int maxY = static_cast<int>(mArenaBottomRight.y - 50.0f);

    float Y = minY + rand() % (maxY - minY + 1);
    float X = minX + rand() % (maxX - minX + 1);
    Vector2 spawnPosition = {X, Y};
    return spawnPosition;
}

void LevelBoss::spawnEnemies() {
    for (int i = 0; i < 2; i++) {
        GymTroll* gymTroll = new GymTroll(
            getRandomPosition(),
            {100.0f, 100.0f},
            470.0f,
            82.0f,
            76.0f,
            &gymTrollTexture,
            {8, 8}
        );
        gymTroll->setSpeed(170.0f);
        gymTroll->setTarget(mGameState.player);
        mGameState.enemies.push_back(gymTroll);
    }
    for (int i = 0; i < 4; i++) {
        CodingGoblin* goblin = new CodingGoblin(
            getRandomPosition(),
            {80.0f, 80.0f},
            200.0f,
            15.0f,
            20.0f,
            &codingGoblinTexture,
            {8, 8}
        );
        goblin->setTarget(mGameState.player);
        goblin->setSpeed(230.0f);
        mGameState.enemies.push_back(goblin);
    }
    MagicLich* magicLich = new MagicLich(
            getRandomPosition(),
            {100.0f, 100.0f},
            800.0f,
            82.0f,
            210.0f,
            &magicLichTexture,
            {8, 8}
        );
    magicLich->setSpeed(300.0f);
    magicLich->setTarget(mGameState.player);
    mGameState.enemies.push_back(magicLich);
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