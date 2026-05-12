/*
References:
    - Lazy Foo's Productions: https://lazyfoo.net/tutorials/SDL/30_scrolling/index.php
    - Parallel Realities: https://www.parallelrealities.co.uk/tutorials/bad/bad5.php 
    - Study Plan Dev: https://www.studyplan.dev/sdl2/sdl2-cameras 
    - GameMaker Community: https://forum.gamemaker.io/index.php?threads%2Fmake-camera-lookahead-smooth.120473%2F& 
    - Math for Game Programmers: Juicing Your Cameras With Math: https://www.youtube.com/watch?app=desktop&v=tu-Qe66AvtY 
    - SDL2 Wiki: https://wiki.libsdl.org/SDL2/FrontPage
*/

#pragma once
#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>

class Camera {
public:

    Camera(int screen_w, int screen_h);
        void setScreenSize(int w, int h);
        void setWorldSize(int world_w, int world_h);
        void setLookAhead(float pixels);
        void setFollowSmooth(float speed);
        void setStartThreshold(float startThreshold); // Look ahead when player reaches start velocity
        void setStopThreshold(float stopThreshold); // Look ahead stops when player reaches stop velocity
        void setMoveThresholds(float start, float stop);
        void setTurnDelay(float seconds);
        void setRecenterSmooth(float speed);
        void setLookSmooth(float speed);
        void setMaxLookAheadSpeed(float speed);
        void setZoom(float cameraZoom);
        float getCameraX() const; // camera X in world
        float getCameraY() const; // camera Y in world
        float getZoom() const;
             
        SDL_Rect worldToScreenRect(const SDL_Rect& worldRect) const;  // Convert world rect to screen
        int worldToScreenX(float worldX) const;  // Convert world x to screen
        int worldToScreenY(float worldY) const;
        void snapTo(float targetX, float targetY);
        void update(float targetX, float targetY, float targetVx, float dt);
    
private:
    
    enum { // Direction state for look ahead
        DIRECTION_LEFT = -1,
        DIRECTION_STOPPED = 0,
        DIRECTION_RIGHT = 1
    };

    float halfScreenWidth() const;
    float halfScreenHeight() const;

    int movementDir(float playerVelocityX);

    float updateDesiredOffset(int currentMoveDirection, float speedScale, float dt);

    static float smoothToward(float current, float target, float speed, float dt);

    float movementSpeedScale(float vx) const; // Scale velocity 0-1

    float maxCameraX() const; // Max x so screen's right edge doesn't go past world's edge
    float maxCameraY() const;

    void clampToWorldBounds();

    


    int screen_width, screen_height;
    int world_width, world_height;

    float cameraX;
    float cameraY;
    float zoom;
    float smoothSpeedY;
    float lookAhead; // Look ahead offset
    float lookAheadDist; // Max look ahead

    float startThreshold;
    float stopThreshold;
    float maxSpeed;

    float turnDelay;
    float turnTimer;

    float lookAheadSmooth;
    float smoothSpeed;
    float recenterSmooth;
    float reverseLookDamping;
    
    int facingDir;
    int pendingDir; // Direction for turning camera around
    int moveDir;

};
