#pragma once
#include "Math.hpp"
#include "RigidBody.hpp"
#include "Buffer.hpp"
#include "Sprite.hpp"
#include "AnimatedSprite.hpp"
#include "Camera.hpp"
#include "Sound.hpp"
#include <SDL2/SDL.h>
#include <memory>
#include <string>

struct Mix_Chunk;

class Player : public Sound 
{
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
        std::unique_ptr<RigidBody> Body;
        AnimatedSprite Character;
        Sound Sound;

    public:
        Player(std::string filename, SDL_Renderer* renderer);
        ~Player();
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
        void clearInputState();
        void Jump();

private:
    static constexpr int JUMPRIGHT_ROW = 0;
    static constexpr int JUMPLEFT_ROW = 1;
    static constexpr int RIGHT_ROW = 2;
    static constexpr int LEFT_ROW = 3;
    static constexpr int PLAYER_SIZE = 16;
    const float MAX_SPEED = 400.0;
    const float ACCELERATION = 1200.0;
    const float JUMP_FORCE = 300.0;
    const float MAGNET_FORCE = 80000.0;
    const float MAGNET_RADIUS = 260.0;
    const float MIN_MAGNET_DISTANCE = 96.0;
    const float ROCKET_JUMP_SCALE = 1.5f;
    const float AIR_PUSH_SCALE = 0.4f;
    bool facingRight = true;
    Mix_Chunk* pullSound = nullptr;
    Mix_Chunk* pushSound = nullptr;
    Mix_Chunk* jumpSound = nullptr;
    int pullChannel = -1;
    int pushChannel = -1;

        static bool isLineWithinRange(float lineAxisStart, float lineDelta, float obstacleRangeStart, float obstacleRangeEnd,
                                    float& overlapLineStart, float& overlapLineEnd);
        static bool lineHitsObstacle(const Vector2& start, const Vector2& end, const RigidBody& obstacle);
        Vector2 MovementDirection();
        void UpdateAnimation(const Vector2& moveDirection);
        void ClampSpeed();
        void ResetPushTakeoffGrace();
        Vector2 ApplyMagnetForces(float delta);
        void ApplyPushRecoil(const Vector2& totalMagnetForce);
        void ResetGroundedBuffer();
        void HandleBufferedJump();
};
