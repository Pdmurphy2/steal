#include <algorithm>
#include <cmath>
#include "ArrowIndicator.hpp"
#include "Camera.hpp"
#include "Player.hpp"
#include "RigidBody.hpp"

ArrowIndicator::ArrowIndicator() {
    verticalDirectionDamping = 0.2f;
    epsilon = 0.0001f;

    arrowRed = 245;
    arrowGreen = 70;
    arrowBlue = 50;
    arrowAlpha = 255;

    objectArrowHeadLength = 10.0f;
    objectArrowHeadWidth = 6.0f;
    objectArrowThickness = 2;

    recoilArrowHeadLength = 8.0f;
    recoilArrowHeadWidth = 5.0f;
    recoilArrowThickness = 2;
    recoilArrowLength = 26.0f;

    pushArrowLengthScale = 0.35f;
    minPushArrowLength = 24.0f;
    maxPushArrowLength = 60.0f;
    recoilWeightMinDistance = 8.0f;

    pullArrowLengthScale = 0.35f;
    minPullArrowLength = 16.0f;
    maxPullArrowLength = 56.0f;
    pullStartOffset = 4.0f;
    pullEndPadding = 8.0f;
}

void ArrowIndicator::SetDirectionTuning(float verticalDirectionDamping, float epsilon) {
    this->verticalDirectionDamping = std::max(0.0f, verticalDirectionDamping);
    this->epsilon = std::max(0.000001f, epsilon);
}

void ArrowIndicator::SetArrowColor(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha) {
    arrowRed = red;
    arrowGreen = green;
    arrowBlue = blue;
    arrowAlpha = alpha;
}

void ArrowIndicator::SetObjectArrowStyle(float headLength, float headWidth, int thickness) {
    objectArrowHeadLength = std::max(0.0f, headLength);
    objectArrowHeadWidth = std::max(0.0f, headWidth);
    objectArrowThickness = std::max(1, thickness);
}

void ArrowIndicator::SetRecoilArrowStyle(float headLength, float headWidth, int thickness, float arrowLength) {
    recoilArrowHeadLength = std::max(0.0f, headLength);
    recoilArrowHeadWidth = std::max(0.0f, headWidth);
    recoilArrowThickness = std::max(1, thickness);
    recoilArrowLength = std::max(0.0f, arrowLength);
}

void ArrowIndicator::SetPushArrowTuning(float lengthScale, float minLength, float maxLength, float MinRecoilDistance) {
    pushArrowLengthScale = std::max(0.0f, lengthScale);
    minPushArrowLength = std::max(0.0f, minLength);
    maxPushArrowLength = std::max(minPushArrowLength, maxLength);
    recoilWeightMinDistance = std::max(0.000001f, MinRecoilDistance);
}

void ArrowIndicator::SetPullArrowTuning(float lengthScale, float minLength, float maxLength, float startOffset, float endPadding) {
    pullArrowLengthScale = std::max(0.0f, lengthScale);
    minPullArrowLength = std::max(0.0f, minLength);
    maxPullArrowLength = std::max(minPullArrowLength, maxLength);
    pullStartOffset = std::max(0.0f, startOffset);
    pullEndPadding = std::max(0.0f, endPadding);
}

//=============================== Arrow Rendering Math Helpers ====================================

ArrowIndicator::FloatPoint ArrowIndicator::Add(FloatPoint a, FloatPoint b) {return {a.x + b.x, a.y + b.y};}

ArrowIndicator::FloatPoint ArrowIndicator::Sub(FloatPoint a, FloatPoint b) { return {a.x - b.x, a.y - b.y};}

// Scale distance while keeping direction
ArrowIndicator::FloatPoint ArrowIndicator::Mul(FloatPoint a, float scalar) {
    return {a.x * scalar, a.y * scalar};
}

// Distance from (0,0) to (x,y)
float ArrowIndicator::Length(FloatPoint a) {return std::sqrt((a.x * a.x) + (a.y * a.y));}

// Normalize to float vector
ArrowIndicator::FloatPoint ArrowIndicator::Normalize(FloatPoint a) const {
    float length = Length(a);
    if (length <= epsilon) return {0.0f, 0.0f};
    return {a.x / length, a.y / length};
}

// Body Center in world coordinates
ArrowIndicator::FloatPoint ArrowIndicator::BodyCenter(const RigidBody& body){
    return {body.Position.x + (body.Width * 0.5f), body.Position.y + (body.Height * 0.5f)};
}

// Convert world point to screen point
SDL_Point ArrowIndicator::ToScreenPoint(const Camera& cam, FloatPoint worldPoint) {
    return {cam.applyX(worldPoint.x), (int)std::lround(worldPoint.y)};
}

//================================= Draw Methods =============================================

void ArrowIndicator::DrawThickLine(SDL_Renderer* renderer, SDL_Point from, SDL_Point to, int thickness) {
    if (thickness <= 1) {
        SDL_RenderDrawLine(renderer, from.x, from.y, to.x, to.y);
        return;
    }

    int dx = std::abs(to.x - from.x);
    int dy = std::abs(to.y - from.y);
    
    
    bool horizontalDominant = dx >= dy;
    int half = thickness / 2;

    for (int offset = -half; offset <= half; ++offset) {
        if (horizontalDominant) { // Stack extra lines vertically.
            SDL_RenderDrawLine(renderer, from.x, from.y + offset, to.x, to.y + offset);
        } else { // Stack them horizontally.
            SDL_RenderDrawLine(renderer, from.x + offset, from.y, to.x + offset, to.y);
        }
    }
}

void ArrowIndicator::DrawArrow(SDL_Renderer* renderer, const Camera& cam, FloatPoint start, FloatPoint end, 
                               float headLength, float headWidth, int thickness) const {

    FloatPoint axis = Sub(end, start);
    float axisLength = Length(axis);
    if (axisLength < 6.0f) return; // Don't draw any arrows that are too short

    // Unit direction of arrow and its perpendicular vector for arrowhead
    FloatPoint dir = Normalize(axis);
    FloatPoint perp = {-dir.y, dir.x};

    // Keep arrowhead proportional so short arrows don't get oversized heads
    float clampedHeadLength = std::min(headLength, axisLength * 0.45f);
    float clampedHeadWidth = std::min(headWidth, clampedHeadLength * 0.75f);

    // Compute the two wing points of the arrowhead
    FloatPoint left = Add(Sub(end, Mul(dir, clampedHeadLength)), Mul(perp, clampedHeadWidth));
    FloatPoint right = Sub(Sub(end, Mul(dir, clampedHeadLength)), Mul(perp, clampedHeadWidth));

    // Convert world points to screen before drawing
    SDL_Point startScreen = ToScreenPoint(cam, start);
    SDL_Point endScreen = ToScreenPoint(cam, end);
    SDL_Point leftScreen = ToScreenPoint(cam, left);
    SDL_Point rightScreen = ToScreenPoint(cam, right);

    // Draw shaft and arrowhead
    DrawThickLine(renderer, startScreen, endScreen, thickness); // Arrow shaft
    DrawThickLine(renderer, endScreen, leftScreen, thickness); // Left head
    DrawThickLine(renderer, endScreen, rightScreen, thickness); // Right head
}

void ArrowIndicator::DrawMagnetArrows(SDL_Renderer* renderer, const Camera& cam, const Player& player, 
                                      const std::vector<RigidBody*>& metalObjects) const {

    if (renderer == nullptr || player.Body == nullptr) return;

    // Only one state should be active to draw arrows
    const bool pulling = player.MetalPull && !player.MetalPush;
    const bool pushing = player.MetalPush && !player.MetalPull;
    if (!pulling && !pushing) return;

    // Set color
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, arrowRed, arrowGreen, arrowBlue, arrowAlpha);

    FloatPoint playerCenter = BodyCenter(*player.Body);
    float playerRadius = std::max(player.Body->Width, player.Body->Height) * 0.5f;
    // Weighted sum used to estimate "net" recoil direction during push.
    FloatPoint recoilAccumulator = {0.0f, 0.0f};

    for (RigidBody* object : metalObjects) {
        if (object == nullptr || object == player.Body) continue;

        FloatPoint objectCenter = BodyCenter(*object);
        FloatPoint toPlayerRaw = Sub(playerCenter, objectCenter); // Direction from object -> player
        toPlayerRaw.y *= verticalDirectionDamping; // Damp vertical influence so arrows stay relatively horizontal
        FloatPoint toPlayer = Normalize(toPlayerRaw);
        float distance = Length(Sub(playerCenter, objectCenter)); 
        if (distance <= epsilon) continue;

        if (pushing) {
            FloatPoint playerToObject = Mul(toPlayer, -1.0f);
            float weight = 1.0f / std::max(recoilWeightMinDistance, distance);
            recoilAccumulator = Add(recoilAccumulator, Mul(playerToObject, weight)); // Approximate net recoil direction all affected metal objects
        }

        float objectRadius = std::max(object->Width, object->Height) * 0.5f;

        if (pulling) {
            // Pull arrow starts near object surface and points toward player
            FloatPoint start = Add(objectCenter, Mul(toPlayer, objectRadius + pullStartOffset));
            float desiredLength = std::clamp(distance * pullArrowLengthScale, minPullArrowLength, maxPullArrowLength);
            float maxAvailableLength = std::max(0.0f, distance - (objectRadius + pullStartOffset) - (playerRadius + pullEndPadding));

            // Clamp pull arrow so it stays between object and player without overlapping
            float pullArrowLength = std::min(desiredLength, maxAvailableLength);
            if (pullArrowLength > epsilon) {
                FloatPoint end = Add(start, Mul(toPlayer, pullArrowLength));
                DrawArrow(renderer, cam, start, end, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
            }
            continue;
        }

        // Push arrow starts on far side of object and points away from player
        FloatPoint awayFromPlayer = Mul(toPlayer, -1.0f);
        FloatPoint start = Add(objectCenter, Mul(awayFromPlayer, objectRadius + 6.0f));
        float arrowLength = std::clamp(distance * pushArrowLengthScale, minPushArrowLength, maxPushArrowLength);
        FloatPoint end = Add(start, Mul(awayFromPlayer, arrowLength));
        DrawArrow(renderer, cam, start, end, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
    }

    if (pushing) {
        // Recoil is opposite of accumulated push direction
        FloatPoint recoilDirection = Normalize(Mul(recoilAccumulator, -1.0f));
        if (Length(recoilDirection) > epsilon) {
            FloatPoint start = Add(playerCenter, Mul(recoilDirection, playerRadius + 5.0f));
            FloatPoint end = Add(start, Mul(recoilDirection, recoilArrowLength));
            DrawArrow(renderer, cam, start, end, recoilArrowHeadLength, recoilArrowHeadWidth, recoilArrowThickness);
        }
    }
}
