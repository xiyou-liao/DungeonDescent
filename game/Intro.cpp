//Xiyou Liao
//Intro.cpp

#include "Intro.h"

Intro::Intro() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

Intro::Intro(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Intro::~Intro() { shutdown(); }

void Intro::initialize() {
    introSequence = LoadMusicStream("assets/audio/introSequence.mp3");
    introSequence.looping = false;
    SetMusicVolume(introSequence, 0.5f);
    PlayMusicStream(introSequence);
}

void Intro::update(float deltaTime){
    if (IsKeyPressed(KEY_ENTER)) {
        mGameState.nextSceneID = CHOOSE_WEAPON;
    }
    UpdateMusicStream(introSequence);
}

void Intro::renderCaptions() {
    float audioTime = GetMusicTimePlayed(introSequence);

//     DrawText(
//     TextFormat("Audio Time: %.2f",
//         GetMusicTimePlayed(introSequence)),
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

void Intro::render(){
    renderCaptions();
    DrawText("Press ENTER to continue",
        1000, 900, 30, WHITE);
}

void Intro::shutdown() {
    if (introSequence.stream.buffer != nullptr) {
        StopMusicStream(introSequence);
        UnloadMusicStream(introSequence);
        introSequence = {};
    }
}
