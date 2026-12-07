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

    UnloadMusicStream(mBGM);
}

void LevelA::initialize(){
    mGameState.nextSceneID = NO_SCENE;
    //credit to Kevin MacLeod's "Leaving Home"
    mBGM = LoadMusicStream("assets/audio/Leaving_Home.mp3");
    mBGM.looping = true;
    SetMusicVolume(mBGM, 0.5f);
    PlayMusicStream(mBGM);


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
    Weapon* chosenWeapon = createWeapon(mGameState.selectedWeapon);
    mGameState.player->equipWeapon(chosenWeapon);

    srand(static_cast<unsigned int>(time(nullptr)));
    spawnCodingGoblin(50, &codingGoblinTexture);
    spawnGymTroll(10, &gymTrollTexture);
    spawnMagicLich(2, &magicLichTexture);
}

void LevelA::update(float deltaTime){
    UpdateMusicStream(mBGM);
    if (mGameState.player != nullptr) {
        mGameState.player->update(deltaTime, mGameState.enemies, mGameState.map);
    }

    for (Enemy* enemy : mGameState.enemies) {
        if (enemy) enemy->update(deltaTime, mGameState.map);
    }

    if (mGameState.player->isDescendingStairs(mStaircaseTopLeft, mStaircaseBottomRight)) {
        std::cout << "entering staircase" << std::endl;
        mGameState.nextSceneID = LEVEL_B;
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