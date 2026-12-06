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

   {"You actually brought me", 9.85f, 10.85f},
   {"the Chaos Crystal!", 10.85f, 11.75f},

   {"You poor, poor thing.", 12.00f, 13.70f},

   {"With this crystal,", 14.10f, 15.30f},

   {"I am now strong enough", 15.35f, 16.45f},
   {"to take over the entire galaxy!", 16.45f, 17.95f},

   {"What is it that you humans say?", 18.50f, 20.20f},

   {"Ah yes,", 20.60f, 21.85f},

   {"\"We've come to talk to you", 22.05f, 23.15f},
   {"about your car's extended warranty!\"", 23.15f, 24.65f},

   {"Because of you, I can now break free", 25.40f, 27.40f},
   {"from this cursed dungeon.", 27.40f, 28.90f},

   {"Oh and you don't actually get", 29.60f, 31.00f},
   {"unlimited life insurance.", 31.00f, 32.20f},

   {"So long, FOOL!", 32.95f, 34.75f}
    };
    float mCharactersPerSecond = 12.0f;
    bool mAudioFinished = false;
};
#endif //VILLAINSPEECH_H