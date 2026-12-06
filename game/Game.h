#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <iostream>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <map>
#include <vector>
#include <string>

#define LOG(argument) std::cout << argument << '\n'

enum AppStatus { TERMINATED, RUNNING };
//enum TextureType { SINGLE, ATLAS };
enum SceneID { NO_SCENE = -1, TITLE_SCREEN, INTRO, TUTORIAL, CHOOSE_WEAPON, CHARACTER_INTRO, STORE, LEVEL_A, LEVEL_B, VILLAIN_SPEECH, LEVEL_BOSS, WIN, LOSE };
enum Direction {UP, DOWN, LEFT, RIGHT};
enum Status {ACTIVE, INACTIVE};
enum WeaponID {NO_WEAPON = -1, FIRE_SWORD, FROST_SCYTHE, LIGHTNING_FLAIL};
enum ConsumableID {NO_CONSUMABLE = -1, MOONSHINE, HOURGLASS};
enum EffectType {NO_EFFECT, STRENGTH_BOOST, BLINDNESS, POISON};



struct ActiveEffect {
    EffectType type;
    float value;
    float timeRemaining;
};

struct WeaponTextures {
    Texture2D singleTexture = {};
    Texture2D combinedTexture = {};
};

static constexpr int DEFAULT_SPEED = 200;
static constexpr int DEFAULT_FRAME_SPEED = 14;

constexpr int SCREEN_WIDTH = 1500;
constexpr int SCREEN_HEIGHT = 1000;
constexpr int FPS = 120;

constexpr Vector2 ORIGIN = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

Color ColorFromHex(const char* hex);
void Normalize(Vector2* vector);
float GetLength(const Vector2 vector);
Rectangle getUVRectangle(const Texture2D* texture, int index, int rows, int cols);
void panCamera(Camera2D* camera, const Vector2* targetPosition);
void renderObject(const Texture2D* texture, const Vector2* position,
                  const Vector2* scale);
void renderObject(const Texture2D* texture, const Vector2* position,
                  const Vector2* scale, Rectangle textureArea);

void loadWeaponTextures();
void unloadWeaponTextures();
WeaponTextures& getWeaponTextures(WeaponID id);

void loadConsumableTextures();
void unloadConsumableTextures();
Texture2D* getConsumableTexture(ConsumableID id);


#endif //GAME_H