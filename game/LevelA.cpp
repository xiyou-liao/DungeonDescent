//Xiyou Liao
//LevelA.cpp

#include "LevelA.h"

#include "../items/weapons/FrostScythe.h"
#include "../items/weapons/LightningFlail.h"
#include "../items/consumables/Moonshine.h"
#include "../items/consumables/Hourglass.h"

LevelA::LevelA() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

LevelA::LevelA(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelA::~LevelA() {
    shutdown();
    UnloadTexture(codingGoblinTexture);
    UnloadTexture(gymTrollTexture);
    UnloadTexture(magicLichTexture);
}

void LevelA::initialize(){
    mGameState.nextSceneID = NO_SCENE;

    //Map
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,
        mLevelData,
        "assets/backgrounds/dungeonRuinsTiles.png",
        TILE_DIMENSION,
        14, 11,
        mOrigin
    );

    mGameState.player->prepareForLevel(mGameState.map->getCoords(7,7));
    Weapon* chosenWeapon = createWeapon(mGameState.selectedWeapon);
    mGameState.player->equipWeapon(chosenWeapon);

   // srand(static_cast<unsigned int>(time(nullptr)));
    spawnCodingGoblin(80, &codingGoblinTexture);
    spawnGymTroll(15, &gymTrollTexture);
    spawnMagicLich(5, &magicLichTexture);
}

void LevelA::update(float deltaTime){
    if (mGameState.player != nullptr) {
        mGameState.player->update(deltaTime, mGameState.enemies, mGameState.map);
    }

    for (Enemy* enemy : mGameState.enemies) {
        if (enemy) enemy->update(deltaTime, mGameState.map);
    }
}

void LevelA::render(){
    ClearBackground(ColorFromHex(mBGColourHexCode));
    mGameState.map->render();

    for (size_t i = 0; i<mGameState.enemies.size(); i++) {
        if (mGameState.enemies[i] == nullptr) continue;

        mGameState.enemies[i]->render();
    }
    mGameState.player->render();
    DrawText("Press H for tutorial", 500, 850, 30, BLACK);
}

void LevelA::shutdown() {
    delete mGameState.map;
    mGameState.map = nullptr;

    for (Enemy* enemy : mGameState.enemies) {
        delete enemy;
    }
    mGameState.enemies.clear();
    mGameState.player = nullptr;
}

// void LevelA::respawn() {
//
// }
//
// void LevelA::restart() {
//
// }