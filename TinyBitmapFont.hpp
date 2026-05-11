#pragma once

#include <array>
#include <string>
#include <SDL2/SDL.h>

class TinyBitmapFont {
public:
    int measureText(const std::string& text, int scale) const;
    void draw(SDL_Renderer* renderer, const std::string& text, int x, int y, int scale, const SDL_Color& color) const;
    void drawCentered(SDL_Renderer* renderer, const std::string& text, int centerX, int y, int scale, const SDL_Color& color) const;

private:
    typedef std::array<const char*, 5> Glyph;

    static const Glyph& glyphFor(char ch);
};
