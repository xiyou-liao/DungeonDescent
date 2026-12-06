//Xiyou Liao
//VillainSpeech.cpp

#include "VillainSpeech.h"

VillainSpeech::VillainSpeech() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

VillainSpeech::VillainSpeech(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

VillainSpeech::~VillainSpeech() { shutdown(); }

void VillainSpeech::initialize() {
    villainSpeechSequence = LoadMusicStream("assets/audio/villainSpeech.mp3");
    villainSpeechSequence.looping = false;
    mAudioFinished = false;
    SetMusicVolume(villainSpeechSequence, 0.5f);
    PlayMusicStream(villainSpeechSequence);
}

void VillainSpeech::update(float deltaTime){
    if (IsKeyPressed(KEY_ENTER)) {
        mGameState.nextSceneID = LEVEL_BOSS;
    }
    if (!mAudioFinished) {
        UpdateMusicStream(villainSpeechSequence);

        if (!IsMusicStreamPlaying(villainSpeechSequence)) {
            mAudioFinished = true;
        }
    }
}

void VillainSpeech::renderCaptions() {
    float audioTime = GetMusicTimePlayed(villainSpeechSequence);

    //     DrawText(
    //     TextFormat("Audio Time: %.2f",
    //         GetMusicTimePlayed(villainSpeechSequence)),
    //     10, 900, 25, GREEN
    // );

    for (const Caption& caption : mCaptions) {
        if (audioTime >= caption.startTime && audioTime < caption.endTime) {

            float elapsed = audioTime - caption.startTime;
            float duration = caption.endTime - caption.startTime;

            float typingDuration = duration * 0.7f;

            float progress = std::min(elapsed / typingDuration, 1.0f);

            int charactersToShow = static_cast<int>(
                progress * caption.text.length()
            );

            std::string visibleText = caption.text.substr(0, charactersToShow);

            int fontSize = 50;

            int x = (SCREEN_WIDTH - MeasureText(caption.text.c_str(), fontSize)) / 2;

            DrawText(visibleText.c_str(), x, 200, fontSize, WHITE);

            break;
        }
    }

}

void VillainSpeech::render(){
    if (!mAudioFinished) {
        renderCaptions();
    }
    else {
        const char* text = "Quest Update: Destroy the Chaos Crystal";
        DrawText(text,
                 (SCREEN_WIDTH - MeasureText(text, 50)) / 2,
                 400, 50, GREEN);
    }

    DrawText("Press ENTER to continue",
             (SCREEN_WIDTH - MeasureText("Press ENTER to continue", 30)) / 2,
             900, 30, WHITE);
}

void VillainSpeech::shutdown() {
    if (villainSpeechSequence.stream.buffer != nullptr) {
        StopMusicStream(villainSpeechSequence);
        UnloadMusicStream(villainSpeechSequence);
        villainSpeechSequence = {};
    }
}
