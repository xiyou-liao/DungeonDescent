#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char* bgHexCode)
    : mGameState(), mOrigin(origin), mBGColourHexCode(bgHexCode) {}

void Scene::spawnCodingGoblin(int amount, Texture2D* texture) {
    if (!mGameState.map) return;
    Map* map = mGameState.map;

    while (amount > 0){
        Vector2 spawnPosition;
        int row = rand() % map->getMapRows();
        int col = rand() % map->getMapColumns();

        spawnPosition = map->getCoords(row, col);

        if (fabs(GetLength(spawnPosition - mGameState.player->getPosition())) < 500.0f) continue;

        Rectangle spawnCollider = {
            spawnPosition.x - 20.0f,
            spawnPosition.y - 20.0f,
            80.0f, 160.0f
        };

        if (map->isColliding(spawnCollider)) continue;

        CodingGoblin* goblin = new CodingGoblin(
            spawnPosition,
            {80.0f, 80.0f},
            200.0f,
            15.0f,
            20.0f,
            texture,
            {8, 8}
        );
        goblin->setTarget(mGameState.player);
        goblin->setSpeed(230.0f);
        mGameState.enemies.push_back(goblin);
        amount--;
    }
}

void Scene::spawnGymTroll(int amount, Texture2D* texture) {
    if (!mGameState.map) return;
    Map* map = mGameState.map;

    while (amount > 0){
        Vector2 spawnPosition;
        int row = rand() % map->getMapRows();
        int col = rand() % map->getMapColumns();

        spawnPosition = map->getCoords(row, col);

        if (fabs(GetLength(spawnPosition - mGameState.player->getPosition())) < 500.0f) continue;

        Rectangle spawnCollider = {
            spawnPosition.x - 20.0f,
            spawnPosition.y - 20.0f,
            100.0f, 180.0f
        };

        if (map->isColliding(spawnCollider)) continue;

        GymTroll* gymTroll = new GymTroll(
            spawnPosition,
            {100.0f, 100.0f},
            470.0f,
            82.0f,
            100.0f,
            texture,
            {8, 8}
        );
        gymTroll->setSpeed(170.0f);
        gymTroll->setTarget(mGameState.player);
        mGameState.enemies.push_back(gymTroll);

        amount--;
    }
}

void Scene::spawnMagicLich(int amount, Texture2D* texture) {
    if (!mGameState.map) return;
    Map* map = mGameState.map;

    while (amount > 0){
        Vector2 spawnPosition;
        int row = rand() % map->getMapRows();
        int col = rand() % map->getMapColumns();

        spawnPosition = map->getCoords(row, col);

        if (fabs(GetLength(spawnPosition - mGameState.player->getPosition())) < 500.0f) continue;

        Rectangle spawnCollider = {
            spawnPosition.x - 20.0f,
            spawnPosition.y - 20.0f,
            200.0f, 280.0f
        };

        if (map->isColliding(spawnCollider)) continue;

        MagicLich* magicLich = new MagicLich(
            spawnPosition,
            {100.0f, 100.0f},
            800.0f,
            82.0f,
            210.0f,
            texture,
            {8, 8}
        );
        magicLich->setSpeed(300.0f);
        magicLich->setTarget(mGameState.player);
        mGameState.enemies.push_back(magicLich);

        amount--;
    }
}
