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
        {"What the hell.", 4.57f, 5.30f},
      {"Now why would you go and do that?", 6.13f, 7.60f},
      {"I was almost free...", 8.44f, 9.50f},
      {"But it's ok!", 10.58f, 11.25f},
      {"Now, I am free too,", 12.05f, 13.40f},
      {"just in another way.", 13.68f, 14.80f},
      {"I hope you enjoy being in my place.", 15.41f, 16.80f},
      {"I can finally pass the curse", 17.27f, 18.55f},
      {"on to the next soul.", 18.55f, 19.85f}
    };

    float mCharactersPerSecond = 12.0f;
    bool mAudioFinished  = false;
};

#endif //WIN_H