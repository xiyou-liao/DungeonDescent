//Xiyou Liao
//Lose.cpp

#include "Lose.h"

Lose::Lose() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

Lose::Lose(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Lose::~Lose() { shutdown(); }

void Lose::initialize() {
    loseAudioSequence = LoadMusicStream("assets/audio/loseAudio.mp3");
    loseAudioSequence.looping = false;
    SetMusicVolume(loseAudioSequence, 0.5f);
    PlayMusicStream(loseAudioSequence);
}

void Lose::update(float deltaTime){
    if (IsKeyPressed(KEY_ENTER)) {
        mGameState.nextSceneID = TITLE_SCREEN;
    }
    UpdateMusicStream(loseAudioSequence);
}

void Lose::renderCaptions() {
    float audioTime = GetMusicTimePlayed(loseAudioSequence);

    //     DrawText(
    //     TextFormat("Audio Time: %.2f",
    //         GetMusicTimePlayed(loseAudioSequence)),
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

void Lose::render(){
    renderCaptions();
    DrawText("Press ENTER to START OVER",
            (SCREEN_WIDTH - MeasureText("Press ENTER to START OVER", 30)) / 2,
            900, 30, WHITE);
}

void Lose::shutdown() {
    if (loseAudioSequence.stream.buffer != nullptr) {
        StopMusicStream(loseAudioSequence);
        UnloadMusicStream(loseAudioSequence);
        loseAudioSequence = {};
    }
}
