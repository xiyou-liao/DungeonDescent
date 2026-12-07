/**
* Author: Xiyou Liao
* Assignment: Dungeon Descent
* Date due: 12/7/2026 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "game/Game.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/CodingGoblin.h"
#include "items/weapons/FireSword.h"
#include "game/Scene.h"
#include "game/LevelA.h"
#include "game/LevelB.h"
#include "game/Store.h"
#include "game/TitleScreen.h"
#include "game/Intro.h"
#include "game/Tutorial.h"
#include "game/ChooseWeapon.h"
#include "game/LevelBoss.h"
#include "game/VillainSpeech.h"
#include "game/Win.h"
#include "game/Lose.h"
#include "game/CharacterIntro.h"

#include "shaders/ShaderProgram.h"

#include <cstdlib>
#include <ctime>

using namespace std;

//Global Variables
AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f;
float gTimeAccumulator = 0.0f;

Camera2D gCamera = {};
Scene* gCurrentScene = nullptr;
Scene* gPreviousScene = nullptr;
std::map<SceneID, Scene*> gLevels = {};

Player* gPlayer = nullptr;
Texture2D playerTexture = {};

ShaderProgram gShader;
Vector2 gLightPosition = {0.0f, 0.0f};

//Function Declarations
void switchToScene(Scene* scene);
void openStore();
void closeStore();
void openTutorial();
void closeTutorial();

void initialize();
void processInput();
void update();
void render();
void shutdown();

//Function Definitions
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

    if (gCurrentScene != gLevels[CHOOSE_WEAPON] &&
        gCurrentScene != gLevels[TITLE_SCREEN] &&
        gCurrentScene != gLevels[INTRO] &&
        gCurrentScene != gLevels[TUTORIAL] &&
        gCurrentScene != gLevels[VILLAIN_SPEECH]) {
        gCurrentScene->getState().player = gPlayer;
    }
    else {
        gCurrentScene->getState().player = nullptr;
    }

    gCurrentScene->initialize();

    if (gCurrentScene->getState().player != nullptr && gCurrentScene != gLevels[STORE]) {
        gCamera.target = gCurrentScene->getState().player->getPosition();
    }
}

void openStore() {
    if (gCurrentScene == gLevels[STORE] || gCurrentScene == gLevels[TITLE_SCREEN] ||
        gCurrentScene == gLevels[TUTORIAL] || gCurrentScene == gLevels[INTRO] ||
        gCurrentScene == gLevels[VILLAIN_SPEECH] || gCurrentScene == gLevels[WIN] ||
        gCurrentScene == gLevels[LOSE] || gCurrentScene == gLevels[CHARACTER_INTRO]) return;
    gPreviousScene = gCurrentScene;
    gCurrentScene = gLevels[STORE];
    gCurrentScene->getState().player = gPlayer;
    gCurrentScene->initialize();
}

void closeStore() {
    if (!gPreviousScene) return;
    gCurrentScene->shutdown();
    gCurrentScene = gPreviousScene;
    gPreviousScene = nullptr;
}

void openTutorial() {
    if (!gCurrentScene ||
       gCurrentScene == gLevels[TITLE_SCREEN] ||
       gCurrentScene == gLevels[TUTORIAL] ||
       gCurrentScene == gLevels[INTRO] ||
       gCurrentScene == gLevels[STORE] ||
       gCurrentScene == gLevels[VILLAIN_SPEECH] ||
       gCurrentScene == gLevels[WIN] ||
       gCurrentScene == gLevels[LOSE] ||
       gCurrentScene == gLevels[CHARACTER_INTRO]) return;

    gPreviousScene = gCurrentScene;
    gCurrentScene = gLevels[TUTORIAL];

    gCurrentScene->getState().player = nullptr;
    gCurrentScene->getState().nextSceneID = NO_SCENE;

    gCurrentScene->initialize();
}

void closeTutorial() {
    if (!gPreviousScene || gCurrentScene != gLevels[TUTORIAL]) return;

    gCurrentScene->shutdown();

    gCurrentScene = gPreviousScene;
    gPreviousScene = nullptr;
}

void initialize() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Dungeon Descent");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    loadWeaponTextures();
    loadConsumableTextures();
    playerTexture = LoadTexture("assets/sprites/player.png");

    srand(static_cast<unsigned int>(time(nullptr)));

    gPlayer = new Player(
           {0.0f, 0.0f},
           {80.0f, 80.0f},
           3000.0f,
           &playerTexture,
           {8, 8}
    );

    gLevels[CHOOSE_WEAPON] = new ChooseWeapon(ORIGIN, "#FFFFFF");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#000000");
    gLevels[STORE] = new Store(ORIGIN, "#000000");
    gLevels[TITLE_SCREEN] = new TitleScreen(ORIGIN, "#000000");
    gLevels[INTRO] = new Intro(ORIGIN, "#000000");
    gLevels[TUTORIAL] = new Tutorial(ORIGIN, "#000000");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#000000");
    gLevels[LEVEL_BOSS] = new LevelBoss(ORIGIN, "#000000");
    gLevels[VILLAIN_SPEECH] = new VillainSpeech(ORIGIN, "#000000");
    gLevels[WIN] = new Win(ORIGIN, "#000000");
    gLevels[LOSE] = new Lose(ORIGIN, "#000000");
    gLevels[CHARACTER_INTRO] = new CharacterIntro(ORIGIN, "#000000");

    switchToScene(gLevels[TITLE_SCREEN]);
    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.5f;

    SetTargetFPS(FPS);
}

void processInput() {
    if (IsKeyPressed(KEY_TAB)) gAppStatus = TERMINATED;
    if (!gCurrentScene) return;

    if (IsKeyPressed(KEY_B)) {
        if (gCurrentScene == gLevels[STORE]) closeStore();
        else openStore();
        return;
    }
    if (IsKeyPressed(KEY_H)) {
        if (gCurrentScene == gLevels[TUTORIAL]) closeTutorial();
        else openTutorial();
        return;
    }

    if (gCurrentScene == gLevels[STORE] ||
            gCurrentScene == gLevels[TUTORIAL]) return;
    if (!gCurrentScene->getState().player) return;

    Vector2 mousePosition = GetMousePosition();
    Vector2 worldMousePosition = {
        (mousePosition.x - gCamera.offset.x) / gCamera.zoom + gCamera.target.x,
        (mousePosition.y - gCamera.offset.y) / gCamera.zoom + gCamera.target.y
    };
    if (gCurrentScene == gLevels[LEVEL_BOSS]) {
        gCurrentScene->getState().player->handleInput(gCurrentScene->getState().enemies, mousePosition);
    }else {
        gCurrentScene->getState().player->handleInput(gCurrentScene->getState().enemies, worldMousePosition);
    }
}

void update() {
    // Delta time
    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    if (!gCurrentScene->getState().player || gCurrentScene == gLevels[STORE]) {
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

    Player* player = gCurrentScene->getState().player;

    bool isAbleToHaveShaders =
        gCurrentScene == gLevels[LEVEL_A] ||
        gCurrentScene == gLevels[LEVEL_B] ||
        gCurrentScene == gLevels[LEVEL_BOSS];

    bool isBlind = isAbleToHaveShaders && player != nullptr && player->hasEffect(BLINDNESS);

    if (isBlind) {
        gLightPosition = player->getPosition();
        gShader.setVector2("lightPosition", gLightPosition);
        gShader.begin();
    }

    if (gCurrentScene == gLevels[CHOOSE_WEAPON] || gCurrentScene == gLevels[STORE]
        || gCurrentScene == gLevels[TITLE_SCREEN] || gCurrentScene == gLevels[INTRO]
        || gCurrentScene == gLevels[TUTORIAL] || gCurrentScene == gLevels[LEVEL_BOSS]
        || gCurrentScene == gLevels[VILLAIN_SPEECH] || gCurrentScene == gLevels[WIN] ||
        gCurrentScene == gLevels[LOSE] || gCurrentScene == gLevels[CHARACTER_INTRO]) {
        gCurrentScene->render();
        }else {
            BeginMode2D(gCamera);
            gCurrentScene->render();
            EndMode2D();
        }
    if (isBlind) {
        gShader.end();
    }
    if (isAbleToHaveShaders) {
        DrawRectangle(0.0, 900, SCREEN_WIDTH, 100, DARKGRAY);
        gCurrentScene->getState().player->renderWeaponStatus();
        gCurrentScene->getState().player->renderPlayerStatus();
        gCurrentScene->getState().player->renderInventory();
        gCurrentScene->getState().player->renderEffects();

        DrawText("Press H for Tutorial", 1100, 950, 30, BLACK);
    }
    EndDrawing();
}

void shutdown() {
    for (std::pair<const SceneID, Scene*>& entry : gLevels) {
        delete entry.second;
    }
    gLevels.clear();
    gCurrentScene = nullptr;
    delete gPlayer;
    gPlayer = nullptr;

    UnloadTexture(playerTexture);
    unloadWeaponTextures();
    unloadConsumableTextures();

    gShader.unload();

    CloseAudioDevice();
    CloseWindow();
}

int main() {
    initialize();

    while (gAppStatus == RUNNING){
        if (gAppStatus == TERMINATED) break;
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