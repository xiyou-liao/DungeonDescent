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
    // UnloadTexture(codingGoblinTexture);
    // UnloadTexture(gymTrollTexture);
    // UnloadTexture(magicLichTexture);
    // UnloadTexture(chaosCrystalTexture);
    UnloadTexture(bossArenaTexture);
    UnloadTexture(missileTexture);
}

void LevelBoss::initialize(){
    mGameState.nextSceneID = NO_SCENE;

    mGameState.player->prepareForLevel({750, 830});
    // Weapon* chosenWeapon = createWeapon(mGameState.selectedWeapon);
    // mGameState.player->equipWeapon(chosenWeapon);
    //
    // srand(static_cast<unsigned int>(time(nullptr)));
    // spawnCodingGoblin(45, &codingGoblinTexture);
    // spawnGymTroll(15, &gymTrollTexture);
    // spawnMagicLich(5, &magicLichTexture);
}

void LevelBoss::update(float deltaTime){
    if (mGameState.player != nullptr) {
        mGameState.player->update(deltaTime, mArenaTopLeft, mArenaBottomRight);
    }



    mMissileTimer += deltaTime;

    if (mMissileTimer >= mMissileCooldown) {
        mMissiles.clear();
        shootMissiles();
        mMissileTimer = 0.0f;
    }
    // for (Enemy* enemy : mGameState.enemies) {
    //     if (enemy) enemy->update(deltaTime);
    // }
    // Update and remove missiles
    for (size_t i = 0; i < mMissiles.size(); i++) {
        Missile* missile = mMissiles[i];
        if (!missile->isActive()) continue;
        missile->update(deltaTime);

        if (missile->getPosition().x > mArenaBottomRight.x + 25.0f){
            missile->deactivate();
        }
    }
}

void LevelBoss::shootMissiles() {
    int minY = static_cast<int>(mArenaTopLeft.y);
    int maxY = static_cast<int>(mArenaBottomRight.y);


    for (int i = 0; i < 5; i++) {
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

}


void LevelBoss::shutdown() {
    for (Missile* missile : mMissiles) {
        delete missile;
    }

    mMissiles.clear();
    mMissileTimer = 0.0f;
    mGameState.map = nullptr;
    mGameState.player = nullptr;
}