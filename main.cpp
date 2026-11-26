#include "game/Game.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/CodingGoblin.h"
#include "items/FireSword.h"

#include <cstdlib>
#include <ctime>
using namespace std;

constexpr int SCREEN_WIDTH = 1500;
constexpr int SCREEN_HEIGHT = 1000;
constexpr int FPS = 120;

constexpr Vector2 ORIGIN = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

//Global Variables
AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f;
float gTimeAccumulator = 0.0f;


Player* gPlayer = nullptr;
Weapon* gWeapon = nullptr;

vector<Enemy*> enemies;

//Camera2D gCamera = {};

void spawnEnemies(int amount) {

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
        gCodingGoblin->setTarget(gPlayer);
        enemies.push_back(gCodingGoblin);
    }
}
void initialize() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Dungeon Descent");
    SetTargetFPS(FPS);
    gPlayer = new Player(
           {500.0f, 400.0f},
           {80.0f, 80.0f},
           1000.0f,
           "assets/player.png",
           {8, 8}
       );
    FireSword* fireSword = new FireSword(
    "Fire Sword",
    250.0f,
    "assets/fireSword.png",
    "assets/fireSword.png",
    200.0f
);
    gPlayer->equipWeapon(fireSword);
    srand(static_cast<unsigned int>(time(nullptr)));
    spawnEnemies(20);

}

void processInput() {
    if (IsKeyPressed(KEY_TAB)) gAppStatus = TERMINATED;

    // gPlayer->handleAttack(enemies);
    gPlayer->handleInput(enemies);
}

void update() {
    // Delta time
    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP){
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP){
        deltaTime -= FIXED_TIMESTEP;
        gPlayer->update(FIXED_TIMESTEP);
       // cout <<"Player health" << gPlayer->getHealth() << endl;
        for (Enemy* enemy : enemies) {
            enemy->update(FIXED_TIMESTEP);
        }
        gTimeAccumulator = deltaTime;

    }
}

void render() {
    BeginDrawing();

    ClearBackground(RAYWHITE);

    gPlayer->render();
    for (Enemy* enemy : enemies) {
        enemy->render();
    }
    EndDrawing();

}


void shutdown() {
    delete gPlayer;
    for (Enemy* enemy : enemies) {
        delete enemy;
    }
    enemies.clear();

    CloseWindow();
}

int main() {
    initialize();
    while (gAppStatus == RUNNING){
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}