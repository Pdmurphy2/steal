#include "MenuRenderer.hpp"
#include <string>
#include "Global.h"

// Shared menu colors keep all overlay screens visually consistent.
const SDL_Color PANEL_FILL = {DARK_MAROON, 230};
const SDL_Color PANEL_BORDER = {WHITE, 255};
const SDL_Color TEXT_COLOR = {WHITE, 255};
const SDL_Color ACCENT_COLOR = {RED, 255};
const SDL_Color SECONDARY_TEXT_COLOR = {WARM_WHITE, 255};
const SDL_Color DIM_COLOR = {NEAR_BLACK, 170};
const SDL_Color GRID_COLOR = {DEEP_BRICK, 80};
const SDL_Color CORNER_COLOR = {RUST, 180};
const SDL_Color PROMPT_PULSE_COLOR = {SALMON, 255};

const MenuRenderer::MenuRow* MenuRenderer::getMovementRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"A | LEFT", "MOVE LEFT"},
        {"D | RIGHT", "MOVE RIGHT"},
        {"W | UP", "JUMP"},
        {"SPACE", "JUMP"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::getMagnetRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"SHIFT | J", "PUSH"},
        {"CTRL | K", "PULL"},
        {"U", "PREVIEW PUSH"},
        {"I", "PREVIEW PULL"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::getMainMenuSystemRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"ENTER", "START"},
        {"L", "LEVEL SELECT"},
        {"ESC", "QUIT"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::getPauseMenuSystemRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"P / ESC", "RESUME"},
        {"L", "LEVEL SELECT"},
        {"R", "RESTART LEVEL"},
        {"1", "NORMAL ZOOM"},
        {"2", "ZOOM IN"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

// Measures the total width of a line with multiple text segments
int MenuRenderer::measureSegmentedTextWidth(const ColoredTextSegment* segments, std::size_t segmentCount, int scale) const {
    int width = 0;

    for (std::size_t index = 0; index < segmentCount; ++index) {
        const ColoredTextSegment& segment = segments[index];
        if (segment.text == nullptr || segment.text[0] == '\0')
            continue;
        width += font.measureText(segment.text, scale);
    }

    return width;
}

// Draws centered segmented line
void MenuRenderer::drawCenteredSegmentedText(SDL_Renderer* renderer, const ColoredTextSegment* segments, std::size_t segmentCount, int centerX, int y, int scale) const {
    int drawX = centerX - (measureSegmentedTextWidth(segments, segmentCount, scale) / 2);

    for (std::size_t index = 0; index < segmentCount; ++index) {
        const ColoredTextSegment& segment = segments[index];
        if (segment.text == nullptr || segment.text[0] == '\0')
            continue;

        font.draw(renderer, segment.text, drawX, y, scale, segment.color);
        drawX += font.measureText(segment.text, scale);
    }
}

// Finds the widest left column label so all labels line up
int MenuRenderer::measureWidestControlLabel(const MenuRow* rows, std::size_t rowCount, int scale) const {
    int widest = 0;

    for (std::size_t index = 0; index < rowCount; ++index) {
        int currentWidth = font.measureText(rows[index].controlLabel, scale);
        if (currentWidth > widest)
            widest = currentWidth;
    }

    return widest;
}

// Alternates the Enter prompt color to create a blink effect
SDL_Color MenuRenderer::getPromptPulseColor() const {
    if ((SDL_GetTicks() / 350) % 2 == 0)
        return ACCENT_COLOR;
    return PROMPT_PULSE_COLOR;
}

// Adds scanline texture and corner marks inside the menu panel
void MenuRenderer::drawPanelDecorations(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const {
    SDL_SetRenderDrawColor(renderer, GRID_COLOR.r, GRID_COLOR.g, GRID_COLOR.b, GRID_COLOR.a);

    for (int y = panelY + 18; y < panelY + panelHeight - 18; y += 24) {
        SDL_RenderDrawLine(renderer, panelX + 18, y, panelX + panelWidth - 18, y);
    }

    SDL_SetRenderDrawColor(renderer, CORNER_COLOR.r, CORNER_COLOR.g, CORNER_COLOR.b, CORNER_COLOR.a);
    const int inset = 14;
    const int lineLength = 22;
    const int left = panelX + inset;
    const int right = panelX + panelWidth - inset;
    const int top = panelY + inset;
    const int bottom = panelY + panelHeight - inset;

    SDL_RenderDrawLine(renderer, left, top, left + lineLength, top);
    SDL_RenderDrawLine(renderer, left, top, left, top + lineLength);
    SDL_RenderDrawLine(renderer, right, top, right - lineLength, top);
    SDL_RenderDrawLine(renderer, right, top, right, top + lineLength);
    SDL_RenderDrawLine(renderer, left, bottom, left + lineLength, bottom);
    SDL_RenderDrawLine(renderer, left, bottom, left, bottom - lineLength);
    SDL_RenderDrawLine(renderer, right, bottom, right - lineLength, bottom);
    SDL_RenderDrawLine(renderer, right, bottom, right, bottom - lineLength);
}

// Draws the dark overlay, filled panel, and double border
void MenuRenderer::drawMenuPanel(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const {
    SDL_Rect dimRect = {0, 0, SCREEN_W, SCREEN_H};
    SDL_SetRenderDrawColor(renderer, DIM_COLOR.r, DIM_COLOR.g, DIM_COLOR.b, DIM_COLOR.a);
    SDL_RenderFillRect(renderer, &dimRect);

    SDL_Rect panelRect = {panelX, panelY, panelWidth, panelHeight};
    SDL_SetRenderDrawColor(renderer, PANEL_FILL.r, PANEL_FILL.g, PANEL_FILL.b, PANEL_FILL.a);
    SDL_RenderFillRect(renderer, &panelRect);
    drawPanelDecorations(renderer, panelX, panelY, panelWidth, panelHeight);

    SDL_SetRenderDrawColor(renderer, PANEL_BORDER.r, PANEL_BORDER.g, PANEL_BORDER.b, PANEL_BORDER.a);
    SDL_RenderDrawRect(renderer, &panelRect);

    SDL_Rect innerBorder = {panelX + 6, panelY + 6, panelWidth - 12, panelHeight - 12};
    SDL_SetRenderDrawColor(renderer, ACCENT_COLOR.r, ACCENT_COLOR.g, ACCENT_COLOR.b, ACCENT_COLOR.a);
    SDL_RenderDrawRect(renderer, &innerBorder);
}

// Draws a control group header with a horizontal divider
void MenuRenderer::drawControlGroupHeader(SDL_Renderer* renderer, int leftX, int rightX, int y, const char* title, int scale) const {
    font.draw(renderer, title, leftX, y, scale, ACCENT_COLOR);

    int lineY = y + (scale * 2);
    int lineStartX = leftX + 110;
    int lineEndX = rightX - 26;

    SDL_SetRenderDrawColor(renderer, CORNER_COLOR.r, CORNER_COLOR.g, CORNER_COLOR.b, CORNER_COLOR.a);
    SDL_RenderDrawLine(renderer, lineStartX, lineY, lineEndX, lineY);
}

// Draws the centered controls title with divider lines on both sides
void MenuRenderer::drawControlsTitle(SDL_Renderer* renderer, int centerX, int y) const {
    const char* title = "CONTROLS";
    const int scale = 4;
    const int titleWidth = font.measureText(title, scale);
    const int lineY = y + 8;

    SDL_SetRenderDrawColor(renderer, CORNER_COLOR.r, CORNER_COLOR.g, CORNER_COLOR.b, CORNER_COLOR.a);
    SDL_RenderDrawLine(renderer, centerX - (titleWidth / 2) - 68, lineY, centerX - (titleWidth / 2) - 16, lineY);
    SDL_RenderDrawLine(renderer, centerX + (titleWidth / 2) + 16, lineY, centerX + (titleWidth / 2) + 68, lineY);

    font.drawCentered(renderer, title, centerX, y, scale, PANEL_BORDER);
}

// Draws a control group and returns the Y position for the next section
int MenuRenderer::drawControlGroup(SDL_Renderer* renderer, const char* title, const MenuRow* rows, std::size_t rowCount,
                                   int leftX, int actionLabelX, int rightX, int startY, int rowScale, int rowGap, int sectionGap) const {
    drawControlGroupHeader(renderer, leftX, rightX, startY, title, 3);

    int currentY = startY + 20;
    for (std::size_t index = 0; index < rowCount; ++index) {
        font.draw(renderer, rows[index].controlLabel, leftX, currentY, rowScale, ACCENT_COLOR);
        font.draw(renderer, rows[index].actionLabel, actionLabelX, currentY, rowScale, TEXT_COLOR);
        currentY += rowGap;
    }

    return currentY + sectionGap;
}

void MenuRenderer::drawMainMenu(SDL_Renderer* renderer) const {
    std::size_t movementRowCount = 0;
    std::size_t magnetRowCount = 0;
    std::size_t systemRowCount = 0;
    const MenuRow* movementControls = getMovementRows(movementRowCount);
    const MenuRow* magnetControls = getMagnetRows(magnetRowCount);
    const MenuRow* systemControls = getMainMenuSystemRows(systemRowCount);

    const int panelX = 36;
    const int panelY = 28;
    const int panelWidth = SCREEN_W - (panelX * 2);
    const int panelHeight = SCREEN_H - (panelY * 2);
    const int centerX = SCREEN_W / 2;
    const int listLeftX = panelX + 80;
    const int sectionRightX = panelX + panelWidth - 82;
    const int rowScale = 2;
    int controlLabelColumnWidth = measureWidestControlLabel(movementControls, movementRowCount, rowScale);

    int magnetControlLabelWidth = measureWidestControlLabel(magnetControls, magnetRowCount, rowScale);
    if (magnetControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = magnetControlLabelWidth;

    int systemControlLabelWidth = measureWidestControlLabel(systemControls, systemRowCount, rowScale);
    if (systemControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = systemControlLabelWidth;

    const int actionLabelX = listLeftX + controlLabelColumnWidth + 34;

    // Title and prompts are drawn first, then the controls table is stacked below
    drawMenuPanel(renderer, panelX, panelY, panelWidth, panelHeight);
    font.drawCentered(renderer, "STEAL", centerX, panelY + 18, 7, ACCENT_COLOR);

    const ColoredTextSegment startPrompt[] = {
        {"PRESS ", SECONDARY_TEXT_COLOR},
        {"ENTER", getPromptPulseColor()},
        {" TO START", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, startPrompt, sizeof(startPrompt) / sizeof(startPrompt[0]), centerX, panelY + 68, 3);

    const ColoredTextSegment quitPrompt[] = {
        {"ESC", ACCENT_COLOR},
        {" TO QUIT", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, quitPrompt, sizeof(quitPrompt) / sizeof(quitPrompt[0]), centerX, panelY + 92, 3);

    drawControlsTitle(renderer, centerX, panelY + 128);

    int controlsY = panelY + 164;
    controlsY = drawControlGroup(renderer, "MOVEMENT", movementControls, movementRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 6);
    controlsY = drawControlGroup(renderer, "MAGNET", magnetControls, magnetRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 6);
    drawControlGroup(renderer, "SYSTEM", systemControls, systemRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 0);
}

void MenuRenderer::drawLevelSelectMenu(SDL_Renderer* renderer, std::size_t selectedLevelIndex, std::size_t levelCount) const {
    const int panelX = 74;
    const int panelY = 48;
    const int panelWidth = SCREEN_W - (panelX * 2);
    const int panelHeight = SCREEN_H - (panelY * 2);
    const int centerX = SCREEN_W / 2;
    const int rowScale = 3;
    const int rowHeight = 28;
    const int rowWidth = 300;
    const int levelRowX = centerX - (rowWidth / 2);
    const int listTopY = panelY + 90;
    const std::size_t maxVisibleRows = 7; // Only show part of the list so extra levels stay inside the menu panel

    drawMenuPanel(renderer, panelX, panelY, panelWidth, panelHeight);
    font.drawCentered(renderer, "LEVEL SELECT", centerX, panelY + 24, 5, ACCENT_COLOR);

    if (levelCount == 0) {
        font.drawCentered(renderer, "NO LEVELS FOUND", centerX, listTopY + 36, rowScale, TEXT_COLOR);
    } 
    
    else 
    {
        std::size_t visibleRowCount = levelCount;
        if (visibleRowCount > maxVisibleRows)
            visibleRowCount = maxVisibleRows;

        std::size_t firstVisibleLevelIndex = 0;
        if (levelCount > maxVisibleRows) {
            // Move the visible window so the selected level remains on screen
            const std::size_t halfWindow = maxVisibleRows / 2;
            if (selectedLevelIndex > halfWindow)
                firstVisibleLevelIndex = selectedLevelIndex - halfWindow;

            if (firstVisibleLevelIndex + maxVisibleRows > levelCount)
                firstVisibleLevelIndex = levelCount - maxVisibleRows;
        }

        for (std::size_t visibleRow = 0; visibleRow < visibleRowCount; ++visibleRow) {
            const std::size_t levelIndex = firstVisibleLevelIndex + visibleRow;
            const int levelRowY = listTopY + ((int)visibleRow * rowHeight);
            const bool isSelected = levelIndex == selectedLevelIndex;
            const std::string levelLabel = "LEVEL " + std::to_string(levelIndex + 1);

            // Highlight selected level row
            if (isSelected) { 
                SDL_Rect highlightRect = {levelRowX - 16, levelRowY - 8, rowWidth + 32, 28};
                SDL_SetRenderDrawColor(renderer, ACCENT_COLOR.r, ACCENT_COLOR.g, ACCENT_COLOR.b, 88);
                SDL_RenderFillRect(renderer, &highlightRect);
                SDL_SetRenderDrawColor(renderer, PANEL_BORDER.r, PANEL_BORDER.g, PANEL_BORDER.b, PANEL_BORDER.a);
                SDL_RenderDrawRect(renderer, &highlightRect);
                SDL_Rect markerRect = {levelRowX - 38, levelRowY - 4, 12, 18};
                SDL_SetRenderDrawColor(renderer, ACCENT_COLOR.r, ACCENT_COLOR.g, ACCENT_COLOR.b, ACCENT_COLOR.a);
                SDL_RenderFillRect(renderer, &markerRect);
            }

            font.drawCentered(renderer, levelLabel, centerX, levelRowY, rowScale, isSelected ? PANEL_BORDER : SECONDARY_TEXT_COLOR);
        }
    }

    const ColoredTextSegment selectPrompt[] = {
        {"UP DOWN", ACCENT_COLOR},
        {" SELECT", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, selectPrompt, sizeof(selectPrompt) / sizeof(selectPrompt[0]), centerX, panelY + panelHeight - 74, 2);

    const ColoredTextSegment startPrompt[] = {
        {"ENTER", getPromptPulseColor()},
        {" START", SECONDARY_TEXT_COLOR},
        {"  ESC BACK", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, startPrompt, sizeof(startPrompt) / sizeof(startPrompt[0]), centerX, panelY + panelHeight - 48, 2);
}

void MenuRenderer::drawPauseMenu(SDL_Renderer* renderer) const {
    std::size_t movementRowCount = 0;
    std::size_t magnetRowCount = 0;
    std::size_t systemRowCount = 0;
    const MenuRow* movementControls = getMovementRows(movementRowCount);
    const MenuRow* magnetControls = getMagnetRows(magnetRowCount);
    const MenuRow* systemControls = getPauseMenuSystemRows(systemRowCount);

    const int panelX = 36;
    const int panelY = 22;
    const int panelWidth = SCREEN_W - (panelX * 2);
    const int panelHeight = SCREEN_H - (panelY * 2);
    const int centerX = SCREEN_W / 2;
    const int listLeftX = panelX + 82;
    const int sectionRightX = panelX + panelWidth - 80;
    const int rowScale = 2;
    int controlLabelColumnWidth = measureWidestControlLabel(movementControls, movementRowCount, rowScale);

    int magnetControlLabelWidth = measureWidestControlLabel(magnetControls, magnetRowCount, rowScale);
    if (magnetControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = magnetControlLabelWidth;

    int systemControlLabelWidth = measureWidestControlLabel(systemControls, systemRowCount, rowScale);
    if (systemControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = systemControlLabelWidth;

    const int actionLabelX = listLeftX + controlLabelColumnWidth + 34;

    // Title and prompts are drawn first, then the controls table is stacked below
    drawMenuPanel(renderer, panelX, panelY, panelWidth, panelHeight);
    font.drawCentered(renderer, "PAUSED", centerX, panelY + 18, 7, ACCENT_COLOR);

    const ColoredTextSegment resumePrompt[] = {
        {"ENTER", PANEL_BORDER},
        {" / ", SECONDARY_TEXT_COLOR},
        {"P / ESC TO RESUME", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, resumePrompt, sizeof(resumePrompt) / sizeof(resumePrompt[0]), centerX, panelY + 68, 3);

    const ColoredTextSegment restartPrompt[] = {
        {"R", ACCENT_COLOR},
        {" TO RESTART LEVEL", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegmentedText(renderer, restartPrompt, sizeof(restartPrompt) / sizeof(restartPrompt[0]), centerX, panelY + 92, 3);

    drawControlsTitle(renderer, centerX, panelY + 128);

    int controlsY = panelY + 162;
    controlsY = drawControlGroup(renderer, "MOVEMENT", movementControls, movementRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 6);
    controlsY = drawControlGroup(renderer, "MAGNET", magnetControls, magnetRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 6);
    drawControlGroup(renderer, "SYSTEM", systemControls, systemRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 0);
}
