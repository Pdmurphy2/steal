#include "Math.hpp"
#include "Physics.hpp"
#include "RigidBody.hpp"
#include "Player.hpp"
#include "Camera.hpp"
#include "Sprite.hpp"
#include "AnimatedSprite.hpp"
#include <SDL2/SDL.h>
#include <algorithm>
#include <cmath>
#include <SDL2/SDL_mixer.h>
#include <string>

bool Player::isLineWithinRange(float lineAxisStart, float lineDelta, float obstacleRangeStart, float obstacleRangeEnd,
                               float& overlapLineStart, float& overlapLineEnd) {
    // If line barely moves then check if it's already in range
    const float EPSILON = 0.00001f;
    if (std::abs(lineDelta) <= EPSILON)
        return lineAxisStart >= obstacleRangeStart && lineAxisStart <= obstacleRangeEnd;

    float inverseAxisDelta = 1.0f / lineDelta;

    // Find where the line enters and leaves this obstacle's range
    float enterLinePosition = (obstacleRangeStart - lineAxisStart) * inverseAxisDelta;
    float leaveLinePosition = (obstacleRangeEnd - lineAxisStart) * inverseAxisDelta;
    if (enterLinePosition > leaveLinePosition)
        std::swap(enterLinePosition, leaveLinePosition);

    // Keep the part of the line that overlaps on every checked axis
    overlapLineStart = std::max(overlapLineStart, enterLinePosition);
    overlapLineEnd = std::min(overlapLineEnd, leaveLinePosition);
    return overlapLineEnd >= overlapLineStart;
}

bool Player::lineHitsObstacle(const Vector2& start, const Vector2& end, const RigidBody& obstacle) {
    Vector2 lineDelta = end - start;
    float overlapStartLinePosition = 0.0f;
    float overlapEndLinePosition = 1.0f;

    // The line hits when it's within both (x,y) axes
    if (!isLineWithinRange(start.x, lineDelta.x, obstacle.Position.x, obstacle.Position.x + obstacle.Width, overlapStartLinePosition, overlapEndLinePosition))
        return false;
    if (!isLineWithinRange(start.y, lineDelta.y, obstacle.Position.y, obstacle.Position.y + obstacle.Height, overlapStartLinePosition, overlapEndLinePosition))
        return false;

    return true;
}

void Player::loadSounds() {
    pullSound = Mix_LoadWAV("resources/audio/magnetPull_final.wav");
    pushSound = Mix_LoadWAV("resources/audio/magnet repel_final.wav");
    jumpSound = Mix_LoadWAV("resources/audio/jump.wav");
}

void Player::unloadSounds() {
    if (pullSound != nullptr) {
        Mix_FreeChunk(pullSound);
        pullSound = nullptr;
    }

    if (pushSound != nullptr) {
        Mix_FreeChunk(pushSound);
        pushSound = nullptr;
    }

    if (jumpSound != nullptr) {
        Mix_FreeChunk(jumpSound);
        jumpSound = nullptr;
    }
}

void Player::playPullSound() {
    if (pullSound == nullptr || pullChannel != -1)
        return;

    pullChannel = Mix_PlayChannel(-1, pullSound, -1);
}

void Player::playPushSound() {
    if (pushSound == nullptr || pushChannel != -1)
        return;

    pushChannel = Mix_PlayChannel(-1, pushSound, -1);
}

void Player::playJumpSound() {
    if (jumpSound == nullptr)
        return;

    Mix_PlayChannel(-1, jumpSound, 0);
}

void Player::stopPullSound() {
    if (pullChannel == -1)
        return;

    Mix_HaltChannel(pullChannel);
    pullChannel = -1;
}

void Player::stopPushSound() {
    if (pushChannel == -1)
        return;

    Mix_HaltChannel(pushChannel);
    pushChannel = -1;
}

Player::Player(std::string filename, SDL_Renderer* renderer) : Character(renderer, filename) {
    loadSounds();
    Character.SetSize(PLAYER_SIZE, PLAYER_SIZE);
    Body = std::make_unique<RigidBody>(Vector2{0, 400}, Character.Size().x, Character.Size().y, false);
    Character.SetRow(RIGHT_ROW);
    Character.Set(0);
    Character.Pause();
}

Player::~Player() {
    stopPullSound();
    stopPushSound();
    unloadSounds();
}

Vector2 Player::MovementDirection() {
    //If SOCD or no input: don't move
    if (MoveRight == MoveLeft) 
        return {0, 0};
    if (MoveRight) return {1, 0};
    if (MoveLeft) return {-1, 0};
    return {0, 0};
}

void Player::UpdateAnimation(const Vector2& moveDirection) {
    if (moveDirection.x > 0 && !Jumping.isActive()) {
        facingRight = true;
        Character.SetRow(RIGHT_ROW);
        Character.Play();
        return;
    }

    if (moveDirection.x < 0 && !Jumping.isActive()) {
        facingRight = false;
        Character.SetRow(LEFT_ROW);
        Character.Play();
        return;
    }

    if (moveDirection.x < 0 && Jumping.isActive()){
        facingRight = false;
        Character.SetRow(JUMPLEFT_ROW);
        Character.Play();
        return;
    }

    if (moveDirection.x > 0 && Jumping.isActive()){
        facingRight = true;
        Character.SetRow(JUMPRIGHT_ROW);
        Character.Play();
        return;
    }

    if (facingRight)
        Character.SetRow(RIGHT_ROW);
    else
        Character.SetRow(LEFT_ROW);

    Character.Pause();
    Character.Set(0);
}

void Player::ClampSpeed() {
    if (Body->Velocity.x > MAX_SPEED) Body->Velocity.x = MAX_SPEED;
    if (Body->Velocity.x < -MAX_SPEED) Body->Velocity.x = -MAX_SPEED;
}

float Player::getMaxSpeed() const {return MAX_SPEED;} // Get max speed for camera

float Player::getMagnetRadius() const {return MAGNET_RADIUS;}

// Magnet force gets weaker the farther away from player
float Player::getMagnetInfluenceScale(float distance) const {
    if (distance <= 0.0f)
        return 1.0f;
    if (distance >= MAGNET_RADIUS)
        return 0.0f;

    // Smoothstep falloff
    float normalizedDistance = std::clamp(distance / MAGNET_RADIUS, 0.0f, 1.0f);
    float falloff = normalizedDistance * normalizedDistance * (3.0f - (2.0f * normalizedDistance));
    return 1.0f - falloff;
}

bool Player::isValidMagnetTarget(const RigidBody* target) const {
    if (Body == nullptr || target == nullptr || target == Body.get())
        return false;

    Vector2 playerCenter = Body->Center();
    Vector2 targetCenter = target->Center();
    if (playerCenter.DistanceTo(targetCenter) > MAGNET_RADIUS)
        return false;

    // Obstacle bodies between the player and the target stops the magnet effect
    for (RigidBody* obstacle : Physics::GetInstance().Objects) {
        if (obstacle == nullptr || obstacle == Body.get() || obstacle == target)
            continue;
        if (!obstacle->BlocksMagnetism)
            continue;
        if (lineHitsObstacle(playerCenter, targetCenter, *obstacle))
            return false;
    }

    return true;
}

bool Player::isPushingMetal() const {
    return MetalPush && !MetalPull;
}

bool Player::isPullingMetal() const {
    return MetalPull && !MetalPush;
}

bool Player::isPreviewingPush() const {
    return !isPushingMetal() && !isPullingMetal() && PreviewPush && !PreviewPull;
}

bool Player::isPreviewingPull() const {
    return !isPushingMetal() && !isPullingMetal() && PreviewPull && !PreviewPush;
}

void Player::Input(SDL_Event event) {
    SDL_Keycode key = event.key.keysym.sym;

    if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = true;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = true;
        else if (key == SDLK_LSHIFT || key == SDLK_j) {
            MetalPush = true;
            playPushSound();
        } else if (key == SDLK_LCTRL || key == SDLK_k) {
            MetalPull = true;
            playPullSound();
        } else if (key == SDLK_u) {
            PreviewPush = true;
        } else if (key == SDLK_i) {
            PreviewPull = true;
        } else if (key == SDLK_w || key == SDLK_UP || key == SDLK_SPACE) {
            Jump();
        }
        return;
    }

    if (event.type == SDL_KEYUP) {
        if (key == SDLK_a || key == SDLK_LEFT)
            MoveLeft = false;
        else if (key == SDLK_d || key == SDLK_RIGHT)
            MoveRight = false;
        else if (key == SDLK_LSHIFT || key == SDLK_j) {
            MetalPush = false;
            stopPushSound();
        } else if (key == SDLK_LCTRL || key == SDLK_k) {
            MetalPull = false;
            stopPullSound();
        } else if (key == SDLK_u) {
            PreviewPush = false;
        } else if (key == SDLK_i) {
            PreviewPull = false;
        }
    }
}

void Player::Move(float delta) {
    Vector2 moveDirection = MovementDirection();
    UpdateAnimation(moveDirection);

    //Do not slow the player down if they want to go in the same direction
    if ((Body->Velocity.x > MAX_SPEED && moveDirection.x > 0) || (Body->Velocity.x < -MAX_SPEED && moveDirection.x < 0))
        return; //Allow the player to coast on their current speed

    if (!Body->Grounded && moveDirection == Vector2(0, 0))
        return; //Don't allow the player to decelerate mid-air

    //Move velocity towards where the player wants to go
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).Lerp(moveDirection * MAX_SPEED, delta).x;
    Body->Velocity.x = Vector2(Body->Velocity.x, 0).MoveTowards(moveDirection * MAX_SPEED, delta * ACCELERATION).x;
}

void Player::ResetPushTakeoffGrace() {
    if (Body->Grounded)
        PushTakeoffGrace.Set(true);
}

Vector2 Player::ApplyMagnetForces(float delta) {

    float polarity = 1.0f; // Push
    if (isPullingMetal()) polarity = -1.0f; // Pull flips direction

    Vector2 totalMagnetForce = {0, 0};

    for (RigidBody* metalObject : Physics::GetInstance().MetalObjects) {
        if (!isValidMagnetTarget(metalObject)) continue;

        float distance = Body->Center().DistanceTo(metalObject->Center());
        float influenceScale = getMagnetInfluenceScale(distance);
        float clampedDistance = std::max(MIN_MAGNET_DISTANCE, distance);
        Vector2 force = Body->Center().DirectionTo(metalObject->Center()) * MAGNET_FORCE * polarity * influenceScale * delta;
        force /= clampedDistance;
        totalMagnetForce += force;
        metalObject->AddForce(force);
    }

    return totalMagnetForce;
}

void Player::ApplyPushRecoil(const Vector2& totalMagnetForce) {
    Vector2 playerRecoilForce = -totalMagnetForce;

    if (isPushingMetal()) {
        // Push gives player strong recoil bounce when jumping & pushing, then transistion to air push scale
        bool rocketJumpWindow = (Jumping.isActive() && Grounded.isActive()) || (!Body->Grounded && PushTakeoffGrace.isActive());

        if (rocketJumpWindow)
            playerRecoilForce *= ROCKET_JUMP_SCALE;
        else if (!Body->Grounded)
            playerRecoilForce *= AIR_PUSH_SCALE;
    }

    Body->AddForce(playerRecoilForce);
}

void Player::ResetGroundedBuffer() {
    if (Body->Grounded)
        Grounded.Set(true);
}

void Player::HandleBufferedJump() {
    if (!(Jumping.isActive() && Grounded.isActive()))
        return;

    playJumpSound();

    Grounded.Set(false);
    Body->Grounded = false;
    Jumping.Set(false);
    Body->Velocity += Vector2(0, -1) * JUMP_FORCE;

    // If the current floor can move, push it back when the player jumps
    if (Body->Floor != nullptr && !Body->Floor->Static)
        Body->Floor->AddForce(Vector2(0, 1) * JUMP_FORCE);
}

void Player::Update(float delta) {
    Move(delta);
    ResetPushTakeoffGrace();

    //If pull or push but not both
    if (isPullingMetal() || isPushingMetal()) {
        Vector2 totalMagnetForce = ApplyMagnetForces(delta);
        ApplyPushRecoil(totalMagnetForce);
    }

    ResetGroundedBuffer();
    HandleBufferedJump();
}

void Player::Draw(Camera* cam) {

    // Align sprite center to rigidbody center
    float spriteX = Body->Position.x - ((Character.Size().x - Body->Width) * 0.5f);

    // Align sprite feet to rigidbody bottom
    float spriteY = Body->Position.y - (Character.Size().y - Body->Height);

    Character.Move(
        cam->worldToScreenX(spriteX),
        cam->worldToScreenY(spriteY)
    );

    Character.Draw();
}

void Player::clearInputState() {
    MoveLeft = false;
    MoveRight = false;
    MetalPush = false;
    MetalPull = false;
    PreviewPush = false;
    PreviewPull = false;
    Grounded.Set(false);
    Jumping.Set(false);
    PushTakeoffGrace.Set(false);
    stopPullSound();
    stopPushSound();
    UpdateAnimation({0, 0});
}

void Player::Jump() {
    //Start the jump buffer
    Jumping.Set(true);
    Character.Draw();
}
