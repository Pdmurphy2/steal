#include "Level.hpp"

#include <algorithm>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include "Collectible.hpp"
#include "Physics.hpp"
#include "Player.hpp"
#include "RigidBody.hpp"

using namespace std;

Level::Level(SDL_Renderer* renderer, const string& filePath): renderer(renderer), cam(SCREEN_W, SCREEN_H) {
    loadFromFile(filePath);
}

Level::~Level() {
    Physics::GetInstance().Clear();
}

bool Level::isSolidTile(char tile) {
    return tile == BLOCK_TILE || tile == WORLD_WALL_TILE || tile == WORLD_FLOOR_TILE;
}

string Level::tileErrorMessage(const string& filePath, char tile, int tileX, int tileY) {
    int rowNumber = tileY + 1;
    int columnNumber = tileX + 1;
    string tileChar(1, tile);

    return "Unknown tile '" + tileChar + "' in file: " + filePath + " at row " + to_string(rowNumber) + ", column " + to_string(columnNumber);
}

void Level::parseTile(Level::ParsedLevelData& levelData, const string& filePath, char tile, int tileX, int tileY) {
    switch (tile) {

        // Handled in other function
        case EMPTY_TILE:
        case BLOCK_TILE:
        case WORLD_WALL_TILE:
        case WORLD_FLOOR_TILE:
            return;

        case PLAYER_SPAWN_TILE:
            if (levelData.hasPlayerSpawn) {
                throw runtime_error("Level file can only contain one player spawn tile 'x': " + filePath);
            }
            levelData.hasPlayerSpawn = true;
            levelData.playerSpawnTile = {tileX, tileY};
            return;

        case METAL_TILE:
            levelData.metalObjects.push_back({tileX, tileY, false});
            return;

        case FIXED_METAL_TILE:
            levelData.metalObjects.push_back({tileX, tileY, true});
            return;

        case HAZARD_TILE:
            levelData.hazardObjects.push_back({tileX, tileY, false});
            return;

        case FIXED_HAZARD_TILE:
            levelData.hazardObjects.push_back({tileX, tileY, true});
            return;

        case METAL_HAZARD_TILE:
            levelData.metalHazardObjects.push_back({tileX, tileY, false});
            return;

        case FIXED_METAL_HAZARD_TILE:
            levelData.metalHazardObjects.push_back({tileX, tileY, true});
            return;

        case CROWN_TILE:
            levelData.collectibles.push_back({"crown.bmp", tileX, tileY});
            return;

        case COIN_BAG_TILE:
            levelData.collectibles.push_back({"coin_bag.bmp", tileX, tileY});
            return;

        case GEM_TILE:
            levelData.collectibles.push_back({"gem.bmp", tileX, tileY});
            return;

        case '\t':
            throw runtime_error("Tabs cannot be used. Use '.' for empty tiles. Error in " + filePath);

        case ' ':
            throw runtime_error("Spaces cannot be used. Use '.' for empty tiles. Error in " + filePath);

        default:
            throw runtime_error(tileErrorMessage(filePath, tile, tileX, tileY));
    }
}

Level::ParsedLevelData Level::readLevelFile(const string& filePath) {
    ifstream levelFile(filePath);
    if (!levelFile.is_open()) {
        throw runtime_error("Could not open level file: " + filePath);
    }

    ParsedLevelData levelData;
    string line;
    int tileY = 0;

    while (getline(levelFile, line)) {
        levelData.rows.push_back(line);
        levelData.tileWidth = max(levelData.tileWidth, (int)line.size());

        for (int tileX = 0; tileX < (int)line.size(); ++tileX) {
            parseTile(levelData, filePath, line[tileX], tileX, tileY);
        }

        tileY++;
    }

    levelData.tileHeight = tileY;

    if (levelData.tileWidth == 0 || levelData.tileHeight == 0) {
        throw runtime_error("Level file is empty: " + filePath);
    }

    if (!levelData.hasPlayerSpawn) {
        throw runtime_error("Level file needs a player spawn tile 'x': " + filePath);
    }

    return levelData;
}

void Level::loadFromFile(const string& filePath) {
    ParsedLevelData levelData = readLevelFile(filePath);

    // Clear everything before loading new level
    Physics::GetInstance().Clear();
    player.reset();
    rigidBodies.clear();
    collectibles.clear();
    basicBlocks.clear();

    worldWidth = levelData.tileWidth * TILE_SIZE;
    worldHeight = levelData.tileHeight * TILE_SIZE;

    player = make_unique<Player>("SpritesPlayer.bmp", renderer);
    playerSpawnPosition = {levelData.playerSpawnTile.x * TILE_SIZE, levelData.playerSpawnTile.y * TILE_SIZE};
    player->Body->Position = {(float)playerSpawnPosition.x, (float)playerSpawnPosition.y};
    player->Body->Velocity = {0, 0};

    addBlocks(levelData.rows);
    addFixedHazards(levelData.rows);

    for (const MetalObjectData& metalObject : levelData.metalObjects) {
        addMetalObject(metalObject.tileX, metalObject.tileY, metalObject.isStatic);
    }

    for (const HazardObjectData& hazardObject : levelData.hazardObjects) {
        if (hazardObject.isStatic)
            continue;
        addHazardObject(hazardObject.tileX, hazardObject.tileY, hazardObject.isStatic);
    }

    for (const MetalHazardObjectData& metalHazardObject : levelData.metalHazardObjects) {
        addMetalHazardObject(metalHazardObject.tileX, metalHazardObject.tileY, metalHazardObject.isStatic);
    }

    for (const CollectibleData& collectible : levelData.collectibles) {
        addCollectible(collectible.spriteName, collectible.tileX, collectible.tileY);
    }

    cam.setWorldSize(worldWidth, worldHeight);
    cam.setMaxLookAheadSpeed(player->getMaxSpeed());
    cam.snapTo(playerCenterX());
}

void Level::addBlocks(const vector<string>& rows) {

    // Check each row
    for (int tileY = 0; tileY < (int)rows.size(); ++tileY) {
        const string& row = rows[tileY];
        int tileX = 0;

        while (tileX < (int)row.size()) {
            if (!isSolidTile(row[tileX])) {
                tileX++;
                continue;
            }

            // Remember starting tile
            int startX = tileX;
            while (tileX < (int)row.size() && isSolidTile(row[tileX])) {
                tileX++;
            }

            // Create 1 wide block from consecutive tiles
            int tileWidth = tileX - startX;
            addBlock(startX, tileY, tileWidth, 1);
        }
    }
}

void Level::addFixedHazards(const vector<string>& rows) {
    for (int tileY = 0; tileY < (int)rows.size(); ++tileY) {
        const string& row = rows[tileY];
        int tileX = 0;

        while (tileX < (int)row.size()) {
            if (row[tileX] != FIXED_HAZARD_TILE) {
                tileX++;
                continue;
            }

            // Remember starting tile
            int startX = tileX;
            while (tileX < (int)row.size() && row[tileX] == FIXED_HAZARD_TILE) {
                tileX++;
            }

            // Create 1 wide block from consecutive tiles
            int tileWidth = tileX - startX;
            addHazardObject(startX, tileY, true, tileWidth, 1);
        }
    }
}

RigidBody& Level::addRigidBody(float x, float y, float width, float height, bool isStatic, const string& type) {
    rigidBodies.push_back(make_unique<RigidBody>(Vector2{x, y}, width, height, isStatic, type));
    return *rigidBodies.back();
}

void Level::addBlock(int tileX, int tileY, int tileWidth, int tileHeight) {
    int worldX = tileX * TILE_SIZE;
    int worldY = tileY * TILE_SIZE;
    int worldWidth = tileWidth * TILE_SIZE;
    int worldHeight = tileHeight * TILE_SIZE;

    addRigidBody(worldX, worldY, worldWidth, worldHeight, true);
    basicBlocks.push_back({worldX, worldY, worldWidth, worldHeight});
}

void Level::addMetalObject(int tileX, int tileY, bool isStatic, int tileWidth, int tileHeight) {
    int worldX = tileX * TILE_SIZE;
    int worldY = tileY * TILE_SIZE;
    int worldWidth = tileWidth * TILE_SIZE;
    int worldHeight = tileHeight * TILE_SIZE;

    addRigidBody(worldX, worldY, worldWidth, worldHeight, isStatic, "metal");
}

void Level::addHazardObject(int tileX, int tileY, bool isStatic, int tileWidth, int tileHeight) {
    int worldX = tileX * TILE_SIZE;
    int worldY = tileY * TILE_SIZE;
    int worldWidth = tileWidth * TILE_SIZE;
    int worldHeight = tileHeight * TILE_SIZE;

    addRigidBody(worldX, worldY, worldWidth, worldHeight, isStatic, "hazard");
}

void Level::addMetalHazardObject(int tileX, int tileY, bool isStatic) {
    int worldX = tileX * TILE_SIZE;
    int worldY = tileY * TILE_SIZE;

    addRigidBody(worldX, worldY, TILE_SIZE, TILE_SIZE, isStatic, "metal hazard");
}

void Level::addCollectible(const string& spriteName, int tileX, int tileY) {
    int worldX = tileX * TILE_SIZE;
    int worldY = tileY * TILE_SIZE;

    collectibles.push_back(make_unique<Collectible>(renderer, spriteName, worldX, worldY));
}

// Assist with hazard collsion to not feel to sensitive
SDL_Rect Level::shrinkRect(SDL_Rect rect, int shrinkX, int shrinkY) {
    rect.x += shrinkX;
    rect.y += shrinkY;
    rect.w = max(0, rect.w - (shrinkX * 2));
    rect.h = max(0, rect.h - (shrinkY * 2));
    return rect;
}

bool Level::rectanglesAreSeparated(const SDL_Rect& firstRect, const SDL_Rect& secondRect) {
    if (firstRect.x > secondRect.x + secondRect.w)
        return true;
    if (firstRect.x + firstRect.w < secondRect.x)
        return true;
    if (firstRect.y > secondRect.y + secondRect.h)
        return true;
    if (firstRect.y + firstRect.h < secondRect.y)
        return true;

    return false;
}

void Level::handleEvent(const SDL_Event& event) {
    player->Input(event);
}

float Level::playerCenterX() const {
    return player->Body->Position.x + (player->Body->Width * 0.5f);
}

bool Level::isTouchingHazard() const {
    for (RigidBody* hazardObject : Physics::GetInstance().HazardObjects) {
        if (hazardObject == nullptr)
            continue;

        
        int hazardShrinkX = 0;
        if (hazardObject->Static) hazardShrinkX = 4; // shrink so hazard side doesn't kill player on adjacent block

        SDL_Rect playerRect = shrinkRect(player->Body->GetRect(), hazardShrinkX, 0);
        SDL_Rect hazardRect = shrinkRect(hazardObject->GetRect(), hazardShrinkX, 0);
        bool separated = rectanglesAreSeparated(playerRect, hazardRect);

        if (!separated)
            return true;
    }

    return false;
}

bool Level::isPlayerOutsideLevelBounds() const {
    const RigidBody* playerBody = player->Body.get();
    const float outOfBoundsPadding = (float)(TILE_SIZE * 2);

    if (playerBody->Position.y > worldHeight + outOfBoundsPadding)
        return true;
    if (playerBody->Position.x + playerBody->Width < -outOfBoundsPadding)
        return true;
    if (playerBody->Position.x > worldWidth + outOfBoundsPadding)
        return true;

    return false;
}

void Level::respawnPlayer() {
    player->Body->Position = {(float)playerSpawnPosition.x, (float)playerSpawnPosition.y};
    player->Body->Velocity = {0, 0};
    player->Body->Grounded = false;
    player->Body->Floor = nullptr;
    cam.snapTo(playerCenterX());
}

void Level::update(float delta) {
    Physics::GetInstance().Update(delta);
    player->Update(delta);

    for (const unique_ptr<Collectible>& collectible : collectibles) {
        collectible->checkCollectedBy(*player->Body);
    }

    if (isTouchingHazard() || isPlayerOutsideLevelBounds()) {
        respawnPlayer();
    }

    cam.update(playerCenterX(), player->Body->Position.y, player->Body->Velocity.x, delta);
}

bool Level::isComplete() const {
    if (collectibles.empty())
        return false;

    for (const unique_ptr<Collectible>& collectible : collectibles) {
        if (!collectible->isCollected())
            return false;
    }

    return true;
}

void Level::drawBlocks() {
    for (const SDL_Rect& blockWorldRect : basicBlocks) {
        SDL_Rect blockScreenRect = cam.worldToScreenRect(blockWorldRect);
        if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W)
            continue;

        SDL_SetRenderDrawColor(renderer, GRAY, 255);
        SDL_RenderFillRect(renderer, &blockScreenRect);

        SDL_SetRenderDrawColor(renderer, BLACK, 255);
        SDL_RenderDrawRect(renderer, &blockScreenRect);
    }
}

void Level::drawMetalObject(const RigidBody& metalObject) {
    SDL_Rect blockScreenRect = cam.worldToScreenRect(metalObject.GetRect());
    if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W)
        return;

    if (metalObject.Static)
        SDL_SetRenderDrawColor(renderer, STEEL_BLUE, 255);
    else
        SDL_SetRenderDrawColor(renderer, WHITE, 255);

    SDL_RenderFillRect(renderer, &blockScreenRect);

    SDL_SetRenderDrawColor(renderer, BLACK, 255);
    SDL_RenderDrawRect(renderer, &blockScreenRect);
}

void Level::drawMetalObjects() {
    for (RigidBody* rb : Physics::GetInstance().MetalObjects) {
        if (rb == nullptr)
            continue;
        if (rb->type.find("hazard") != string::npos)
            continue;
        drawMetalObject(*rb);
    }
}

void Level::drawMetalHazardObject(const RigidBody& hazardObject, const SDL_Rect& blockScreenRect) {
    if (hazardObject.Static)
        SDL_SetRenderDrawColor(renderer, STEEL_BLUE, 255);
    else
        SDL_SetRenderDrawColor(renderer, WHITE, 255);

    SDL_RenderFillRect(renderer, &blockScreenRect);

    SDL_Rect innerRect = blockScreenRect;
    innerRect.x += 3;
    innerRect.y += 3;
    innerRect.w = max(0, innerRect.w - 6);
    innerRect.h = max(0, innerRect.h - 6);

    SDL_SetRenderDrawColor(renderer, RED, 255);
    SDL_RenderFillRect(renderer, &innerRect);
}

void Level::drawNormalHazardObject(const RigidBody& hazardObject, const SDL_Rect& blockScreenRect) {
    if (hazardObject.Static)
        SDL_SetRenderDrawColor(renderer, RED, 255);
    else
        SDL_SetRenderDrawColor(renderer, SKY_BLUE, 255);

    SDL_RenderFillRect(renderer, &blockScreenRect);
}

void Level::drawHazardObject(const RigidBody& hazardObject) {
    SDL_Rect blockScreenRect = cam.worldToScreenRect(hazardObject.GetRect());
    if (blockScreenRect.x + blockScreenRect.w < 0 || blockScreenRect.x > SCREEN_W)
        return;

    bool isMetalHazard = hazardObject.type.find("metal") != string::npos;

    if (isMetalHazard)
        drawMetalHazardObject(hazardObject, blockScreenRect);
    else
        drawNormalHazardObject(hazardObject, blockScreenRect);

    SDL_SetRenderDrawColor(renderer, BLACK, 255);
    SDL_RenderDrawRect(renderer, &blockScreenRect);
}

void Level::drawHazardObjects() {
    for (RigidBody* rb : Physics::GetInstance().HazardObjects) {
        if (rb == nullptr)
            continue;
        drawHazardObject(*rb);
    }
}

void Level::drawCollectibles() {
    for (const unique_ptr<Collectible>& collectible : collectibles) {
        collectible->draw(cam);
    }
}

void Level::draw() {
    drawBlocks();
    drawMetalObjects();
    drawHazardObjects();
    drawCollectibles();

    arrowIndicator.drawMagnetArrows(renderer, cam, *player, Physics::GetInstance().MetalObjects);
    player->Draw(&cam);
}
