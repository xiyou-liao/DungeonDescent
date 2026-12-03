#include "game/Game.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/CodingGoblin.h"
#include "items/weapons/FireSword.h"
#include "game/Scene.h"
#include "game/LevelA.h"

#include <cstdlib>
#include <ctime>

#include "game/ChooseWeapon.h"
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
    WeaponID selectedWeapon = NO_WEAPON;

    if (gCurrentScene) {
        selectedWeapon = gCurrentScene->getState().selectedWeapon;
        gCurrentScene->shutdown();
    }
    gCurrentScene = scene;
    gCurrentScene->getState().nextSceneID = NO_SCENE;
    gCurrentScene->getState().selectedWeapon = selectedWeapon;

    gCurrentScene->initialize();
    if (gCurrentScene->getState().player!= nullptr) {
        gCamera.target = gCurrentScene->getState().player->getPosition();
    }
}

void initialize() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Dungeon Descent");
    loadWeaponTextures();
    loadConsumableTextures();
    // codingGoblinTexture = LoadTexture("assets/codingGoblin.png");
    // playerTexture = LoadTexture("assets/player.png");
    // fireSwordTexture = LoadTexture("assets/fireSword.png");

    gLevels[CHOOSE_WEAPON] = new ChooseWeapon(ORIGIN, "#FFFFFF");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#000000");

    switchToScene(gLevels[CHOOSE_WEAPON]);
    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.5f;

    SetTargetFPS(FPS);
}

void processInput() {
    if (IsKeyPressed(KEY_TAB)) gAppStatus = TERMINATED;
    if (!gCurrentScene) return;
    if (!gCurrentScene->getState().player) return;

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

    if (!gCurrentScene->getState().player) {
        gCurrentScene->update(deltaTime);
        gTimeAccumulator = 0.0f;
        return;
    }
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
        if (gCurrentScene->getState().nextSceneID != NO_SCENE) {
            deltaTime = 0.0f;
            break;
        }
    }
    gTimeAccumulator = deltaTime;

}

void render() {
    BeginDrawing();
    ClearBackground(ColorFromHex(gCurrentScene->getBGColourHexCode()));

    if (gCurrentScene == gLevels[CHOOSE_WEAPON]) {
        gCurrentScene->render();
    }else {
        BeginMode2D(gCamera);
        gCurrentScene->render();
        EndMode2D();
    }
    if (gCurrentScene != gLevels[CHOOSE_WEAPON]) {
        if (gCurrentScene->getState().player->hasEffect(BLINDNESS)) {
            DrawRectangle(
                0, 0,
                SCREEN_WIDTH, SCREEN_HEIGHT,
                Fade(BLACK, 0.85f)
            );
        }//replace with a shader later

        gCurrentScene->getState().player->renderWeaponStatus();
        gCurrentScene->getState().player->renderPlayerStatus();
        gCurrentScene->getState().player->renderInventory();
        gCurrentScene->getState().player->renderEffects();
    }



    EndDrawing();

}


void shutdown() {
    for (std::pair<const SceneID, Scene*>& entry : gLevels) {
        delete entry.second;
    }
    gLevels.clear();
    gCurrentScene = nullptr;

    unloadWeaponTextures();
    unloadConsumableTextures();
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