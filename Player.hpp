#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Buffer.hpp"
#include "Sprite.hpp"
#include "AnimatedSprite.hpp"
#include "Camera.hpp"
#include <SDL2/SDL.h>
#include <string>

class Player {
public:
    bool MoveLeft = false;
    bool MoveRight = false;
    bool MetalPush = false;
    bool MetalPull = false;
    bool PreviewPush = false;
    bool PreviewPull = false;
    bool isAlive = true;

    Buffer Grounded = Buffer(7);
    Buffer Jumping = Buffer(7);
    Buffer PushTakeoffGrace = Buffer(7);
    RigidBody* Body = nullptr;
    AnimatedSprite Character;

private:
    const float MAX_SPEED = 400.0;
    const float ACCELERATION = 1200.0;
    const float JUMP_FORCE = 300.0;
    const float MAGNET_FORCE = 80000.0;
    const float MAGNET_RADIUS = 260.0;
    const float MIN_MAGNET_DISTANCE = 96.0;
    const float ROCKET_JUMP_SCALE = 1.5f;
    const float AIR_PUSH_SCALE = 0.4f;

    Vector2 MovementDirection();
    void ClampSpeed();
    void ResetPushTakeoffGrace();
    Vector2 ApplyMagnetForces(float delta);
    void ApplyPushRecoil(const Vector2& totalMagnetForce);
    void ResetGroundedBuffer();
    void HandleBufferedJump();

public:
    Player(std::string filename, SDL_Renderer* renderer);
    float getMaxSpeed() const;
    float getMagnetRadius() const;
    float getMagnetInfluenceScale(float distance) const;
    bool isValidMagnetTarget(const RigidBody* target) const;
    bool isPushingMetal() const;
    bool isPullingMetal() const;
    bool isPreviewingPush() const;
    bool isPreviewingPull() const;
    void Input(SDL_Event event);
    void Move(float delta);
    void Update(float delta);
    void Draw(Camera* cam);
    void Jump();
};
