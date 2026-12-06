#ifndef SCENE_H
#define SCENE_H

#include "../entities/Player.h"
#include "../items/weapons/Weapon.h"
#include "../items/weapons/FireSword.h"
#include "../entities/CodingGoblin.h"
#include "../entities/Entity.h"
#include "Map.h"
#include "../entities/Enemy.h"
#include "../entities/GymTroll.h"
#include "../entities/MagicLich.h"
#include "../entities/Missile.h"
#include "../entities/ChaosCrystal.h"


struct GameState {
    Player* player = nullptr;
    Map* map = nullptr;
    std::vector<Enemy*> enemies;
    WeaponID selectedWeapon = NO_WEAPON;
    SceneID nextSceneID = NO_SCENE;
};

class Scene {
protected:
    GameState mGameState;
    Vector2 mOrigin;
    const char* mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char* bgHexCode);
    virtual ~Scene() {}

    virtual void initialize() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    // virtual void respawn() = 0;
    // virtual void restart() = 0;

    void spawnCodingGoblin(int amount, Texture2D* texture);
    void spawnGymTroll(int amount, Texture2D* texture);
    void spawnMagicLich(int amount, Texture2D* texture);

    GameState& getState() { return mGameState; }
    Vector2 getOrigin() const { return mOrigin; }

    const char* getBGColourHexCode() const { return mBGColourHexCode; }


};

#endif //SCENE_H