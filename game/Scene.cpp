#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char* bgHexCode)
    : mGameState(), mOrigin(origin), mBGColourHexCode(bgHexCode) {}

void Scene::spawnEnemies(int amount) {

    for (int i = 0; i<amount; i++) {
        float randomPositionX = (rand() % SCREEN_WIDTH);
        float randomPositionY = (rand() % SCREEN_HEIGHT);
        CodingGoblin* gCodingGoblin = new CodingGoblin(
        {randomPositionX, randomPositionY},          // Position
        {80.0f, 80.0f},            // Scale
        10.0f,
        "assets/codingGoblin.png", // Texture filepath
        {8, 8}                    // Sprite sheet dimensions
        );
        gCodingGoblin->setTarget(mGameState.player);
        mGameState.enemies.push_back(gCodingGoblin);
    }
}