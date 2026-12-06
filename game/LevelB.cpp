//Xiyou Liao
//LevelB.cpp

#include "LevelB.h"

#include "../items/weapons/FrostScythe.h"
#include "../items/weapons/LightningFlail.h"
#include "../items/consumables/Moonshine.h"
#include "../items/consumables/Hourglass.h"

LevelB::LevelB() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

LevelB::LevelB(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelB::~LevelB() {
    shutdown();
    UnloadTexture(codingGoblinTexture);
    UnloadTexture(gymTrollTexture);
    UnloadTexture(magicLichTexture);
}

void LevelB::initialize(){
    mGameState.nextSceneID = NO_SCENE;

    //Map
    mGameState.map = new Map(
        50, 50,
        mLevelData,
        "assets/backgrounds/dungeonRuinsTiles.png",
        TILE_DIMENSION,
        14, 11,
        mOrigin
    );
    Vector2 leftTile = mGameState.map->getCoords(25, 24);
    Vector2 rightTile = mGameState.map->getCoords(25, 26);

    mStaircaseTopLeft = {
        leftTile.x - TILE_DIMENSION / 2.0f,
        leftTile.y - TILE_DIMENSION / 2.0f
    };

    mStaircaseBottomRight = {
        rightTile.x + TILE_DIMENSION / 2.0f,
        rightTile.y + TILE_DIMENSION / 2.0f
    };
    mGameState.player->prepareForLevel(mGameState.map->getCoords(7,7));
    // Weapon* chosenWeapon = createWeapon(mGameState.selectedWeapon);
    // mGameState.player->equipWeapon(chosenWeapon);

    // srand(static_cast<unsigned int>(time(nullptr)));
    // spawnCodingGoblin(80, &codingGoblinTexture);
    // spawnGymTroll(17, &gymTrollTexture);
    // spawnMagicLich(5, &magicLichTexture);
}

void LevelB::update(float deltaTime){
    if (mGameState.player != nullptr) {
        mGameState.player->update(deltaTime, mGameState.enemies, mGameState.map);
    }

    for (Enemy* enemy : mGameState.enemies) {
        if (enemy) enemy->update(deltaTime, mGameState.map);
    }

    // if (mGameState.player->isDescendingStairs(mStaircaseTopLeft, mStaircaseBottomRight)) {
    //     mGameState.nextSceneID = LEVEL_B;
    // }
}

void LevelB::render(){
    ClearBackground(ColorFromHex(mBGColourHexCode));
    mGameState.map->render();

    for (size_t i = 0; i<mGameState.enemies.size(); i++) {
        if (mGameState.enemies[i] == nullptr) continue;

        mGameState.enemies[i]->render();
    }
    mGameState.player->render();

}

void LevelB::shutdown() {
    delete mGameState.map;
    mGameState.map = nullptr;

    for (Enemy* enemy : mGameState.enemies) {
        delete enemy;
    }
    mGameState.enemies.clear();
    mGameState.player = nullptr;
}