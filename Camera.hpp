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
*/

#pragma once
#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include "Camera.hpp"

using namespace std;

class Camera {
public:
//===================== Constructor ====================================
    Camera(int screen_w, int screen_h);

//===================== Setters ========================================

    // Screen size in pixels
    void setScreenSize(int w, int h);

    // World size in pixels
    void setWorldSize(int world_w, int world_h);

    // Look ahead distance at max speed
    void setLookAhead(float pixels);

    // How quickly the camera physically moves to follow player
    void setSmooth(float speed);

    // Don't look ahead until player is moving passed a certain velocity
    void setStartThreshold(float start_velocity_threshold);

    // Stop looking ahead when player is below a certain velocity threshold
    void setStopThreshold(float stop_velocity_threshold);

    // Wrapper to set both thresholds in one call
    void setMoveThresholds(float start, float stop);

    // Delay in seconds before flipping look ahead direction
    void setTurnDelay(float seconds);

    // How fast look ahead returns to center when desired look ahead is 0
    void setRecenterSmooth(float speed);

    // How fast the camera fully looks ahead
    void setLookSmooth(float speed);

    // Max speed for look ahead
    void setMaxSpeed(float pixelsPerSec);

//==================== Getters ==========================================

    // camera X in world space
    float getX() const;

//==================== Methods ==========================================

    // Snap camera to targetX and reset camera movement settings
    void snapTo(float targetX);

    // Update camera
    void update(float targetX, float targetVx, float dt);

    // Converts world rect coordinates to camera screen and snaps to nearest pixel
    SDL_Rect apply(const SDL_Rect& worldRect) const {
        SDL_Rect screenRect = worldRect;
        screenRect.x = (int)round((float)worldRect.x - x);
        return screenRect;
    }

    // Converts world x coordinate to camera screen and snaps to nearest pixel
    int applyX(float worldX) const {
        return (int)round(worldX - x);
    }

private:
    
    // Direction state for look ahead
    enum {
        DIRECTION_LEFT = -1,
        DIRECTION_STOPPED = 0,
        DIRECTION_RIGHT = 1
    };

    // Helper to get half screen width
    float halfScreenWidth() const;

    // Decide if player is moving left, right, or stopped
    int movementDir(float playerVelocityX);

    // Desired look ahead offset by pixels
    float updateDesiredLook(int dirNow, float speedScale, float dt);

    // Move towards target smoothly using exponential smoothing
    static float smoothToward(float current, float target, float speed, float dt);

    // Converts velocity to a 0-1 scale for look ahead
    float movementSpeedScale(float vx) const;

    // Largest camera X so screen's right edge doesn't go pass world's edge
    float maxCameraX() const;

<<<<<<< HEAD
    // Camera X as an int rounded down
    int cameraIntX() const;

=======
>>>>>>> c415494072d190c0fb36fb3c0f7c6da03b4707cc
    // Clamp camera X to world bounds
    void clampToWorldBounds();

//======================== Variables ============================================

    // ***** Dimensions *****
    int screen_width = 0, screen_height = 0; // Screen size
    int world_width = 0, world_height = 0;   // Level size

    // ***** Camera position and offset distance *****
    float x = 0.0; // Camera world X (top left of screen)
    float lookAhead = 0.0; // Smoothed Look ahead offset (pixels)
    float lookAheadDist = 100.0; // Max look ahead offset distance (pixels)

    // ***** Movement interpretation *****
    float startThreshold = 24.0; // Player considered moving when |vx| >= startThreshold
    float stopThreshold = 12.0; // Player considered stopped when |vx| <= stopThreshold
    float maxSpeed = 400.0; // Player's max speed for scaling look-ahead (px/sec)

    // ***** Reverse offset timers / delay *****
    float turnDelay = 0.6; // Wait this long before flipping look ahead offset (seconds)
    float turnTimer = 0.0; // Timer for turn delay (seconds)

    // ***** Follow / look tuning variables *****
    float lookAheadSmooth = 8.0; // Look ahead smoothing while moving
    float smoothSpeed = 7.0; // How fast the camera follows (higher = snappier)
    float recenterSmooth = 5.0; // Look ahead smoothing while stopping
    float reverseLookDamping = 0.2; // Dampen look ahead when it reverses direction
    
    // ***** Direction state: Left = -1, Stopped = 0, Right = 1 *****
    int   facingDir = 0; // Direction of look ahead offset (-1, 0, 1)
    int   pendingDir = 0; // Direction to switch to after turn delay (-1, 0, 1)
    int   moveDir = 0; // Direction from velocity (-1, 0, 1)

};
