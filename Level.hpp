#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include "ArrowIndicator.hpp"
#include "Camera.hpp"
#include "Global.h"
#include "MovingPlatform.hpp"

class Collectible;
class Player;
class RigidBody;

class Level {
public:
    static constexpr int TILE_SIZE = 16;

    Level(SDL_Renderer* renderer, const std::string& filePath);
    ~Level();

    void handleEvent(const SDL_Event& event);
    void update(float delta);
    bool isComplete() const;
    bool hasFailed() const;
    void clearPlayerInput();
    void setCameraZoom(float zoom);
    float getCameraX() const;
    void draw();

private:
    SDL_Renderer* renderer = nullptr;
    std::unique_ptr<Player> player;
    Camera cam;
    ArrowIndicator arrowIndicator;
    std::vector<std::unique_ptr<RigidBody>> rigidBodies;
    std::vector<std::unique_ptr<Collectible>> collectibles;
    std::vector<SDL_Rect> basicBlocks;
    std::vector<std::unique_ptr<MovingPlatform>> movingPlatforms;
    SDL_Point playerSpawnPosition = {0, 0};
    int worldWidth = 0;
    int worldHeight = 0;
    bool levelFailed = false;

    struct MetalObjectData {
        int tileX = 0;
        int tileY = 0;
        bool isStatic = false;
    };

    struct HazardObjectData {
        int tileX = 0;
        int tileY = 0;
        bool isStatic = false;
    };

    struct MetalHazardObjectData {
        int tileX = 0;
        int tileY = 0;
        bool isStatic = false;
    };

    struct CollectibleData {
        std::string spriteName;
        int tileX = 0;
        int tileY = 0;
    };

    struct MovingPlatformData {
        int startTileX = 0;
        int startTileY = 0;
        int widthTiles = 1;
        int heightTiles = 1;
        int endTileX = 0;
        int endTileY = 0;
    };
    
    struct ParsedLevelData {
        int tileWidth = 0;
        int tileHeight = 0;
        bool hasPlayerSpawn = false;
        SDL_Point playerSpawnTile = {0, 0};
        std::vector<std::string> rows;
        std::vector<MetalObjectData> metalObjects;
        std::vector<HazardObjectData> hazardObjects;
        std::vector<MetalHazardObjectData> metalHazardObjects;
        std::vector<CollectibleData> collectibles;
        std::vector<MovingPlatformData> movingPlatform;
    };

    static const char EMPTY_TILE = '.';
    static const char PLAYER_SPAWN_TILE = 'x';
    static const char BLOCK_TILE = '#';
    static const char WORLD_WALL_TILE = '|';
    static const char WORLD_FLOOR_TILE = '_';
    static const char METAL_TILE = 'm';
    static const char FIXED_METAL_TILE = 'M';
    static const char HAZARD_TILE = 'h';
    static const char FIXED_HAZARD_TILE = 'H';
    static const char METAL_HAZARD_TILE = 'w';
    static const char FIXED_METAL_HAZARD_TILE = 'W';
    static const char CROWN_TILE = 'C';
    static const char COIN_BAG_TILE = '$';
    static const char GEM_TILE = '*';
    static const char MOV_PLATFORM_START = 'S';
    static const char MOV_PLATFORM_TRACK = ':';
    static const char MOV_PLATFORM_END = 'F';

    static bool isSolidTile(char tile);
    static std::string tileErrorMessage(const std::string& filePath, char tile, int tileX, int tileY);
    static void parseTile(ParsedLevelData& levelData, const std::string& filePath, char tile, int tileX, int tileY);
    static ParsedLevelData readLevelFile(const std::string& filePath);
    void loadFromFile(const std::string& filePath);
    void addBlocks(const std::vector<std::string>& rows);
    void addFixedHazards(const std::vector<std::string>& rows);
    void addMovingPlatforms(const std::vector<std::string>& rows);
    
    RigidBody& addRigidBody(float x, float y, float width, float height, bool isStatic, const std::string& type = "");
    void addBlock(int tileX, int tileY, int tileWidthInTiles = 1, int tileHeightInTiles = 1);
    void addMetalObject(int tileX, int tileY, bool isStatic, int tileWidthInTiles = 1, int tileHeightInTiles = 1);
    void addHazardObject(int tileX, int tileY, bool isStatic, int tileWidthInTiles = 1, int tileHeightInTiles = 1);
    void addMetalHazardObject(int tileX, int tileY, bool isStatic);
    void addCollectible(const std::string& spriteName, int tileX, int tileY);
    void addMovingPlatform(const MovingPlatformData& data);

    static SDL_Rect shrinkRect(SDL_Rect rect, int shrinkX, int shrinkY);
    static bool rectanglesAreSeparated(const SDL_Rect& firstRect, const SDL_Rect& secondRect);
    float playerCenterX() const;
    float playerCenterY() const;
    bool isTouchingHazard() const;
    bool isPlayerOutsideLevelBounds() const;
    void drawBlocks();
    void drawMetalObject(const RigidBody& metalObject);
    void drawMetalObjects();
    void drawMetalHazardObject(const RigidBody& hazardObject, const SDL_Rect& blockScreenRect);
    void drawNormalHazardObject(const RigidBody& hazardObject, const SDL_Rect& blockScreenRect);
    void drawHazardObject(const RigidBody& hazardObject);
    void drawHazardObjects();
    void drawCollectibles();
    void drawMovingPlatforms();
};
