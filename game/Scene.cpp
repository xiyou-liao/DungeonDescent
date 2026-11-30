#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char* bgHexCode)
    : mGameState(), mOrigin(origin), mBGColourHexCode(bgHexCode) {}

void Scene::spawnEnemies(int amount) {
    if (!mGameState.map) return;
    Map* map = mGameState.map;

    while (amount > 0){
        Vector2 spawnPosition;
     //   bool validSpawnPosition = false;
       // for (int j = 0; j < 100; j++) {
        int row = rand() % map->getMapRows();
        int col = rand() % map->getMapColumns();

        int tile = map->getLevelData()[row * map->getMapColumns() + col];

       // if (!map->isWalkable(tile)) continue;

        spawnPosition = map->getCoords(row, col);
        //
        // if (Vector2Distance(
        //     spawnPosition,
        //     mGameState.player->getPosition()
        // ) < 250.0f) continue;
        //
        Rectangle spawnCollider = {
            spawnPosition.x - 20.0f,
            spawnPosition.y - 20.0f,
            40.0f, 40.0f
        };

        if (map->isColliding(spawnCollider)) continue;

        // // Check existing enemies.
        // bool overlapsEnemy = false;
        //
        // for (Enemy* enemy : mGameState.enemies) {
        //     if (!enemy || !enemy->isAlive())
        //         continue;
        //
        //     if (CheckCollisionRecs(
        //         spawnCollider,
        //         enemy->getCollider()
        //     )) {
        //         overlapsEnemy = true;
        //         break;
        //     }
        // }
        //
        // if (overlapsEnemy) continue;

       // validSpawnPosition = true;
       // }

      //  if (!validSpawnPosition) continue;

        CodingGoblin* goblin = new CodingGoblin(
            spawnPosition,
            {80.0f, 80.0f},
            10.0f,
            "assets/codingGoblin.png",
            {8, 8}
        );

        goblin->setTarget(mGameState.player);

        mGameState.enemies.push_back(goblin);

        amount--;
    }


    //     float randomPositionX = (rand() % SCREEN_WIDTH * 3.0f);
    //     float randomPositionY = (rand() % SCREEN_HEIGHT * 3.0f);
    //     CodingGoblin* gCodingGoblin = new CodingGoblin(
    //     {randomPositionX, randomPositionY},          // Position
    //     {80.0f, 80.0f},            // Scale
    //     10.0f,
    //     "assets/codingGoblin.png", // Texture filepath
    //     {8, 8}                    // Sprite sheet dimensions
    //     );
    //     gCodingGoblin->setTarget(mGameState.player);
    //     mGameState.enemies.push_back(gCodingGoblin);
    // }
}