#include <algorithm>
#include <cmath>
#include "ArrowIndicator.hpp"
#include "Camera.hpp"
#include "Player.hpp"
#include "RigidBody.hpp"

ArrowIndicator::ArrowIndicator() {
    verticalDirectionDamping = 0.2f;
    minVectorLength = 0.0001f;

    arrowRed = 0xff;
    arrowGreen = 0x2a;
    arrowBlue = 00;
    arrowAlpha = 255;

    previewLineRed = 0x4f;
    previewLineGreen = 0xd1;
    previewLineBlue = 0xff;
    previewLineAlpha = 220;
    previewLineThickness = 2;

    objectArrowHeadLength = 10.0f;
    objectArrowHeadWidth = 6.0f;
    objectArrowThickness = 2;

    recoilArrowHeadLength = 8.0f;
    recoilArrowHeadWidth = 5.0f;
    recoilArrowThickness = 2;
    recoilArrowLength = 26.0f;

    minPushArrowLength = 24.0f;
    maxPushArrowLength = 60.0f;
    recoilWeightMinDistance = 8.0f;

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

void ArrowIndicator::setPushArrowTuning(float minLength, float maxLength, float recoilWeightMinDistance) {
    minPushArrowLength = std::max(0.0f, minLength);
    maxPushArrowLength = std::max(minPushArrowLength, maxLength);
    this->recoilWeightMinDistance = std::max(0.000001f, recoilWeightMinDistance);
}

void ArrowIndicator::setPullArrowTuning(float minLength, float maxLength, float startOffset, float endPadding) {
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

    int screenX = cam.worldToScreenX(worldPoint.x);
    int screenY = (int)std::lround(worldPoint.y - cam.getCameraY());

    return {screenX, screenY};
}

bool ArrowIndicator::buildArrowData(const Player& player, const RigidBody& object, ArrowData& arrowData) const {
    if (player.Body == nullptr) return false;

    Vector2 playerCenter = bodyCenter(*player.Body);
    arrowData.objectCenter = bodyCenter(object);

    Vector2 objectToPlayerVector = playerCenter - arrowData.objectCenter;
    objectToPlayerVector.y *= verticalDirectionDamping;
    float objectToPlayerLength = objectToPlayerVector.Magnitude();
    if (objectToPlayerLength <= minVectorLength) return false; // skip tiny direction
    arrowData.objectToPlayerDirection = objectToPlayerVector / objectToPlayerLength;

    arrowData.objectToPlayerDistance = playerCenter.DistanceTo(arrowData.objectCenter);
    if (arrowData.objectToPlayerDistance <= minVectorLength) return false; // skip tiny distance

    arrowData.magnetInfluence = player.getMagnetInfluenceScale(arrowData.objectToPlayerDistance);
    if (arrowData.magnetInfluence <= 0.0f) return false;
    if (!player.isValidMagnetTarget(&object)) return false;

    arrowData.objectRadius = std::max(object.Width, object.Height) * 0.5f;
    return true;
}

//================================= Draw Methods =============================================

void ArrowIndicator::drawThickLine(SDL_Renderer* renderer, SDL_Point from, SDL_Point to, int thickness) {
    if (thickness <= 1) {
        SDL_RenderDrawLine(renderer, from.x, from.y, to.x, to.y);
        return;
    }

    int run = std::abs(to.x - from.x);
    int rise = std::abs(to.y - from.y);
    bool isLineMoreHorizontal = run >= rise; // more horizontal when run >= rise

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

void ArrowIndicator::drawPreviewLine(SDL_Renderer* renderer, const Camera& cam, Vector2 start, Vector2 end) const {
    SDL_Point startScreen = toScreenPoint(cam, start);
    SDL_Point endScreen = toScreenPoint(cam, end);
    drawThickLine(renderer, startScreen, endScreen, previewLineThickness);
}

void ArrowIndicator::drawPreviewPullLine(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData, float playerRadius) const {
    Vector2 lineStartWorld = arrowData.objectCenter + (arrowData.objectToPlayerDirection * (arrowData.objectRadius + pullStartOffset));
    float desiredLength = minPullArrowLength + ((maxPullArrowLength - minPullArrowLength) * arrowData.magnetInfluence);
    float maxAvailableLength = std::max(0.0f, arrowData.objectToPlayerDistance - (arrowData.objectRadius + pullStartOffset) - (playerRadius + pullEndPadding));

    float previewLineLength = std::min(desiredLength, maxAvailableLength);
    if (previewLineLength <= minVectorLength) return;

    Vector2 lineEndWorld = lineStartWorld + (arrowData.objectToPlayerDirection * previewLineLength);
    drawPreviewLine(renderer, cam, lineStartWorld, lineEndWorld);
}

void ArrowIndicator::drawPreviewPushLine(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData) const {
    Vector2 awayFromPlayerDirection = arrowData.objectToPlayerDirection * -1.0f;
    Vector2 lineStartWorld = arrowData.objectCenter + (awayFromPlayerDirection * (arrowData.objectRadius + 6.0f));
    float previewLineLength = minPushArrowLength + ((maxPushArrowLength - minPushArrowLength) * arrowData.magnetInfluence);
    Vector2 lineEndWorld = lineStartWorld + (awayFromPlayerDirection * previewLineLength);
    drawPreviewLine(renderer, cam, lineStartWorld, lineEndWorld);
}

void ArrowIndicator::drawPreviewRecoilLine(SDL_Renderer* renderer, const Camera& cam, Vector2 playerCenter, float playerRadius, Vector2 recoilAccumulator) const {
    Vector2 recoilVector = recoilAccumulator * -1.0f;
    float recoilLength = recoilVector.Magnitude();
    if (recoilLength <= minVectorLength) return;

    Vector2 recoilDirection = recoilVector / recoilLength;
    Vector2 lineStartWorld = playerCenter + (recoilDirection * (playerRadius + 5.0f));
    Vector2 lineEndWorld = lineStartWorld + (recoilDirection * recoilArrowLength);
    drawPreviewLine(renderer, cam, lineStartWorld, lineEndWorld);
}

void ArrowIndicator::drawPullArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData, float playerRadius) const {
    Vector2 arrowStartWorld = arrowData.objectCenter + (arrowData.objectToPlayerDirection * (arrowData.objectRadius + pullStartOffset));
    float desiredLength = minPullArrowLength + ((maxPullArrowLength - minPullArrowLength) * arrowData.magnetInfluence);
    float maxAvailableLength = std::max(0.0f, arrowData.objectToPlayerDistance - (arrowData.objectRadius + pullStartOffset) - (playerRadius + pullEndPadding));

    float pullArrowLength = std::min(desiredLength, maxAvailableLength);
    if (pullArrowLength <= minVectorLength) return;

    Vector2 arrowEndWorld = arrowStartWorld + (arrowData.objectToPlayerDirection * pullArrowLength);
    drawArrow(renderer, cam, arrowStartWorld, arrowEndWorld, objectArrowHeadLength, objectArrowHeadWidth ,objectArrowThickness);
}

void ArrowIndicator::drawPushArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData) const {
    Vector2 awayFromPlayerDirection = arrowData.objectToPlayerDirection * -1.0f;
    Vector2 arrowStartWorld = arrowData.objectCenter + (awayFromPlayerDirection * (arrowData.objectRadius + 6.0f));
    float arrowLength = minPushArrowLength + ((maxPushArrowLength - minPushArrowLength) * arrowData.magnetInfluence);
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

void ArrowIndicator::drawMagnetArrows(SDL_Renderer* renderer, const Camera& cam, const Player& player, 
                                      const std::vector<RigidBody*>& metalObjects) const {

    if (renderer == nullptr || player.Body == nullptr) return;

    const bool pulling = player.isPullingMetal();
    const bool pushing = player.isPushingMetal();
    const bool previewPulling = player.isPreviewingPull();
    const bool previewPushing = player.isPreviewingPush();
    const bool showingPullArrows = pulling || previewPulling;
    const bool showingPushArrows = pushing || previewPushing;
    const bool previewing = previewPulling || previewPushing;
    if (!showingPullArrows && !showingPushArrows) return;

    // Color / Alpha blend
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (previewing) {
        SDL_SetRenderDrawColor(renderer, previewLineRed, previewLineGreen, previewLineBlue, previewLineAlpha);
    } else {
        SDL_SetRenderDrawColor(renderer, arrowRed, arrowGreen, arrowBlue, arrowAlpha);
    }

    Vector2 playerCenter = bodyCenter(*player.Body);
    Vector2 recoilAccumulator = {0.0f, 0.0f};
    float playerRadius = std::max(player.Body->Width, player.Body->Height) * 0.5f;

    for (RigidBody* metalObject : metalObjects) {
        if (metalObject == nullptr || metalObject == player.Body.get()) continue;

        ArrowData arrowData;  
        // Skip if direction/distance data is invalid
        if (!buildArrowData(player, *metalObject, arrowData)) continue;

        if (showingPullArrows) {
            if (previewPulling) {
                drawPreviewPullLine(renderer, cam, arrowData, playerRadius);
            } else {
                drawPullArrow(renderer, cam, arrowData, playerRadius);
            }
            continue;
        }

        if (showingPushArrows) {
            Vector2 playerToObjectDirection = arrowData.objectToPlayerDirection * -1.0f;
            float recoilWeight = arrowData.magnetInfluence / std::max(recoilWeightMinDistance, arrowData.objectToPlayerDistance);
            recoilAccumulator += playerToObjectDirection * recoilWeight;

            if (previewPushing) {
                drawPreviewPushLine(renderer, cam, arrowData);
            } else {
                drawPushArrow(renderer, cam, arrowData);
            }
        }
    }

    if (pushing) {
        drawRecoilArrow(renderer, cam, playerCenter, playerRadius, recoilAccumulator);
    } else if (previewPushing) {
        drawPreviewRecoilLine(renderer, cam, playerCenter, playerRadius, recoilAccumulator);
    }
}
