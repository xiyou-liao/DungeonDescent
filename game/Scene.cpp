#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char* bgHexCode)
    : mGameState(), mOrigin(origin), mBGColourHexCode(bgHexCode) {}

void Scene::spawnEnemies(int amount, Texture2D* texture) {
    if (!mGameState.map) return;
    Map* map = mGameState.map;

    while (amount > 0){
        Vector2 spawnPosition;
        int row = rand() % map->getMapRows();
        int col = rand() % map->getMapColumns();

       // int tile = map->getLevelData()[row * map->getMapColumns() + col];

       // if (!map->isWalkable(tile)) continue;

        spawnPosition = map->getCoords(row, col);

        if (fabs(GetLength(spawnPosition - mGameState.player->getPosition())) < 500.0f) continue;

        Rectangle spawnCollider = {
            spawnPosition.x - 20.0f,
            spawnPosition.y - 20.0f,
            40.0f, 40.0f
        };

        if (map->isColliding(spawnCollider)) continue;

        CodingGoblin* goblin = new CodingGoblin(
            spawnPosition,
            {80.0f, 80.0f},
            200.0f,
            15.0f,
            texture,
            {8, 8}
        );
        goblin->setTarget(mGameState.player);
        mGameState.enemies.push_back(goblin);

        amount--;
    }
}