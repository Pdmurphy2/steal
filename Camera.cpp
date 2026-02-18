#pragma once
#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include "Camera.hpp"

using namespace std;

//===================== Constructor ====================================
Camera::Camera(int screen_w, int screen_h) : screen_width(screen_w), screen_height(screen_h) {}

//===================== Setters ========================================

// Screen size in pixels
void Camera::setScreenSize(int w, int h) { 
    screen_width = max(1, w); 
    screen_height = max(1, h); 
    clampToWorldBounds(); 
}

// World size in pixels
void Camera::setWorldSize(int world_w, int world_h) {
    world_width = world_w;
    world_height = world_h;
    clampToWorldBounds();
}

// Look ahead distance at max speed
void Camera::setLookAhead(float pixels) {lookAheadDist = pixels;}

// How quickly the camera physically moves to follow player
void Camera::setSmooth(float speed) {smoothSpeed = speed;}

// Don't look ahead until player is moving passed a certain velocity
void Camera::setStartThreshold(float start_velocity_threshold) {
    startThreshold = max<float>(0.0, start_velocity_threshold);
    if (startThreshold < stopThreshold) {
        stopThreshold = startThreshold;
    }
}

// Stop looking ahead when player is below a certain velocity threshold
void Camera::setStopThreshold(float stop_velocity_threshold) {
    stopThreshold = max<float>(0.0, stop_velocity_threshold);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

// Wrapper to set both thresholds in one call
void Camera::setMoveThresholds(float start, float stop) {
    startThreshold = max<float>(0.0, start);
    stopThreshold = max<float>(0.0, stop);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

// Delay in seconds before flipping look ahead direction
void Camera::setTurnDelay(float seconds) {turnDelay = seconds;}

// How fast look ahead returns to center when desired look ahead is 0
void Camera::setRecenterSmooth(float speed) {recenterSmooth = speed;}

// How fast the camera fully looks ahead
void Camera::setLookSmooth(float speed) {lookAheadSmooth = speed;}

// Max speed for look ahead
void Camera::setMaxSpeed(float pixelsPerSec) {maxSpeed = max<float>(0.0, pixelsPerSec);}

//==================== Getters ==========================================

// camera X in world space
float Camera::getX() const {return x;}

//==================== Methods ==========================================

// Snap camera to targetX and reset camera movement settings
void Camera::snapTo(float targetX) {
    x = targetX - halfScreenWidth();
    lookAhead = 0.0;
    turnTimer = 0.0;
    facingDir = DIRECTION_STOPPED;
    pendingDir = DIRECTION_STOPPED;
    moveDir = DIRECTION_STOPPED;
    clampToWorldBounds();
}

// Update camera
void Camera::update(float targetX, float targetVx, float dt) {
    if (dt <= 0.0) return;

    int dirNow = movementDir(targetVx);  // Decides a direction based on targets velocity
    float speedScale = movementSpeedScale(targetVx);  // Scale look ahead speed based on velocity
    float desiredLook = updateDesiredLook(dirNow, speedScale, dt); // Get desired look ahead offset based on dirNow and speedScale

    // Smooth look ahead toward desired offset
    bool recentering = (desiredLook == 0.0);
    float speed = recentering ? recenterSmooth : lookAheadSmooth;
    bool reversingLook = (lookAhead * desiredLook < 0.0);
    if (reversingLook) speed *= reverseLookDamping;
    lookAhead = smoothToward(lookAhead, desiredLook, speed, dt);

    // Desired camera x position is on target with look ahead offset
    float desiredX = (targetX - halfScreenWidth()) + lookAhead;
    if (world_width > 0) {desiredX = clamp<float>(desiredX, 0.0, maxCameraX());}

    // Smooth camera movement towards desiredX
    x = smoothToward(x, desiredX, smoothSpeed, dt);

    // Clamp camera position to stay within world bounds
    clampToWorldBounds();
}

// Converts world rect coordinates to camera screen by subtracting camera int(x)
SDL_Rect Camera::apply(const SDL_Rect& worldRect) const {
    SDL_Rect screen_rect =  worldRect;
    int cam_x = cameraIntX();
    screen_rect.x -= cam_x;
    return screen_rect;
}

// Converts world x coordinates to camera screen by subtracting camera int(x)
int Camera::applyX(float worldX) const {
    int cam_x = cameraIntX();
    return (int)floor(worldX) - cam_x;
}

// Helper to get half screen width
float Camera::halfScreenWidth() const {
    return (float)screen_width * 0.5;
}

// Decide if player is moving left, right, or stopped
int Camera::movementDir(float playerVelocityX) {
    
    float absVelocityX = fabs(playerVelocityX);

    // When DIRECTION_STOPPED
    if (moveDir == DIRECTION_STOPPED) {
        if (absVelocityX >= startThreshold) { // Check if they are moving above startThreshold
            moveDir = (playerVelocityX >= 0.0) ? DIRECTION_RIGHT : DIRECTION_LEFT;
        }
        return moveDir;
    }

    // Switch to DIRECTION_STOPPED when abs velocity is below stopThreshold
    if (absVelocityX <= stopThreshold) {
        moveDir = DIRECTION_STOPPED;
        return moveDir;
    }

    // Decide direction based on player's velocity
    if (playerVelocityX >= startThreshold) moveDir = DIRECTION_RIGHT;
    else if (playerVelocityX <= -startThreshold) moveDir = DIRECTION_LEFT;
    return moveDir;
}

// Desired look ahead offset by pixels
float Camera::updateDesiredLook(int dirNow, float speedScale, float dt) {

    // If player reverses direction, start a turn delay timer
    if (turnTimer <= 0.0 && dirNow != DIRECTION_STOPPED && facingDir != DIRECTION_STOPPED && dirNow != facingDir) {
        pendingDir = dirNow;
        turnTimer = turnDelay;
    }

    // If the player goes back to camera's current facing direction
    if (turnTimer > 0.0 && dirNow != DIRECTION_STOPPED && dirNow == facingDir) {
        turnTimer = 0.0;
    }

    // While the turn delay is active, keep look ahead centered
    if (turnTimer > 0.0) {
        turnTimer -= dt;
        if (turnTimer <= 0.0) {
            facingDir = pendingDir; // allow look-ahead to flip after delay
        }
        return 0.0;
    }

    // If stopped then keep look ahead centered
    if (dirNow == DIRECTION_STOPPED) {
        return 0.0;
    }

    // look ahead in dirNow direction
    facingDir = dirNow;
    return (float)facingDir * lookAheadDist * speedScale;
}

// Move towards target smoothly using exponential smoothing
float Camera::smoothToward(float current, float target, float speed, float dt) {
    float t = 1.0 - exp(-speed * dt);
    return current + (target - current) * t;
}

// Converts velocity to a 0-1 scale for look ahead
float Camera::movementSpeedScale(float vx) const {
    if (maxSpeed <= 0.0) return 1.0;
    float s = fabs(vx) / maxSpeed;
    return clamp<float>(s, 0.0, 1.0);
}

// Largest camera X so screen's right edge doesn't go pass world's edge
float Camera::maxCameraX() const {
    return max<float>(0.0, (float)world_width - (float)screen_width);
}

// Camera X as an int rounded down
int Camera::cameraIntX() const {
    return (int)floor(x);
}

// Clamp camera X to world bounds
void Camera::clampToWorldBounds() {
    if (world_width <= 0) return;
    float maxX = maxCameraX();
    x = clamp<float>(x, 0.0, maxX);
}
