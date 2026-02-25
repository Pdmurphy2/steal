/*Camera.hpp

Side scrolling camera that follows the player on the x-axis. Adds look ahead based 
on movement direction and speed, smooths camera movement, and keeps the camera view 
inside the world bounds.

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

    void setSmooth(float speed);

    void setStartThreshold(float start_velocity_threshold); // Look ahead when player reaches start velocity

    void setStopThreshold(float stop_velocity_threshold); // Look ahead stops when player reaches stop velocity

    void setMoveThresholds(float start, float stop); // Wrapper to set both thresholds

    void setTurnDelay(float seconds);

    void setRecenterSmooth(float speed);

    void setLookSmooth(float speed);

    void setMaxLookAheadSpeed(float pixelsPerSec);

    float getX() const; // camera X in world space

    void snapTo(float targetX);

    void update(float targetX, float targetVx, float dt);

    // Convert world rect to screen space
    SDL_Rect convertRectCoordinates(const SDL_Rect& worldRect) const;

    // Convert world x to screen space
    int convertWorldCoordinates(float worldX) const;
    
private:
    
    enum { // Direction state for look ahead
        DIRECTION_LEFT = -1,
        DIRECTION_STOPPED = 0,
        DIRECTION_RIGHT = 1
    };

    float halfScreenWidth() const;

    int movementDir(float playerVelocityX);

    // Look ahead offset
    float updateDesiredOffset(int dirNow, float speedScale, float dt);

    static float smoothToward(float current, float target, float speed, float dt);

    // Scale velocity 0-1
    float movementSpeedScale(float vx) const;

    // Max x so screen's right edge doesn't go past world's edge
    float maxCameraX() const;

    // Camera X as int rounded down
    int cameraIntX() const;

    // Clamp camera x axis to world bounds
    void clampToWorldBounds();


    int screen_width = 0, screen_height = 0; 
    int world_width = 0, world_height = 0;

    float x = 0.0; 
    float lookAhead = 0.0; // Look ahead offset
    float lookAheadDist = 100.0; // Max look ahead

    float startThreshold = 24.0;
    float stopThreshold = 12.0;
    float maxSpeed = 400.0;


    float turnDelay = 0.6; 
    float turnTimer = 0.0;

    float lookAheadSmooth = 8.0; 
    float smoothSpeed = 7.0;
    float recenterSmooth = 5.0;
    float reverseLookDamping = 0.2;
    
    int   facingDir = 0; 
    int   pendingDir = 0; // Direction for turning camera around
    int   moveDir = 0; 

};
