//Xiyou Liao
//TitleScreen.cpp

#include "TitleScreen.h"

TitleScreen::TitleScreen() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

TitleScreen::TitleScreen(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

TitleScreen::~TitleScreen() { shutdown(); }

void TitleScreen::initialize() {}

void TitleScreen::update(float deltaTime){
  if (IsKeyPressed(KEY_ENTER)) {
     mGameState.nextSceneID = CHOOSE_WEAPON;
  }
}

void TitleScreen::render(){
   Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
   renderObject(&titleScreenTexture, &ORIGIN, &scale);
}

void TitleScreen::shutdown() {
   UnloadTexture(titleScreenTexture);
}
