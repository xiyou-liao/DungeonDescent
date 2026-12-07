//
// Created by xiyou on 12/5/2026.
//

#ifndef LEVELBOSS_H
#define LEVELBOSS_H

#include "Scene.h"

enum BossAttack {MISSILES};
class LevelBoss : public Scene {
public:

    LevelBoss();
    LevelBoss(Vector2 origin, const char *bgHexCode);
    ~LevelBoss();

    void initialize() override;
    void update(float deltaTime) override;

    void shootMissiles();
    Vector2 getRandomPosition();
    void spawnEnemies();

    void render() override;
    void shutdown() override;


private:
    Texture2D bossArenaTexture = LoadTexture("assets/backgrounds/bossArena.png");
    Texture2D missileTexture = LoadTexture("assets/sprites/missile.png");
    Texture2D crystalTexture = LoadTexture("assets/sprites/chaosCrystalCharging.png");
    Texture2D codingGoblinTexture = LoadTexture("assets/sprites/codingGoblin.png");
    Texture2D gymTrollTexture = LoadTexture("assets/sprites/gymTroll.png");
    Texture2D magicLichTexture = LoadTexture("assets/sprites/magicLich.png");
    Music mBGM = {};

    Vector2 mArenaTopLeft = {200.0f, 310.0f};
    Vector2 mArenaBottomRight = {1300.0f, 890.0f};

    Vector2 mPlayerSpawnPosition = {750.0f, 830.0f};

    std::vector<Missile*> mMissiles;
    float mMissileCooldown = 8.0f;
    float mMissileTimer = 0.0f;

    float mCrystalTimer = 0.0f;
    float mCrystalMaxTimer = 10.0f; //how long the player can hit it
    float mCrystalCooldown = 8.0f; //how long the crystal disappears

    float mCrystalChargingAmount = 0.0f;
    float mMaxCrystalCharge = 150.0f;
};

#endif //LEVELBOSS_H