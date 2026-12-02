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

    // void respawn() override;
    // void restart() override;

private:
   Texture2D weaponsMenuTexture;
    const char* chosenWeaponName = "None";
    // std::vector<WeaponID> mWeaponOptions = {
    //     FIRE_SWORD,
    //     FROST_SCYTHE,
    //     LIGHTNING_FLAIL
    // };
    //
    // std::vector<std::string> mWeaponNames = {
    //     "Fire Sword",
    //     "Frost Scythe",
    //     "Lightning Flail"
    // };
};

#endif //CHOOSEWEAPON_H