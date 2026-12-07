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

        bool isSelected = (mCurrentlySelectedIndex == i);
        DrawRectangleRec(slotArea, DARKGRAY);

        Color color;
        if (isSelected) color = GOLD;
        else color = GRAY;
        DrawRectangleLinesEx(slotArea, 3.0f, color);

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

    //const char* instructions = "Press 1-9 to select item";

   // float gridWidth = columns * slotWidth + (columns - 1) * spacing;

    // DrawText(
    //     instructions,
    //     startX + (gridWidth - MeasureText(instructions, 25)) / 2,
    //     startY + gridHeight + 25.0f,
    //     25, WHITE
    // );

    Rectangle descriptionArea = {
        740.0f, startY,
        560.0f, gridHeight
    };

    DrawRectangleRec(descriptionArea, DARKGRAY);
    DrawRectangleLinesEx(descriptionArea, 2.0f, GRAY);

    float x = descriptionArea.x;
    float y = descriptionArea.y;

    if (mCurrentlySelectedIndex >= 0 &&
        mCurrentlySelectedIndex < mProducts.size()) {

        Consumable* product = mProducts[mCurrentlySelectedIndex];

        if (product) {
            Texture2D texture = product->getTexture();

            Vector2 descriptionPosition = {
                x + 60.0f,
                y + 60.0f
            };

            Vector2 descriptionScale = {80.0f, 80.0f};

            renderObject(
                &texture,
                &descriptionPosition,
                &descriptionScale
            );

            const char* itemName = "";

            switch (product->getConsumableID()) {
                case MOONSHINE:
                    itemName = "Moonshine";
                    break;

                case HOURGLASS:
                    itemName = "Hourglass";
                    break;

                default:
                    break;
            }

            // Item name
            DrawText(itemName,
                     x + 120, y + 25,
                     45, WHITE);

            // Item price
            DrawText(
                TextFormat("Price: %.0f G", product->getPrice()),
                x + 120, y + 70,
                30, GOLD
            );

            // Horizontal divider
            DrawLine(x + 25, y + 120,
                     x + 535, y + 120, GRAY);

            // Item description
            switch (product->getConsumableID()) {
                case MOONSHINE:

                    DrawText(
                        "A powerful item with a\n"
                        "devastating side effect.",
                        x + 30, y + 150,
                        30, WHITE
                    );

                    DrawText(
                        "Will you take the gamble?",
                        x + 30, y + 235,
                        30, GOLD
                    );

                    DrawText(
                        "ITEM EFFECTS",
                        x + 30, y + 310,
                        30, LIGHTGRAY
                    );

                    DrawText(
                        "50% chance of 3x strength",
                        x + 30, y + 365,
                        30, DARKBLUE
                    );

                    DrawText(
                        "50% chance of blindness",
                        x + 30, y + 415,
                        30, DARKBLUE
                    );

                    break;

                case HOURGLASS:

                    DrawText(
                        "Resets all weapon and player\n"
                        "ability cooldowns.",
                        x + 30, y + 150,
                        30, WHITE
                    );
                    break;
                default:
                    break;
            }
            bool canAfford = mGameState.player->getGold() >= product->getPrice();
            const char* affordText = {};
            Color affordColor;
            if (canAfford) {
                affordText = "Able to be purchased";
                affordColor = GREEN;
            }else {
                affordText = "You're too poor to afford this";
                affordColor = RED;
            }
            DrawText(
                affordText,
                x + 30,
                y + descriptionArea.height - 55,
                30,
                affordColor
            );
        }
        else {
            const char* message = "Select an item to view its details.";

            DrawText(
                message,
                x + (descriptionArea.width -
                     MeasureText(message, 22)) / 2,
                y + descriptionArea.height / 2,
                22, LIGHTGRAY
            );
        }
        Rectangle instructionArea = {
            50.0f,
            SCREEN_HEIGHT - 100.0f,
            1250.0f,
            60.0f
        };

        DrawRectangleRec(instructionArea, DARKGRAY);
        DrawRectangleLinesEx(instructionArea, 2.0f, GRAY);

        // Select item
        DrawText("1-2", 85, SCREEN_HEIGHT - 82, 25, GOLD);
        DrawText("Select Item", 155, SCREEN_HEIGHT - 82, 25, WHITE);

        // Purchase item
        DrawText("ENTER", 490, SCREEN_HEIGHT - 82, 25, GOLD);
        DrawText("Purchase Item", 600, SCREEN_HEIGHT - 82, 25, WHITE);

        // Exit store
        DrawText("B", 1010, SCREEN_HEIGHT - 82, 25, GOLD);
        DrawText("Exit Store", 1050, SCREEN_HEIGHT - 82, 25, WHITE);

        mGameState.player->renderInventory();
        // DrawText(
        //     "Press B to leave store.",
        //     1000.0f,
        //     SCREEN_HEIGHT - 100.0f,
        //     25, WHITE
        // );
    }
}

void Store::shutdown() {
    for (size_t i = 0; i < mProducts.size(); i++) {
        delete mProducts[i];
    }
    mProducts.clear();
    mCurrentlySelectedIndex = -1;
    mGameState.player = nullptr;
}