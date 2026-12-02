//Xiyou Liao
//ChooseWeapon.cpp

#include "ChooseWeapon.h"

ChooseWeapon::ChooseWeapon() : Scene{ { 0.0f, 0.0f }, "#000000" } {}

ChooseWeapon::ChooseWeapon(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

ChooseWeapon::~ChooseWeapon() { shutdown(); }

void ChooseWeapon::initialize(){
   mGameState.selectedWeapon = NO_WEAPON;
}

void ChooseWeapon::update(float deltaTime){
   if (IsKeyPressed(KEY_ONE)) {
      mGameState.selectedWeapon = FIRE_SWORD;
      chosenWeaponName = "HELLFIRE BLADE";
   }
   else if (IsKeyPressed(KEY_TWO)) {
      mGameState.selectedWeapon = FROST_SCYTHE;
      chosenWeaponName = "FROST SCYTHE";
   }
   else if (IsKeyPressed(KEY_THREE)) {
      mGameState.selectedWeapon = LIGHTNING_FLAIL;
      chosenWeaponName = "ELECTRIC PENDULUM";
   }
   if (mGameState.selectedWeapon != NO_WEAPON){
      if (IsKeyPressed(KEY_ENTER)) {
         mGameState.nextSceneID = LEVEL_A;
      }
   }
}

void ChooseWeapon::render(){
   DrawText("Choose your weapon", 100.0f,
      100.0f, 50, BLACK);
   DrawText("1: Fire Sword", 100.0f,
    200.0f, 40, BLACK);
   DrawText("2: Frost Scythe", 100.0f,
    300.0f, 40, BLACK);
   DrawText("3: Lightning Flail", 100.0f,
    400.0f, 40, BLACK);
   DrawText(TextFormat("Chosen weapon: %s", chosenWeaponName), 100.0f,
       500.0f, 40, GREEN);
   DrawText("Press ENTER to start", 700.0f,
       600.0f, 40, BLACK);
}

void ChooseWeapon::shutdown() {

}



// void ChooseWeapon::respawn() {
//
// }
//
// void ChooseWeapon::restart() {
//
// }