//
// Created by xiyou on 12/5/2026.
//

#ifndef TUTORIAL_H
#define TUTORIAL_H

#include "Scene.h"

class Tutorial : public Scene {
public:
    Tutorial();
    Tutorial(Vector2 origin, const char *bgHexCode);
    ~Tutorial();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;

    void shutdown() override;

private:
    Texture2D tutorialTexture = LoadTexture("assets/backgrounds/tutorial.png");
};

#endif //TUTORIAL_H