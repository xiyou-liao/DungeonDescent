//Xiyou Liao
//CharacterIntros.cpp

#include "CharacterIntro.h"

CharacterIntro::CharacterIntro() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

CharacterIntro::CharacterIntro(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

CharacterIntro::~CharacterIntro() { shutdown(); }

void CharacterIntro::initialize() {}

void CharacterIntro::update(float deltaTime){
   if (IsKeyPressed(KEY_ENTER)) {
      mGameState.nextSceneID = LEVEL_A;
   }
}

void CharacterIntro::render(){
   Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
   renderObject(&characterIntroTexture, &ORIGIN, &scale);
}

void CharacterIntro::shutdown() {
   UnloadTexture(characterIntroTexture);
}
