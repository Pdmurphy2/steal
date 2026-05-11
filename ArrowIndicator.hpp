/*
References:
    - Geometry Rendering: https://lazyfoo.net/tutorials/SDL/08_geometry_rendering/index.php
    - Vector magnitude & normalization: https://www.khanacademy.org/computing/computer-programming/programming-natural-simulations/programming-vectors/a/vector-magnitude-normalization
    - Drawing Arrowheads: https://www.gamedev.net/forums/topic/465868-drawing-arrowheads
    - SDL2 Wiki: https://wiki.libsdl.org/SDL2/FrontPage
*/

#pragma once

#include <SDL2/SDL.h>
#include <vector>
#include "Math.hpp"

class Camera;
class Player;
class RigidBody;

class ArrowIndicator {
public:
    ArrowIndicator();

    void drawMagnetArrows(SDL_Renderer* renderer, const Camera& cam, const Player& player, const std::vector<RigidBody*>& metalObjects) const;

    // Setters
    void setDirectionTuning(float verticalDirectionDamping, float minVectorLength);
    void setArrowColor(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255);
    void setObjectArrowStyle(float headLength, float headWidth, int thickness);
    void setRecoilArrowStyle(float headLength, float headWidth, int thickness, float arrowLength);
    void setPushArrowTuning(float minLength, float maxLength, float recoilWeightMinDistance);
    void setPullArrowTuning(float minLength, float maxLength, float startOffset, float endPadding);

private:
    struct ArrowData {
        Vector2 objectCenter = {0.0f, 0.0f};
        Vector2 objectToPlayerDirection = {0.0f, 0.0f};
        float objectToPlayerDistance = 0.0f;
        float objectRadius = 0.0f;
        float magnetInfluence = 0.0f;
    };

    float verticalDirectionDamping;
    float minVectorLength;

    // RGB arrow colors
    Uint8 arrowRed;
    Uint8 arrowGreen;
    Uint8 arrowBlue;
    Uint8 arrowAlpha;

    // Preview line color
    Uint8 previewLineRed;
    Uint8 previewLineGreen;
    Uint8 previewLineBlue;
    Uint8 previewLineAlpha;
    int previewLineThickness;

    // Object arrow attributes
    float objectArrowHeadLength;
    float objectArrowHeadWidth;
    int objectArrowThickness;

    // Recoil arrow attributes
    float recoilArrowHeadLength;
    float recoilArrowHeadWidth;
    int recoilArrowThickness;
    float recoilArrowLength;
    float recoilWeightMinDistance;

    // Push attributes
    float minPushArrowLength;
    float maxPushArrowLength;

    // Pull attributes
    float minPullArrowLength;
    float maxPullArrowLength;
    float pullStartOffset;
    float pullEndPadding;

    // Arrow Rendering Math Helpers
    static Vector2 bodyCenter(const RigidBody& body);
    static SDL_Point toScreenPoint(const Camera& cam, Vector2 worldPoint);
    bool buildArrowData(const Player& player, const RigidBody& object, ArrowData& arrowData) const;

    // Draw helpers
    static void drawThickLine(SDL_Renderer* renderer, SDL_Point from, SDL_Point to, int thickness);
    void drawPreviewLine(SDL_Renderer* renderer, const Camera& cam, Vector2 start, Vector2 end) const;
    void drawArrow(SDL_Renderer* renderer, const Camera& cam, Vector2 start, Vector2 end, float headLength, float headWidth, int thickness) const;
    void drawPreviewPullLine(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData, float playerRadius) const;
    void drawPreviewPushLine(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData) const;
    void drawPreviewRecoilLine(SDL_Renderer* renderer, const Camera& cam, Vector2 playerCenter, float playerRadius, Vector2 recoilAccumulator) const;
    void drawPullArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData, float playerRadius) const;
    void drawPushArrow(SDL_Renderer* renderer, const Camera& cam, const ArrowData& arrowData) const;
    void drawRecoilArrow(SDL_Renderer* renderer, const Camera& cam, Vector2 playerCenter, float playerRadius, Vector2 recoilAccumulator) const;
};
