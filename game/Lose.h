//
// Created by xiyou on 12/6/2026.
//

#ifndef LOSE_H
#define LOSE_H

#include "Scene.h"

class Lose : public Scene {
public:
    Lose();
    Lose(Vector2 origin, const char *bgHexCode);
    ~Lose();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderCaptions();

    void shutdown() override;

private:
    Music loseAudioSequence = {};
    struct Caption {
        std::string text;
        float startTime;
        float endTime;
    };

    std::vector<Caption> mCaptions = {
        {"I did it! I did it!", 2.50f, 4.30f},
        {"I'm FREEEEEEE!", 4.30f, 6.06f},
        {"[Sirens sound]", 6.06f, 11.10f},
        {"Wha- what's going on?", 11.10f, 13.80f},
        {"No, No, NOOO!", 14.00f, 16.50f},
        {"YOU PROMISED I WOULD BE FREE!", 16.80f, 21.50f},
        {"[Crash, Boom, BOOM]", 22.00f, 27.00f},
        {"[Loudspeakers crackle]", 27.00f, 28.50f},
        {"Welcome, Descenders!", 28.50f, 30.87f}
    };
    float mCharactersPerSecond = 12.0f;
};


#endif //LOSE_H