//
// Created by xiyou on 12/6/2026.
//

#ifndef WIN_H
#define WIN_H

#include "Scene.h"

class Win : public Scene {
public:
    Win();
    Win(Vector2 origin, const char *bgHexCode);
    ~Win();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderCaptions();

    void shutdown() override;

private:
    Music winAudioSequence = {};
    struct Caption {
        std::string text;
        float startTime;
        float endTime;
    };

    std::vector<Caption> mCaptions = {
        {"What the hell.", 2.00f, 3.30f},
       {"Now why would you go and do that?", 3.60f, 6.00f},
       {"I was almost free...", 6.40f, 8.50f},
       {"But it's ok!", 9.20f, 10.50f},
       {"Now, I am free too,", 11.00f, 12.80f},
       {"just in another way.", 13.00f, 14.80f},
       {"I hope you enjoy being in my place.", 15.40f, 18.30f},
       {"I can finally pass the curse", 19.00f, 21.40f},
       {"on to the next soul.", 21.40f, 23.50f},
        {"Welcome, System Admin #29803-EARTH-2026", 25.0f, 60.0f}
    };
    float mCharactersPerSecond = 12.0f;
};

#endif //WIN_H