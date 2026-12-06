//
// Created by xiyou on 12/5/2026.
//

#ifndef INTRO_H
#define INTRO_H

#include "Scene.h"

class Intro : public Scene {
public:
    Intro();
    Intro(Vector2 origin, const char *bgHexCode);
    ~Intro();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderCaptions();

    void shutdown() override;

private:
    Music introSequence = {};
    struct Caption {
        std::string text;
        float startTime;
        float endTime;
    };

    std::vector<Caption> mCaptions = {
        {"*Crash, Boom, BOOM*", 0.0f, 7.0f},

        {"*Loudspeakers crackle*", 7.0f, 8.0f},

        {"Welcome Descenders!",
        8.0f, 9.3f},

        {"You may be a bit confused as to what just happened.",
        9.3f, 12.6f},

        {"Your world has been recovered for resources",
        12.6f, 15.1f},

        {"so unfortunately for your species,",
        15.1f, 16.7f},

        {"you no longer have a home!",
        16.7f, 18.2f},

        {"But, fret not, we can promise you riches",
        18.2f, 20.6f},

        {"and unlimited life insurance.",
        20.6f, 22.1f},

        {"You just need to descend down the dungeon",
        22.1f, 24.4f},

        {"and bring back the Chaos Crystal.",
        24.4f, 26.3f},

        {"Oh and to make you feel more at home,",
        26.3f, 28.1f},

        {"I've thrown in a couple of your fellow peers.",
        28.1f, 30.4f},

        {"Don't worry about them,",
        30.4f, 31.8f},

        {"they'll just feel like they're in a food coma.",
        31.8f, 34.5f},

        {"But you will feel like you're in hell!",
        34.5f, 36.0f},

        {"Sooo, happy descending!",
        36.0f, 37.5f}
    };

    float mCharactersPerSecond = 12.0f;
};

#endif //INTRO_H