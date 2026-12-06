//
// Created by xiyou on 12/6/2026.
//

#ifndef VILLAINSPEECH_H
#define VILLAINSPEECH_H


#include "Scene.h"

class VillainSpeech : public Scene {
public:
    VillainSpeech();
    VillainSpeech(Vector2 origin, const char *bgHexCode);
    ~VillainSpeech();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void renderCaptions();

    void shutdown() override;

private:
    Music villainSpeechSequence = {};
    struct Caption {
        std::string text;
        float startTime;
        float endTime;
    };

    std::vector<Caption> mCaptions = {
        {"[Maniacal laughter]", 1.80f, 6.30f},
       {"You actually brought me the Chaos Crystal!", 9.85f, 11.75f},
       {"You poor, poor thing.", 12.00f, 13.70f},
       {"With this crystal,", 14.10f, 15.30f},
       {"I am now strong enough to take over the entire galaxy!", 15.35f, 17.95f},
       {"What is it that you humans say?", 18.50f, 20.20f},
       {"Ah yes,", 20.60f, 21.85f},
       {"\"We've come to talk to you about your car's extended warranty!\"", 22.05f, 24.65f},
       {"Because of you, I can now break free from this cursed dungeon.", 25.40f, 28.90f},
       {"Oh and you don't actually get unlimited life insurance.", 29.60f, 32.20f},
       {"So long, FOOL!", 32.95f, 34.75f},
        {"Quest Update: Destroy the Chaos Crystal", 36.0f, 50.0f}
    };
    float mCharactersPerSecond = 12.0f;
};
#endif //VILLAINSPEECH_H