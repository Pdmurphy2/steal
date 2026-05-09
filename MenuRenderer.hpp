#pragma once

#include <cstddef>
#include <SDL2/SDL.h>
#include "TinyBitmapFont.hpp"

class MenuRenderer {
public:
    void drawMainMenu(SDL_Renderer* renderer) const;
    void drawLevelSelectMenu(SDL_Renderer* renderer, std::size_t selectedLevelIndex, std::size_t levelCount) const;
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

    static const MenuRow* getMovementRows(std::size_t& rowCount);
    static const MenuRow* getMagnetRows(std::size_t& rowCount);
    static const MenuRow* getMainMenuSystemRows(std::size_t& rowCount);
    static const MenuRow* getPauseMenuSystemRows(std::size_t& rowCount);

    int measureSegmentedTextWidth(const ColoredTextSegment* segments, std::size_t segmentCount, int scale) const;
    int measureWidestControlLabel(const MenuRow* rows, std::size_t rowCount, int scale) const;
    SDL_Color getPromptPulseColor() const;
    void drawPanelDecorations(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const;
    void drawMenuPanel(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const;
    void drawControlGroupHeader(SDL_Renderer* renderer, int leftX, int rightX, int y, const char* title, int scale) const;
    void drawControlsTitle(SDL_Renderer* renderer, int centerX, int y) const;
    int drawControlGroup(SDL_Renderer* renderer, const char* title, const MenuRow* rows, std::size_t rowCount,
        int leftX, int actionLabelX, int rightX, int startY, int rowScale, int rowGap, int sectionGap) const;
    void drawCenteredSegmentedText(SDL_Renderer* renderer, const ColoredTextSegment* segments, 
                                    std::size_t segmentCount, int centerX, int y, int scale) const;
};
