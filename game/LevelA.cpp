//Xiyou Liao
//LevelA.cpp

#include "LevelA.h"

#include "../items/FrostScythe.h"
#include "../items/LightningFlail.h"

LevelA::LevelA() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

LevelA::LevelA(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialize(){
    mGameState.nextSceneID = NO_SCENE;

    //Map
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,
        mLevelData,
        "assets/dungeonRuinsTiles.png",
        TILE_DIMENSION,
        14, 11,
        mOrigin
    );

    //initialize all enemies
    mGameState.player = new Player(
           mGameState.map->getCoords(7, 7),
           {80.0f, 80.0f},
           1000.0f,
           &playerTexture,
           {8, 8}
       );
    // FireSword* fireSword = new FireSword(
    // "Fire Sword",
    // 250.0f,
    // &fireSwordTexture,
    // &fireSwordTexture,
    // 50.0f
    // );
    //
    // FrostScythe* frostScythe = new FrostScythe(
    //     "Frost Scythe",
    //     200.0f,
    //     &frostScytheTexture,
    //     &frostScytheTexture,
    //     100.0f
    // );
    //
    // LightningFlail* lightningFlail = new LightningFlail(
    //     "Lightning Flail",
    //     300.0f,
    //     &lightningFlailTexture,
    //     &lightningFlailTexture,
    //     75.0f
    // );
    Weapon* chosenWeapon = createWeapon(mGameState.selectedWeapon);
    mGameState.player->equipWeapon(chosenWeapon);
    srand(static_cast<unsigned int>(time(nullptr)));
    spawnEnemies(80, &codingGoblinTexture);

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
    
    
}

void LevelA::shutdown() {
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;

    for (Enemy* enemy : mGameState.enemies) {
        delete enemy;
    }
    mGameState.enemies.clear();
    UnloadTexture(codingGoblinTexture);
    UnloadTexture(playerTexture);
    UnloadTexture(fireSwordTexture);

   // UnloadSound(mGameState.damageTakenSound);
  //  mGameState.damageTakenSound = {};
}

// void LevelA::respawn() {
//
// }
//
// void LevelA::restart() {
//
// }