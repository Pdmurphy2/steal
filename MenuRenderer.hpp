#pragma once

#include <cstddef>
#include <SDL2/SDL.h>
#include "TinyBitmapFont.hpp"

class MenuRenderer {
public:
    void drawMainMenu(SDL_Renderer* renderer) const;
    void drawPauseMenu(SDL_Renderer* renderer) const;

private:
    struct MenuRow {
        const char* controlLabel;
        const char* actionLabel;
    };

    struct ColoredTextSegment {
        const char* text;
        SDL_Color color;
    };

    TinyBitmapFont font;

    static const MenuRow* movementRows(std::size_t& rowCount);
    static const MenuRow* magnetRows(std::size_t& rowCount);
    static const MenuRow* menuSystemRows(std::size_t& rowCount);
    static const MenuRow* pauseSystemRows(std::size_t& rowCount);

    int segmentLineWidth(const ColoredTextSegment* segments, std::size_t segmentCount, int scale) const;
    void drawCenteredSegments(SDL_Renderer* renderer, const ColoredTextSegment* segments, std::size_t segmentCount, int centerX, int y, int scale) const;
    int maxControlLabelWidth(const MenuRow* rows, std::size_t rowCount, int scale) const;
    SDL_Color promptPulseColor() const;
    void drawPanelBackdrop(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const;
    void drawOverlayFrame(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const;
    void drawSectionRule(SDL_Renderer* renderer, int leftX, int rightX, int y, const char* title, int scale) const;
    void drawControlsHeader(SDL_Renderer* renderer, int centerX, int y) const;
    int drawControlSection(SDL_Renderer* renderer, const char* title, const MenuRow* rows, std::size_t rowCount,
                           int leftX, int actionLabelX, int rightX, int startY, int rowScale, int rowGap, int sectionGap) const;
};
