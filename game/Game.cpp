//Xiyou Liao
//Game.cpp

#include "Game.h"

std::map<WeaponID, WeaponTextures> weaponTextures;
std::map<ConsumableID, Texture2D> consumableTextures;

Color ColorFromHex(const char *hex) {
    if (hex[0] == '#') hex++;
    unsigned int r = 0, g = 0, b = 0, a = 255;

    // 6‑digit form: RRGGBB
    if (sscanf(hex, "%02x%02x%02x", &r, &g, &b) == 3) {
        return Color{ static_cast<unsigned char>(r),
                      static_cast<unsigned char>(g),
                      static_cast<unsigned char>(b),
                      static_cast<unsigned char>(a) };
    }

    // 8‑digit form: RRGGBBAA
    if (sscanf(hex, "%02x%02x%02x%02x", &r, &g, &b, &a) == 4){
        return Color{ static_cast<unsigned char>(r),
                      static_cast<unsigned char>(g),
                      static_cast<unsigned char>(b),
                      static_cast<unsigned char>(a) };
    }
    return RAYWHITE;
}

float GetLength(const Vector2 vector) {
    return sqrtf(pow(vector.x, 2) + pow(vector.y, 2));
}

void Normalize(Vector2 *vector) {
    float magnitude = GetLength(*vector);
    if (magnitude == 0.0f) return;
    vector->x /= magnitude;
    vector->y /= magnitude;
}

Rectangle getUVRectangle(const Texture2D *texture, int index, int rows, int cols) {
    float uCoord = static_cast<float>(index % cols) / static_cast<float>(cols);
    uCoord *= texture->width;

    float vCoord = static_cast<float>(index / cols) / static_cast<float>(rows);
    vCoord *= texture->height;

    float sliceWidth  = texture->width  / static_cast<float>(cols);
    float sliceHeight = texture->height / static_cast<float>(rows);

    return {uCoord,vCoord, sliceWidth, sliceHeight };
}

void panCamera(Camera2D *camera, const Vector2 *targetPosition) {
    Vector2 positionDifference = Vector2Subtract(
        *targetPosition, camera->target
    );

    camera->target = Vector2Add(
        camera->target, Vector2Scale(positionDifference, 0.1f)
    ); // 0.1 = smoothing factor
}

void renderObject(const Texture2D *texture, const Vector2 *position,
                  const Vector2 *scale)
{
    // Whole texture (UV coordinates)
    Rectangle textureArea = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(texture->width),
        static_cast<float>(texture->height)
    };
    // Render the texture on screen by calling the other renderObject()
    renderObject(texture,position, scale, textureArea);
}

void renderObject(const Texture2D* texture, const Vector2* position,
                  const Vector2* scale, Rectangle textureArea) {
    // Destination rectangle – centred on gPosition
    Rectangle destinationArea = {
        position->x,
        position->y,
        static_cast<float>(scale->x),
        static_cast<float>(scale->y)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 originOffset = {
        static_cast<float>(scale->x) / 2.0f,
        static_cast<float>(scale->y) / 2.0f
    };

    // Render the texture on screen
    DrawTexturePro(
        *texture,
        textureArea, destinationArea, originOffset,
        0.0f, WHITE
    );
}

void loadWeaponTextures() {
    weaponTextures[FIRE_SWORD] = {
        LoadTexture("assets/sprites/fireSwordIcon.png"),
        LoadTexture("assets/sprites/fireSword.png")
    };

    weaponTextures[FROST_SCYTHE] = {
        LoadTexture("assets/sprites/frostScytheIcon.png"),
        LoadTexture("assets/sprites/frostScythe.png")
    };

    weaponTextures[LIGHTNING_FLAIL] = {
        LoadTexture("assets/sprites/lightningFlailIcon.png"),
        LoadTexture("assets/sprites/lightningFlail.png")
    };
}

WeaponTextures& getWeaponTextures(WeaponID id) {
    return weaponTextures.at(id);
}

void unloadWeaponTextures() {
    for (auto& entry : weaponTextures) {
        UnloadTexture(entry.second.singleTexture);
        UnloadTexture(entry.second.combinedTexture);
    }

    weaponTextures.clear();
}

void loadConsumableTextures() {
    consumableTextures[MOONSHINE] =
        LoadTexture("assets/sprites/moonshine.png");

    consumableTextures[HOURGLASS] =
        LoadTexture("assets/sprites/hourglass.png");
}

Texture2D* getConsumableTexture(ConsumableID id) {
    return &consumableTextures.at(id);
}

void unloadConsumableTextures() {
    for (auto& entry : consumableTextures) {
        UnloadTexture(entry.second);
    }
    consumableTextures.clear();
}