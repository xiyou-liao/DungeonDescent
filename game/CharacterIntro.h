//
// Created by xiyou on 12/6/2026.
//

#ifndef CHARACTERINTROS_H
#define CHARACTERINTROS_H

#include "Scene.h"

class CharacterIntro : public Scene {
public:
    CharacterIntro();
    CharacterIntro(Vector2 origin, const char *bgHexCode);
    ~CharacterIntro();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;

    void shutdown() override;

private:
    Texture2D characterIntroTexture = LoadTexture("assets/backgrounds/characterIntro.png");
};

#endif //CHARACTERINTROS_H