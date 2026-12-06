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
         mGameState.nextSceneID = CHARACTER_INTRO;
      }
   }
}

void ChooseWeapon::render(){
   Vector2 scale = {static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT)};
   renderObject(&weaponsMenuTexture, &ORIGIN, &scale);
   renderWeaponStats(205, 575, 300, 100, 45, "Fire Storm");
   renderWeaponStats(610, 575, 350, 150, 67.5, "Frost Shock");
   renderWeaponStats(1015, 575, 270, 170, 120, "Lightning Chain");

   Rectangle selectionArea = {};
   switch (mGameState.selectedWeapon) {
      case FIRE_SWORD:
         selectionArea = {160, 165, 370, 625};
         break;
      case FROST_SCYTHE:
         selectionArea = {565, 165, 370, 625};
         break;
      case LIGHTNING_FLAIL:
         selectionArea = {970, 165, 370, 625};
         break;
      default:
         break;
   }

   if (mGameState.selectedWeapon != NO_WEAPON) {
      DrawRectangleLinesEx(selectionArea, 5.0f, GREEN);
   }

   const char* selectWeaponInstructions = "Press 1, 2, 3 to select a weapon";
   const char* confirmWeaponInstructions = "Press ENTER to confirm";
   int fontSize = 35;

   if (mGameState.selectedWeapon == NO_WEAPON) {
      DrawText(
         selectWeaponInstructions,
         (SCREEN_WIDTH - MeasureText(selectWeaponInstructions, fontSize)) / 2,
         895 - fontSize / 2,
         fontSize,
         GOLD
      );
   }else {
      DrawText(
         confirmWeaponInstructions,
         (SCREEN_WIDTH - MeasureText(confirmWeaponInstructions, fontSize)) / 2,
         895 - fontSize / 2,
         fontSize,
         GREEN
      );
   }

}

void ChooseWeapon::renderWeaponStats(int x, int y, float damage, float range, float knockback, const char* special) {
   int fontSize = 25;
   int spacing = 42;

   DrawText(TextFormat("Damage: %.0f", damage),
            x, y, fontSize, BLACK);

   DrawText(TextFormat("Range: %.0f", range),
            x, y + spacing, fontSize, BLACK);

   DrawText(TextFormat("Knockback: %.0f", knockback),
            x, y + spacing * 2, fontSize, BLACK);

   DrawText(TextFormat("Special: %s", special),
            x, y + spacing * 3, fontSize, BLACK);
}

void ChooseWeapon::shutdown() {
   UnloadTexture(weaponsMenuTexture);
}
