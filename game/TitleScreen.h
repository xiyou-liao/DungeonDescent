//
// Created by xiyou on 12/3/2026.
//

#ifndef TITLESCREEN_H
#define TITLESCREEN_H

#include "Scene.h"

class TitleScreen : public Scene {
public:
    TitleScreen();
    TitleScreen(Vector2 origin, const char *bgHexCode);
    ~TitleScreen();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;

    void shutdown() override;

private:
    Texture2D titleScreenTexture = LoadTexture("assets/backgrounds/titleScreen.png");
};

#endif //TITLESCREEN_H