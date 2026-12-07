//Xiyou Liao
//TitleScreen.cpp

#include "TitleScreen.h"

TitleScreen::TitleScreen() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

TitleScreen::TitleScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

TitleScreen::~TitleScreen() {
   UnloadTexture(titleScreenTexture);
   UnloadMusicStream(mBGM);
}

void TitleScreen::initialize() {
   titleScreenTexture = LoadTexture("assets/backgrounds/titleScreen.png");
   //credit to Kevin MacLeod's "Evening"
   mBGM = LoadMusicStream("assets/audio/Evening.mp3");
   mBGM.looping = true;
   SetMusicVolume(mBGM, 0.5f);a
   PlayMusicStream(mBGM);
}

void TitleScreen::update(float deltaTime){
   UpdateMusicStream(mBGM);
   if (IsKeyPressed(KEY_ENTER)) {
     mGameState.nextSceneID = INTRO;
   }
}

void TitleScreen::render(){
   Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
   renderObject(&titleScreenTexture, &ORIGIN, &scale);
}

void TitleScreen::shutdown() {}
