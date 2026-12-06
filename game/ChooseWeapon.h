//
// Created by xiyou on 12/1/2026.
//

#ifndef CHOOSEWEAPON_H
#define CHOOSEWEAPON_H

#include "Scene.h"

class ChooseWeapon : public Scene {
public:
    ChooseWeapon();
    ChooseWeapon(Vector2 origin, const char *bgHexCode);
    ~ChooseWeapon();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;

    void shutdown() override;

private:
   Texture2D weaponsMenuTexture = LoadTexture("assets/backgrounds/weaponSelection.png");
    const char* chosenWeaponName = "None";

    void renderWeaponStats(int x, int y, float damage, float range, float knockback, const char* special);
};

#endif //CHOOSEWEAPON_H