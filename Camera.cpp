#include <algorithm>
#include <cmath>
#include <SDL2/SDL.h>
#include "Camera.hpp"

using namespace std;

Camera::Camera(int screen_w, int screen_h) {
    screen_width = screen_w;
    screen_height = screen_h;
    world_width = 0;
    world_height = 0;

    cameraX = 0.0f;
    cameraY = 0.0f;
    zoom = 1.0f;
    smoothSpeedY = 5.0f;
    lookAhead = 0.0f;
    lookAheadDist = 100.0f;

    startThreshold = 24.0f;
    stopThreshold = 12.0f;
    maxSpeed = 400.0f;

    turnDelay = 0.6f;
    turnTimer = 0.0f;

    lookAheadSmooth = 8.0f;
    smoothSpeed = 7.0f;
    recenterSmooth = 5.0f;
    reverseLookDamping = 0.2f;

    facingDir = DIRECTION_STOPPED;
    pendingDir = DIRECTION_STOPPED;
    moveDir = DIRECTION_STOPPED;
}


void Camera::setScreenSize(int w, int h) { 
    screen_width = max(1, w); 
    screen_height = max(1, h); 
    clampToWorldBounds(); 
}

void Camera::setWorldSize(int world_w, int world_h) {
    world_width = world_w;
    world_height = world_h;
    clampToWorldBounds();
}

void Camera::setLookAhead(float pixels) {lookAheadDist = pixels;}

void Camera::setFollowSmooth(float speed) {smoothSpeed = speed;}

void Camera::setStartThreshold(float start) {
    startThreshold = std::max(0.0f, start);
    if (startThreshold < stopThreshold) {
        stopThreshold = startThreshold;
    }
}

void Camera::setStopThreshold(float stop) {
    stopThreshold = std::max(0.0f, stop);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

// Wrapper to set both thresholds
void Camera::setMoveThresholds(float start, float stop) {
    startThreshold = max<float>(0.0, start);
    stopThreshold = max<float>(0.0, stop);
    if (startThreshold < stopThreshold) {
        startThreshold = stopThreshold;
    }
}

void Camera::setTurnDelay(float seconds) {turnDelay = seconds;}

void Camera::setRecenterSmooth(float speed) {recenterSmooth = speed;}

void Camera::setLookSmooth(float speed) {lookAheadSmooth = speed;}

void Camera::setMaxLookAheadSpeed(float speed) {maxSpeed = max<float>(0.0, speed);}

void Camera::setZoom(float cameraZoom) {
    zoom = max(1.0f, cameraZoom);
    clampToWorldBounds();
}

// Camera X in world space
float Camera::getCameraX() const {return cameraX;}

// Camera Y in world space
float Camera::getCameraY() const {return cameraY;}

float Camera::getZoom() const {return zoom;}

void Camera::snapTo(float targetX, float targetY) {
    cameraX = targetX - halfScreenWidth();
    cameraY = targetY - halfScreenHeight();
    lookAhead = 0.0;
    turnTimer = 0.0;
    facingDir = DIRECTION_STOPPED;
    pendingDir = DIRECTION_STOPPED;
    moveDir = DIRECTION_STOPPED;
    clampToWorldBounds();
}

void Camera::update(float targetX, float targetY, float targetVx, float dt) {
    if (dt <= 0.0) return;

    int currentMoveDirection = movementDir(targetVx);
    float speedScale = movementSpeedScale(targetVx); // 0-1 scale
    float desiredOffset = updateDesiredOffset(currentMoveDirection, speedScale, dt);
    bool recentering = (desiredOffset == 0.0);
    float speed = lookAheadSmooth;
    if (recentering)
        speed = recenterSmooth;
    bool reversingLook = (lookAhead * desiredOffset < 0.0);
    
    // Slow down reversal flips
    if (reversingLook) speed *= reverseLookDamping; // Less jarring transition
    lookAhead = smoothToward(lookAhead, desiredOffset, speed, dt);
    
    float horizontalBias = (screen_width / zoom) * 0.40f;
    float desiredX = targetX - horizontalBias + lookAhead;
    float desiredY = targetY - halfScreenHeight();

    cameraX = smoothToward(cameraX, desiredX, smoothSpeed, dt);
    cameraY = smoothToward(cameraY, desiredY, smoothSpeedY, dt);
    clampToWorldBounds();
}

// Convert world rect to camera space
SDL_Rect Camera::worldToScreenRect(const SDL_Rect& worldRect) const {
    SDL_Rect screenRect = worldRect;
    screenRect.x = (int)round((float)worldRect.x - cameraX);
    screenRect.y = (int)round(worldRect.y - cameraY);
    return screenRect;
}

// Convert world x to camera space
int Camera::worldToScreenX(float worldX) const {
    return (int)std::round(worldX - cameraX);
}

int Camera::worldToScreenY(float worldY) const {
    return (int)std::round(worldY - cameraY);
}

float Camera::halfScreenWidth() const {
    return ((float)screen_width / zoom) * 0.5f;
}

float Camera::halfScreenHeight() const {
    return ((float)screen_height / zoom) * 0.5f;
}

int Camera::movementDir(float playerVelocityX) {
    
    float absVelocityX = fabs(playerVelocityX);

    if (moveDir == DIRECTION_STOPPED) {
        if (absVelocityX >= startThreshold) {
            if (playerVelocityX >= 0.0)
                moveDir = DIRECTION_RIGHT;
            else
                moveDir = DIRECTION_LEFT;
        }
        return moveDir;
    }

    if (absVelocityX <= stopThreshold) {
        moveDir = DIRECTION_STOPPED;
        return moveDir;
    }

    // Decide direction based on player's velocity
    if (playerVelocityX >= startThreshold) moveDir = DIRECTION_RIGHT;
    else if (playerVelocityX <= -startThreshold) moveDir = DIRECTION_LEFT;
    return moveDir;
}

float Camera::updateDesiredOffset(int currentMoveDirection, float speedScale, float dt) {

    // Player reverse direction
    if (turnTimer <= 0.0 && currentMoveDirection != DIRECTION_STOPPED && facingDir != DIRECTION_STOPPED && currentMoveDirection != facingDir) {
        pendingDir = currentMoveDirection;
        turnTimer = turnDelay;
    }

    // Player returns direction to camera's direction
    if (turnTimer > 0.0 && currentMoveDirection != DIRECTION_STOPPED && currentMoveDirection == facingDir) {
        turnTimer = 0.0;
    }

    // While the turn delay is active, keep look ahead centered
    if (turnTimer > 0.0) {
        turnTimer -= dt;
        if (turnTimer <= 0.0) {
            facingDir = pendingDir; // allow look ahead to flip after delay
        }
        return 0.0;
    }

    if (currentMoveDirection == DIRECTION_STOPPED) { // keep look ahead centered
        return 0.0;
    }

    facingDir = currentMoveDirection;
    return (float)facingDir * lookAheadDist * speedScale;
}

float Camera::smoothToward(float current, float target, float speed, float dt) {
    float t = 1.0 - exp(-speed * dt);
    return current + (target - current) * t;
}

// Scale velocity on a 0-1 scale
float Camera::movementSpeedScale(float vx) const {
    if (maxSpeed <= 0.0) return 1.0;
    float s = fabs(vx) / maxSpeed;
    return clamp<float>(s, 0.0, 1.0);
}

// Camera stays within world X bounds
float Camera::maxCameraX() const {
    float visibleWidth = (float)screen_width / zoom;
    return std::max(0.0f, (float)world_width - visibleWidth);
}

float Camera::maxCameraY() const {
    float visibleHeight = (float)screen_height / zoom;
    return std::max(0.0f, (float)world_height - visibleHeight);
}

void Camera::clampToWorldBounds() {
    if (world_width > 0) {
        float maxX = maxCameraX();
        cameraX = clamp<float>(cameraX, 0.0, maxX);
    }

    if (world_height > 0) {
        float maxY = maxCameraY();
        cameraY = clamp<float>(cameraY, 0.0, maxY);
    }
}
