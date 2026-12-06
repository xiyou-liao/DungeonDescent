#include "Store.h"
#include "../items/consumables/Moonshine.h"
#include "../items/consumables/Hourglass.h"

Store::Store() {

}
Store::Store(Vector2 origin, const char *bgHexCode) : Scene(origin, bgHexCode) {}

Store::~Store() {shutdown();}

void Store::initialize(){
    mCurrentlySelectedIndex = -1;
    mProducts.push_back(new Moonshine());
    mProducts.push_back(new Hourglass());
}

void Store::update(float deltaTime) {
    // if (IsKeyPressed(KEY_BACKSPACE)) {
    //     mGameState.nextSceneID = LEVEL_B;
    //     return;
    // }
    for (size_t i = 0; i < mProducts.size(); i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            mCurrentlySelectedIndex = i;
        }
    }

    if (mCurrentlySelectedIndex < 0 || mCurrentlySelectedIndex >= mProducts.size()) return;
    if (!IsKeyPressed(KEY_ENTER)) return;
    Consumable* product = mProducts[mCurrentlySelectedIndex];

    float price = product->getPrice();
    if (mGameState.player->getGold() < price) return;

    Consumable* purchasedItem = nullptr;
    switch (product->getConsumableID()) {
        case MOONSHINE:
            purchasedItem = new Moonshine();
            break;
        case HOURGLASS:
            purchasedItem = new Hourglass();
            break;
        default:
            break;
    }

    if (!purchasedItem) return;
    if (mGameState.player->addConsumableToInventory(purchasedItem)) {
        mGameState.player->spendGold(price);
    }else {
        delete purchasedItem;
    }
}

void Store::render() {
    int columns = 3;
    int rows = 3;

    float slotWidth = 200.0f;
    float slotHeight = 200.0f;
    float spacing = 20.0f;
    float desiredHeight = 120.0f;

    float gridHeight = rows * slotHeight + (rows - 1) * spacing;

    float startX = 50.0f;
    float startY = (SCREEN_HEIGHT - gridHeight) / 2.0f + 30.0f;

    DrawText(
        "STORE",
        (SCREEN_WIDTH - MeasureText("STORE", 60)) / 2, 30,
        60, WHITE
    );

    // Player's gold
    const char* goldText = TextFormat("Gold: %.0f", mGameState.player->getGold());

    DrawText(
        goldText,
        (SCREEN_WIDTH - MeasureText(goldText, 35)) / 2,
        105,
        35, GOLD
    );

    // Render store products
    for (size_t i = 0; i < mProducts.size() && i < 9; i++) {
        Consumable* product = mProducts[i];

        if (!product) continue;

        ConsumableID item = product->getConsumableID();
        float price = product->getPrice();

        int row = i / columns;
        int col = i % columns;

        float x = startX + col * (slotWidth + spacing);
        float y = startY + row * (slotHeight + spacing);

        Rectangle slotArea = {x, y, slotWidth, slotHeight};

        DrawRectangleRec(slotArea, DARKGRAY);
        DrawRectangleLinesEx(slotArea, 2.0f, GRAY);

        Texture2D texture = product->getTexture();


        float ratio = static_cast<float>(texture.width) / texture.height;

        float height = desiredHeight;
        float width = height * ratio;

        if (width > 140.0f) {
            width = 140.0f;
            height = width / ratio;
        }

        Vector2 position = {x + slotWidth / 2.0f, y + slotHeight / 2.0f};
        Vector2 scale = {width, height};

        renderObject(&texture, &position, &scale);

        DrawText(
            TextFormat("%i", i + 1),
            x + 10.0f, y + 10.0f,
            25, WHITE
        );

        const char* priceText = TextFormat("%.0f G", price);

        DrawText(
            priceText,
            x + (slotWidth - MeasureText(priceText, 25)) / 2,
            y + slotHeight - 35.0f,
            25, GOLD
        );
    }

    const char* instructions = "Press 1-9 to select item";

    float gridWidth = columns * slotWidth + (columns - 1) * spacing;

    DrawText(
        instructions,
        startX + (gridWidth - MeasureText(instructions, 25)) / 2,
        startY + gridHeight + 25.0f,
        25, WHITE
    );

    Rectangle descriptionArea = {
        740.0f, startY,
        560.0f, gridHeight
    };
    DrawRectangleRec(descriptionArea, DARKGRAY);
    if (mCurrentlySelectedIndex >= 0 && mCurrentlySelectedIndex < mProducts.size()) {
        Consumable* product =
            mProducts[mCurrentlySelectedIndex];

        if (product) {
            Texture2D texture = product->getTexture();

            Vector2 descriptionPosition = {
                descriptionArea.x + 60.0f,
                descriptionArea.y + 60.0f
            };

            Vector2 descriptionScale = {80.0f, 80.0f};

            renderObject(
                &texture,
                &descriptionPosition,
                &descriptionScale
            );

            DrawText(
                TextFormat("Price: %.0f G", product->getPrice()),
                descriptionArea.x + 120.0f,
                descriptionArea.y + 45.0f,
                30, GOLD
            );

            DrawText(
                "Press ENTER to purchase.",
                740.0f,
                startY + gridHeight + 25.0f,
                25, WHITE
            );
        }
    }
    mGameState.player->renderInventory();
    DrawText(
        "Press B to leave store.",
        1000.0f,
        SCREEN_HEIGHT - 100.0f,
        25, WHITE
    );
}

void Store::shutdown() {
    for (size_t i = 0; i < mProducts.size(); i++) {
        delete mProducts[i];
    }
    mProducts.clear();
    mCurrentlySelectedIndex = -1;
    mGameState.player = nullptr;
}