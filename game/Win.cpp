//Xiyou Liao
//Win.cpp

#include "Win.h"

Win::Win() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

Win::Win(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Win::~Win() { shutdown(); }

void Win::initialize() {
    winAudioSequence = LoadMusicStream("assets/audio/winAudio.mp3");
    winAudioSequence.looping = false;
    mAudioFinished = false;
    SetMusicVolume(winAudioSequence, 0.5f);
    PlayMusicStream(winAudioSequence);
}

void Win::update(float deltaTime){
    if (IsKeyPressed(KEY_ENTER)) {
        mGameState.nextSceneID = TITLE_SCREEN;
    }
    if (!mAudioFinished) {
        UpdateMusicStream(winAudioSequence);

        if (!IsMusicStreamPlaying(winAudioSequence)) {
            mAudioFinished = true;
        }
    }
}

void Win::renderCaptions() {
    float audioTime = GetMusicTimePlayed(winAudioSequence);

    //     DrawText(
    //     TextFormat("Audio Time: %.2f",
    //         GetMusicTimePlayed(winAudioSequence)),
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

void Win::render(){
    if (!mAudioFinished) {
        renderCaptions();
    }
    else {
        DrawText("Welcome, System Admin",
                 (SCREEN_WIDTH - MeasureText("Welcome, System Admin", 60)) / 2,
                 400, 60, WHITE);

        DrawText("#29803-EARTH-2026",
                 (SCREEN_WIDTH - MeasureText("#29803-EARTH-2026", 50)) / 2,
                 480, 50, RED);
        DrawText("Press ENTER to START OVER",
            (SCREEN_WIDTH - MeasureText("Press ENTER to START OVER", 30)) / 2,
            900, 30, WHITE);
    }
}

void Win::shutdown() {
    if (winAudioSequence.stream.buffer != nullptr) {
        StopMusicStream(winAudioSequence);
        UnloadMusicStream(winAudioSequence);
        winAudioSequence = {};
    }
}
