#include "Tutorial.h"

Tutorial::Tutorial() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

Tutorial::Tutorial(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

Tutorial::~Tutorial() { UnloadTexture(tutorialTexture); }

void Tutorial::initialize() {}

void Tutorial::update(float deltaTime){

}

void Tutorial::render(){
    Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
    renderObject(&tutorialTexture, &ORIGIN, &scale);
}

void Tutorial::shutdown() {}
