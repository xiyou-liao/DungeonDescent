#include "game/Game.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/CodingGoblin.h"
#include "items/FireSword.h"
#include "game/Scene.h"
#include "game/LevelA.h"

#include <cstdlib>
#include <ctime>
using namespace std;


//Global Variables
AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f;
float gTimeAccumulator = 0.0f;

Camera2D gCamera = {};
Scene* gCurrentScene = nullptr;
std::map<SceneID, Scene*> gLevels = {};

// Function Declarations
void switchToScene(Scene* scene);
void initialize();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene* scene){
    if (scene == nullptr) {
        cerr << "Scene is null" << endl;
        return;
    }
    if (gCurrentScene) {
        gCurrentScene->shutdown();
    }
    gCurrentScene = scene;
    gCurrentScene->getState().nextSceneID = NO_SCENE;
    gCurrentScene->initialize();
    if (gCurrentScene->getState().player!= nullptr) {
        gCamera.target = gCurrentScene->getState().player->getPosition();
    }
}

void initialize() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Dungeon Descent");

    // codingGoblinTexture = LoadTexture("assets/codingGoblin.png");
    // playerTexture = LoadTexture("assets/player.png");
    // fireSwordTexture = LoadTexture("assets/fireSword.png");

    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#000000");


    switchToScene(gLevels[LEVEL_A]);
    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.5f;

    SetTargetFPS(FPS);
}

void processInput() {
    if (IsKeyPressed(KEY_TAB)) gAppStatus = TERMINATED;

    Vector2 mousePosition = GetMousePosition();
   // Vector2 playerPosition = gCurrentScene->getState().player->getPosition();
    Vector2 worldMousePosition = {
        (mousePosition.x - gCamera.offset.x) / gCamera.zoom + gCamera.target.x,
        (mousePosition.y - gCamera.offset.y) / gCamera.zoom + gCamera.target.y
    };
    gCurrentScene->getState().player->handleInput(gCurrentScene->getState().enemies, worldMousePosition);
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
        gCurrentScene->update(FIXED_TIMESTEP);
        Vector2 currentPlayerPosition = gCurrentScene->getState().player->getPosition();
        panCamera(&gCamera, &currentPlayerPosition);
    }
    gTimeAccumulator = deltaTime;

}

void render() {
    BeginDrawing();

    BeginMode2D(gCamera);
    gCurrentScene->render();
    EndMode2D();

    gCurrentScene->getState().player->renderWeaponStatus();
    gCurrentScene->getState().player->renderPlayerStatus();
   // ClearBackground(RAYWHITE);

    EndDrawing();

}


void shutdown() {
    for (std::pair<const SceneID, Scene*>& entry : gLevels) {
        delete entry.second;
    }
    gLevels.clear();

    // UnloadTexture(codingGoblinTexture);
    // UnloadTexture(playerTexture);
    // UnloadTexture(fireSwordTexture);
    CloseWindow();
}

int main() {
    initialize();
    while (gAppStatus == RUNNING){
        processInput();
        update();
        if (gCurrentScene->getState().nextSceneID != NO_SCENE){
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }
        render();
    }
    shutdown();
    return 0;
}