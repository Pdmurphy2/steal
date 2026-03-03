#include <algorithm>
#include <cmath>
#include "ArrowIndicator.hpp"
#include "Camera.hpp"
#include "Player.hpp"
#include "RigidBody.hpp"

ArrowIndicator::ArrowIndicator() {
    verticalDirectionDamping = 0.2f;
    minVectorLength = 0.0001f;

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

void ArrowIndicator::setDirectionTuning(float verticalDirectionDamping, float minVectorLength) {
    this->verticalDirectionDamping = std::max(0.0f, verticalDirectionDamping);
    this->minVectorLength = std::max(0.000001f, minVectorLength);
}

void ArrowIndicator::setArrowColor(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha) {
    arrowRed = red;
    arrowGreen = green;
    arrowBlue = blue;
    arrowAlpha = alpha;
}

void ArrowIndicator::setObjectArrowStyle(float headLength, float headWidth, int thickness) {
    objectArrowHeadLength = std::max(0.0f, headLength);
    objectArrowHeadWidth = std::max(0.0f, headWidth);
    objectArrowThickness = std::max(1, thickness);
}

void ArrowIndicator::setRecoilArrowStyle(float headLength, float headWidth, int thickness, float arrowLength) {
    recoilArrowHeadLength = std::max(0.0f, headLength);
    recoilArrowHeadWidth = std::max(0.0f, headWidth);
    recoilArrowThickness = std::max(1, thickness);
    recoilArrowLength = std::max(0.0f, arrowLength);
}

void ArrowIndicator::setPushArrowTuning(float lengthScale, float minLength, float maxLength, float newRecoilWeightMinDistance) {
    pushArrowLengthScale = std::max(0.0f, lengthScale);
    minPushArrowLength = std::max(0.0f, minLength);
    maxPushArrowLength = std::max(minPushArrowLength, maxLength);
    recoilWeightMinDistance = std::max(0.000001f, newRecoilWeightMinDistance);
}

void ArrowIndicator::setPullArrowTuning(float lengthScale, float minLength, float maxLength, float startOffset, float endPadding) {
    pullArrowLengthScale = std::max(0.0f, lengthScale);
    minPullArrowLength = std::max(0.0f, minLength);
    maxPullArrowLength = std::max(minPullArrowLength, maxLength);
    pullStartOffset = std::max(0.0f, startOffset);
    pullEndPadding = std::max(0.0f, endPadding);
}

//=========================== Arrow Rendering Helpers =============================

// Body center in world
Vector2 ArrowIndicator::bodyCenter(const RigidBody& body){
    return {body.Position.x + (body.Width * 0.5f), body.Position.y + (body.Height * 0.5f)};
}

// Convert world point to screen point
SDL_Point ArrowIndicator::toScreenPoint(const Camera& cam, Vector2 worldPoint) {
    return {cam.worldToScreenX(worldPoint.x), (int)std::lround(worldPoint.y)};
}

//================================= Draw Methods =============================================

void ArrowIndicator::drawThickLine(SDL_Renderer* renderer, SDL_Point from, SDL_Point to, int thickness) {
    if (thickness <= 1) {
        SDL_RenderDrawLine(renderer, from.x, from.y, to.x, to.y);
        return;
    }

    int run = std::abs(to.x - from.x);
    int rise = std::abs(to.y - from.y);
    bool isLineMoreHorizontal = run >= rise; // check slope

    int firstOffset = -(thickness / 2);
    int lastOffset = firstOffset + thickness - 1;
    
    // Draw parallel lines around the center line
    for (int lineOffset = firstOffset; lineOffset <= lastOffset; ++lineOffset) {
        if (isLineMoreHorizontal) {
            SDL_RenderDrawLine(renderer, from.x, from.y + lineOffset, to.x, to.y + lineOffset); // offset y
        } else {
            SDL_RenderDrawLine(renderer, from.x + lineOffset, from.y, to.x + lineOffset, to.y); // offset x
        }
    }
}

void ArrowIndicator::drawArrow(SDL_Renderer* renderer, const Camera& cam, Vector2 start, Vector2 end,
                               float headLength, float headWidth, int thickness) const {

    const float HEAD_LENGTH_TO_ARROW_RATIO = 0.45f;
    const float HEAD_WIDTH_TO_HEAD_LENGTH_RATIO = 0.75f;

    Vector2 directionVector = end - start;
    float directionLength = directionVector.Magnitude();
    if (directionLength < 6.0f) return; // Skip short arrows

    Vector2 dir = directionVector / directionLength;  // Normalize direction
    Vector2 perp = {-dir.y, dir.x};   // Perpendicular for arrow head width

    // Keep arrowhead proportional so short arrows don't get oversized heads
    float clampedHeadLength = std::min(headLength, directionLength * HEAD_LENGTH_TO_ARROW_RATIO);
    float clampedHeadWidth = std::min(headWidth, clampedHeadLength * HEAD_WIDTH_TO_HEAD_LENGTH_RATIO);

    // Compute the two wing points of the arrowhead
    Vector2 leftWingPoint = (end - (dir * clampedHeadLength)) + (perp * clampedHeadWidth);
    Vector2 rightWingPoint = (end - (dir * clampedHeadLength)) - (perp * clampedHeadWidth);

    // Convert world points to screen before drawing
    SDL_Point startScreen = toScreenPoint(cam, start);
    SDL_Point endScreen = toScreenPoint(cam, end);
    SDL_Point leftWingScreen = toScreenPoint(cam, leftWingPoint);
    SDL_Point rightWingScreen = toScreenPoint(cam, rightWingPoint);

    // Draw shaft and two arrow-head wings
    drawThickLine(renderer, startScreen, endScreen, thickness);
    drawThickLine(renderer, endScreen, leftWingScreen, thickness);
    drawThickLine(renderer, endScreen, rightWingScreen, thickness);
}

<<<<<<< Updated upstream
=======
void ArrowIndicator::drawPullArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData, float playerRadius) const {
    Vector2 arrowStartWorld = arrowData.objectCenter + (arrowData.objectToPlayerDirection * (arrowData.objectRadius + pullStartOffset));
    float desiredLength = std::clamp(
        arrowData.objectToPlayerDistance * pullArrowLengthScale,
        minPullArrowLength,
        maxPullArrowLength
    );
    float maxAvailableLength = std::max(0.0f, arrowData.objectToPlayerDistance - (arrowData.objectRadius + pullStartOffset) - (playerRadius + pullEndPadding));

    float pullArrowLength = std::min(desiredLength, maxAvailableLength);
    if (pullArrowLength <= minVectorLength) return;

    Vector2 arrowEndWorld = arrowStartWorld + (arrowData.objectToPlayerDirection * pullArrowLength);
    drawArrow(renderer, cam, arrowStartWorld, arrowEndWorld, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
}

void ArrowIndicator::drawPushArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData) const {
    Vector2 awayFromPlayerDirection = arrowData.objectToPlayerDirection * -1.0f;
    Vector2 arrowStartWorld = arrowData.objectCenter + (awayFromPlayerDirection * (arrowData.objectRadius + 6.0f));
    float arrowLength = std::clamp(
        arrowData.objectToPlayerDistance * pushArrowLengthScale,
        minPushArrowLength,
        maxPushArrowLength
    );
    Vector2 arrowEndWorld = arrowStartWorld + (awayFromPlayerDirection * arrowLength);
    drawArrow(renderer, cam, arrowStartWorld, arrowEndWorld, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
}

void ArrowIndicator::drawRecoilArrow(SDL_Renderer* renderer, const Camera& cam, Vector2 playerCenter, float playerRadius, Vector2 recoilAccumulator) const {
    Vector2 recoilVector = recoilAccumulator * -1.0f;
    float recoilLength = recoilVector.Magnitude();
    if (recoilLength <= minVectorLength) return;

    Vector2 recoilDirection = recoilVector / recoilLength;
    Vector2 arrowStartWorld = playerCenter + (recoilDirection * (playerRadius + 5.0f));
    Vector2 arrowEndWorld = arrowStartWorld + (recoilDirection * recoilArrowLength);
    drawArrow(renderer, cam, arrowStartWorld, arrowEndWorld, recoilArrowHeadLength, recoilArrowHeadWidth, recoilArrowThickness);
}

>>>>>>> Stashed changes
void ArrowIndicator::drawMagnetArrows(SDL_Renderer* renderer, const Camera& cam, const Player& player, 
                                      const std::vector<RigidBody*>& metalObjects) const {

    if (renderer == nullptr || player.Body == nullptr) return;

    // Determine push / pull
    const bool pulling = player.MetalPull && !player.MetalPush;
    const bool pushing = player.MetalPush && !player.MetalPull;
    if (!pulling && !pushing) return;

    // Set color / blend
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, arrowRed, arrowGreen, arrowBlue, arrowAlpha);

    Vector2 playerCenter = bodyCenter(*player.Body);
    float playerRadius = std::max(player.Body->Width, player.Body->Height) * 0.5f;
    Vector2 recoilAccumulator = {0.0f, 0.0f};

    for (RigidBody* object : metalObjects) {
        if (object == nullptr || object == player.Body) continue;

        Vector2 objectCenter = bodyCenter(*object);
        Vector2 toPlayerRaw = playerCenter - objectCenter; // Direction from object to player
        toPlayerRaw.y *= verticalDirectionDamping; // Damp vertical influence so arrows stay relatively horizontal
        float toPlayerLength = toPlayerRaw.Magnitude();

        // skip tiny direction
        if (toPlayerLength <= minVectorLength) continue;
        Vector2 toPlayer = toPlayerRaw / toPlayerLength;

        // skip tiny distance
        float distance = playerCenter.DistanceTo(objectCenter);
        if (distance <= minVectorLength) continue;

        if (pushing) {
            // accumulate recoil contribution
            Vector2 playerToObject = toPlayer * -1.0f;
            float weight = 1.0f / std::max(recoilWeightMinDistance, distance);
            recoilAccumulator += playerToObject * weight;
        }

        float objectRadius = std::max(object->Width, object->Height) * 0.5f;

        if (pulling) {
            // Pull arrow starts near object surface and points toward player
            Vector2 start = objectCenter + (toPlayer * (objectRadius + pullStartOffset));
            float desiredLength = std::clamp(distance * pullArrowLengthScale, minPullArrowLength, maxPullArrowLength);
            float maxAvailableLength = std::max(0.0f, distance - (objectRadius + pullStartOffset) - (playerRadius + pullEndPadding));

            // Final pull length
            float pullArrowLength = std::min(desiredLength, maxAvailableLength);
            if (pullArrowLength > minVectorLength) {
                Vector2 end = start + (toPlayer * pullArrowLength);
                drawArrow(renderer, cam, start, end, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
            }
            continue;
        }

        // Push arrow starts on far side of object and points away from player
        Vector2 awayFromPlayer = toPlayer * -1.0f;
        Vector2 start = objectCenter + (awayFromPlayer * (objectRadius + 6.0f));
        float arrowLength = std::clamp(distance * pushArrowLengthScale, minPushArrowLength, maxPushArrowLength);
        Vector2 end = start + (awayFromPlayer * arrowLength);
        drawArrow(renderer, cam, start, end, objectArrowHeadLength, objectArrowHeadWidth, objectArrowThickness);
    }

    if (pushing) {
        // Recoil arrow is opposite of accumulated push direction
        Vector2 recoilVector = recoilAccumulator * -1.0f;
        float recoilLength = recoilVector.Magnitude();
        if (recoilLength > minVectorLength) {
            Vector2 recoilDirection = recoilVector / recoilLength;
            Vector2 start = playerCenter + (recoilDirection * (playerRadius + 5.0f));
            Vector2 end = start + (recoilDirection * recoilArrowLength);
            drawArrow(renderer, cam, start, end, recoilArrowHeadLength, recoilArrowHeadWidth, recoilArrowThickness);
        }
    }
}
