/*
References:
    - Geometry Rendering: https://lazyfoo.net/tutorials/SDL/08_geometry_rendering/index.php
    - Vector magnitude & normalization: https://www.khanacademy.org/computing/computer-programming/programming-natural-simulations/programming-vectors/a/vector-magnitude-normalization
    - Drawing Arrowheads: https://www.gamedev.net/forums/topic/465868-drawing-arrowheads
    - SDL2 Wiki: https://wiki.libsdl.org/SDL2/FrontPage
    - Codex assistance for math ops
*/

#pragma once

#include <SDL2/SDL.h>
#include <vector>

class Camera;
class Player;
class RigidBody;

class ArrowIndicator {
public:
    ArrowIndicator();

    void DrawMagnetArrows(SDL_Renderer* renderer, const Camera& cam, const Player& player, const std::vector<RigidBody*>& metalObjects) const;

    // Setters
    void SetDirectionTuning(float verticalDirectionDamping, float epsilon);
    void SetArrowColor(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255);
    void SetObjectArrowStyle(float headLength, float headWidth, int thickness);
    void SetRecoilArrowStyle(float headLength, float headWidth, int thickness, float arrowLength);
    void SetPushArrowTuning(float lengthScale, float minLength, float maxLength, float recoilWeightMinDistance);
    void SetPullArrowTuning(float lengthScale, float minLength, float maxLength, float startOffset, float endPadding);

protected:
    struct FloatPoint {
        float x = 0.0f;
        float y = 0.0f;
    };

private:
    float verticalDirectionDamping;
    float epsilon;

    // RGB arrow colors
    Uint8 arrowRed;
    Uint8 arrowGreen;
    Uint8 arrowBlue;
    Uint8 arrowAlpha;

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
    float pushArrowLengthScale;
    float minPushArrowLength;
    float maxPushArrowLength;

    // Pull attributes
    float pullArrowLengthScale;
    float minPullArrowLength;
    float maxPullArrowLength;
    float pullStartOffset;
    float pullEndPadding;

    // Arrow Rendering Math Helpers
    static FloatPoint Add(FloatPoint a, FloatPoint b);
    static FloatPoint Sub(FloatPoint a, FloatPoint b);
    static FloatPoint Mul(FloatPoint a, float scalar);
    static float Length(FloatPoint a);
    FloatPoint Normalize(FloatPoint a) const;
    static FloatPoint BodyCenter(const RigidBody& body);
    static SDL_Point ToScreenPoint(const Camera& cam, FloatPoint worldPoint);

    // Draw helpers
    static void DrawThickLine(SDL_Renderer* renderer, SDL_Point from, SDL_Point to, int thickness);
    void DrawArrow(SDL_Renderer* renderer, const Camera& cam, FloatPoint start, FloatPoint end, float headLength, float headWidth, int thickness) const;
};
