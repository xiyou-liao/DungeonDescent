#include "Map.h"

Map::Map(
    int mapColumns,
    int mapRows,
    unsigned int* levelData,
    const char* textureFilePath,
    float tileSize,
    int textureColumns,
    int textureRows,
    Vector2 origin
) : mMapColumns{ mapColumns }, mMapRows{ mapRows }, mLevelData{ levelData },
      mTextureAtlas{ LoadTexture(textureFilePath) }, mTileSize{ tileSize },
      mTextureColumns{ textureColumns }, mTextureRows{ textureRows },
      mOrigin{ origin } {
    build();
}

Map::~Map() {
    UnloadTexture(mTextureAtlas);
}

void Map::build() {
    // Calculate map boundaries in world coordinates
    mLeftBoundary   = mOrigin.x - (mMapColumns * mTileSize) / 2.0f;
    mRightBoundary  = mOrigin.x + (mMapColumns * mTileSize) / 2.0f;
    mTopBoundary    = mOrigin.y - (mMapRows * mTileSize) / 2.0f;
    mBottomBoundary = mOrigin.y + (mMapRows * mTileSize) / 2.0f;

    for (int row = 0; row < mTextureRows; row++) {
        for (int col = 0; col < mTextureColumns; col++) {
            Rectangle textureArea = {
                static_cast<float>(col) * (mTextureAtlas.width / mTextureColumns),
                static_cast<float>(row) * (mTextureAtlas.height / mTextureRows),
                static_cast<float>(mTextureAtlas.width) / mTextureColumns,
                static_cast<float>(mTextureAtlas.height) / mTextureRows
            };
            mTextureAreas.push_back(textureArea);
        }
    }
}

void Map::render() {
    for (int row = 0; row < mMapRows; row++) {
        for (int col = 0; col < mMapColumns; col++) {
            int tile = mLevelData[row * mMapColumns + col];

            if (tile == 0) continue;

            Rectangle destinationArea = {
                mLeftBoundary + col * mTileSize,
                mTopBoundary + row * mTileSize,
                mTileSize,
                mTileSize
            };

            DrawTexturePro(
                mTextureAtlas,
                mTextureAreas[tile],
                destinationArea,
                { 0.0f, 0.0f },
                0.0f,
                WHITE
            );
        }
    }
}

bool Map::isWalkable(int tileID) const {
    if ((tileID >= 1 && tileID <= 21) ||
        (tileID >=112 && tileID <= 153)) {
        return true;
    }
    return false;
}

bool Map::isColliding(Rectangle collider) const {
    if (collider.x < mLeftBoundary ||
        collider.x + collider.width > mRightBoundary ||
        collider.y < mTopBoundary ||
        collider.y + collider.height > mBottomBoundary) {
            return true;
    }

    int leftCol = floor((collider.x - mLeftBoundary) / mTileSize);
    int rightCol = ceil((collider.x + collider.width - mLeftBoundary)/ mTileSize) - 1;
    int topRow = floor((collider.y - mTopBoundary) / mTileSize);
    int bottomRow = ceil((collider.y + collider.height - mTopBoundary)/ mTileSize) - 1;

    for (int row = topRow; row <= bottomRow; row++) {
        for (int col = leftCol; col <= rightCol; col++) {

            if (row < 0 || row >= mMapRows || col < 0 || col >= mMapColumns) {
                return true;
            }

            int tile = mLevelData[row * mMapColumns + col];
            if (!isWalkable(tile)) return true;
        }
    }
    return false;
}

Vector2 Map::getCoords(int row, int col) {
    return {
        mLeftBoundary + col * mTileSize + mTileSize/2.0f,
        mTopBoundary + row * mTileSize + mTileSize/2.0f
    };
}