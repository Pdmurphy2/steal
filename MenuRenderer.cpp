#include "MenuRenderer.hpp"

#include "Global.h"

const SDL_Color PANEL_FILL = {0x14, 0x10, 0x10, 230};
const SDL_Color PANEL_BORDER = {WHITE, 255};
const SDL_Color TEXT_COLOR = {WHITE, 255};
const SDL_Color ACCENT_COLOR = {RED, 255};
const SDL_Color SECONDARY_TEXT_COLOR = {0xD8, 0xC8, 0xC3, 255};
const SDL_Color DIM_COLOR = {0x08, 0x05, 0x05, 170};
const SDL_Color GRID_COLOR = {0x2A, 0x16, 0x12, 80};
const SDL_Color CORNER_COLOR = {0x8E, 0x39, 0x22, 180};
const SDL_Color PROMPT_PULSE_COLOR = {0xFF, 0x88, 0x61, 255};

const MenuRenderer::MenuRow* MenuRenderer::movementRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"A | LEFT", "MOVE LEFT"},
        {"D | RIGHT", "MOVE RIGHT"},
        {"W | UP", "JUMP"},
        {"SPACE", "JUMP"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::magnetRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"SHIFT | J", "PUSH"},
        {"CTRL | K", "PULL"},
        {"U", "PREVIEW PUSH"},
        {"I", "PREVIEW PULL"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::menuSystemRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"ENTER", "START"},
        {"ESC", "QUIT"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

const MenuRenderer::MenuRow* MenuRenderer::pauseSystemRows(std::size_t& rowCount) {
    static const MenuRow rows[] = {
        {"P / ESC", "RESUME"},
        {"R", "RESTART LEVEL"}
    };

    rowCount = sizeof(rows) / sizeof(rows[0]);
    return rows;
}

int MenuRenderer::segmentLineWidth(const ColoredTextSegment* segments, std::size_t segmentCount, int scale) const {
    int width = 0;

    for (std::size_t index = 0; index < segmentCount; ++index) {
        const ColoredTextSegment& segment = segments[index];
        if (segment.text == nullptr || segment.text[0] == '\0')
            continue;
        width += font.measureText(segment.text, scale);
    }

    return width;
}

void MenuRenderer::drawCenteredSegments(SDL_Renderer* renderer, const ColoredTextSegment* segments, std::size_t segmentCount, int centerX, int y, int scale) const {
    int drawX = centerX - (segmentLineWidth(segments, segmentCount, scale) / 2);

    for (std::size_t index = 0; index < segmentCount; ++index) {
        const ColoredTextSegment& segment = segments[index];
        if (segment.text == nullptr || segment.text[0] == '\0')
            continue;

        font.draw(renderer, segment.text, drawX, y, scale, segment.color);
        drawX += font.measureText(segment.text, scale);
    }
}

int MenuRenderer::maxControlLabelWidth(const MenuRow* rows, std::size_t rowCount, int scale) const {
    int widest = 0;

    for (std::size_t index = 0; index < rowCount; ++index) {
        int currentWidth = font.measureText(rows[index].controlLabel, scale);
        if (currentWidth > widest)
            widest = currentWidth;
    }

    return widest;
}

SDL_Color MenuRenderer::promptPulseColor() const {
    if ((SDL_GetTicks() / 350) % 2 == 0)  // Pulse every 350ms
        return ACCENT_COLOR;
    return PROMPT_PULSE_COLOR;
}

void MenuRenderer::drawPanelBackdrop(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const {
    SDL_SetRenderDrawColor(renderer, GRID_COLOR.r, GRID_COLOR.g, GRID_COLOR.b, GRID_COLOR.a);

    // Draw subtle line background for menu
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

    // Draw corner marks
    SDL_RenderDrawLine(renderer, left, top, left + lineLength, top);
    SDL_RenderDrawLine(renderer, left, top, left, top + lineLength);
    SDL_RenderDrawLine(renderer, right, top, right - lineLength, top);
    SDL_RenderDrawLine(renderer, right, top, right, top + lineLength);
    SDL_RenderDrawLine(renderer, left, bottom, left + lineLength, bottom);
    SDL_RenderDrawLine(renderer, left, bottom, left, bottom - lineLength);
    SDL_RenderDrawLine(renderer, right, bottom, right - lineLength, bottom);
    SDL_RenderDrawLine(renderer, right, bottom, right, bottom - lineLength);
}

void MenuRenderer::drawOverlayFrame(SDL_Renderer* renderer, int panelX, int panelY, int panelWidth, int panelHeight) const {
    SDL_Rect dimRect = {0, 0, SCREEN_W, SCREEN_H};
    SDL_SetRenderDrawColor(renderer, DIM_COLOR.r, DIM_COLOR.g, DIM_COLOR.b, DIM_COLOR.a);
    SDL_RenderFillRect(renderer, &dimRect);

    SDL_Rect panelRect = {panelX, panelY, panelWidth, panelHeight};
    SDL_SetRenderDrawColor(renderer, PANEL_FILL.r, PANEL_FILL.g, PANEL_FILL.b, PANEL_FILL.a);
    SDL_RenderFillRect(renderer, &panelRect);
    drawPanelBackdrop(renderer, panelX, panelY, panelWidth, panelHeight);

    SDL_SetRenderDrawColor(renderer, PANEL_BORDER.r, PANEL_BORDER.g, PANEL_BORDER.b, PANEL_BORDER.a);
    SDL_RenderDrawRect(renderer, &panelRect);

    SDL_Rect innerBorder = {panelX + 6, panelY + 6, panelWidth - 12, panelHeight - 12};
    SDL_SetRenderDrawColor(renderer, ACCENT_COLOR.r, ACCENT_COLOR.g, ACCENT_COLOR.b, ACCENT_COLOR.a);
    SDL_RenderDrawRect(renderer, &innerBorder);
}

void MenuRenderer::drawSectionRule(SDL_Renderer* renderer, int leftX, int rightX, int y, const char* title, int scale) const {
    font.draw(renderer, title, leftX, y, scale, ACCENT_COLOR);

    int lineY = y + (scale * 2);
    int lineStartX = leftX + 110;
    int lineEndX = rightX - 26;

    SDL_SetRenderDrawColor(renderer, CORNER_COLOR.r, CORNER_COLOR.g, CORNER_COLOR.b, CORNER_COLOR.a);
    SDL_RenderDrawLine(renderer, lineStartX, lineY, lineEndX, lineY);
}

void MenuRenderer::drawControlsHeader(SDL_Renderer* renderer, int centerX, int y) const {
    const char* title = "CONTROLS";
    const int scale = 4;
    const int titleWidth = font.measureText(title, scale);
    const int lineY = y + 8;

    SDL_SetRenderDrawColor(renderer, CORNER_COLOR.r, CORNER_COLOR.g, CORNER_COLOR.b, CORNER_COLOR.a);
    SDL_RenderDrawLine(renderer, centerX - (titleWidth / 2) - 68, lineY, centerX - (titleWidth / 2) - 16, lineY);
    SDL_RenderDrawLine(renderer, centerX + (titleWidth / 2) + 16, lineY, centerX + (titleWidth / 2) + 68, lineY);

    font.drawCentered(renderer, title, centerX, y, scale, PANEL_BORDER);
}

int MenuRenderer::drawControlSection(SDL_Renderer* renderer, const char* title, const MenuRow* rows, std::size_t rowCount,
                                     int leftX, int actionLabelX, int rightX, int startY, int rowScale, int rowGap, int sectionGap) const {
    drawSectionRule(renderer, leftX, rightX, startY, title, 3);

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
    const MenuRow* movementControls = movementRows(movementRowCount);
    const MenuRow* magnetControls = magnetRows(magnetRowCount);
    const MenuRow* systemControls = menuSystemRows(systemRowCount);

    const int panelX = 36;
    const int panelY = 28;
    const int panelWidth = SCREEN_W - (panelX * 2);
    const int panelHeight = SCREEN_H - (panelY * 2);
    const int centerX = SCREEN_W / 2;
    const int listLeftX = panelX + 80;
    const int sectionRightX = panelX + panelWidth - 82;
    const int rowScale = 2;
    int controlLabelColumnWidth = maxControlLabelWidth(movementControls, movementRowCount, rowScale);

    int magnetControlLabelWidth = maxControlLabelWidth(magnetControls, magnetRowCount, rowScale);
    if (magnetControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = magnetControlLabelWidth;

    int systemControlLabelWidth = maxControlLabelWidth(systemControls, systemRowCount, rowScale);
    if (systemControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = systemControlLabelWidth;

    const int actionLabelX = listLeftX + controlLabelColumnWidth + 34;

    drawOverlayFrame(renderer, panelX, panelY, panelWidth, panelHeight);
    font.drawCentered(renderer, "STEAL", centerX, panelY + 18, 7, ACCENT_COLOR);

    const ColoredTextSegment startPrompt[] = {
        {"PRESS ", SECONDARY_TEXT_COLOR},
        {"ENTER", promptPulseColor()},
        {" TO START", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegments(renderer, startPrompt, sizeof(startPrompt) / sizeof(startPrompt[0]), centerX, panelY + 68, 3);

    const ColoredTextSegment quitPrompt[] = {
        {"ESC", ACCENT_COLOR},
        {" TO QUIT", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegments(renderer, quitPrompt, sizeof(quitPrompt) / sizeof(quitPrompt[0]), centerX, panelY + 92, 3);

    drawControlsHeader(renderer, centerX, panelY + 128);

    int controlsY = panelY + 164;
    controlsY = drawControlSection(renderer, "MOVEMENT", movementControls, movementRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 6);
    controlsY = drawControlSection(renderer, "MAGNET", magnetControls, magnetRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 6);
    drawControlSection(renderer, "SYSTEM", systemControls, systemRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 16, 0);
}

void MenuRenderer::drawPauseMenu(SDL_Renderer* renderer) const {
    std::size_t movementRowCount = 0;
    std::size_t magnetRowCount = 0;
    std::size_t systemRowCount = 0;
    const MenuRow* movementControls = movementRows(movementRowCount);
    const MenuRow* magnetControls = magnetRows(magnetRowCount);
    const MenuRow* systemControls = pauseSystemRows(systemRowCount);

    const int panelX = 36;
    const int panelY = 22;
    const int panelWidth = SCREEN_W - (panelX * 2);
    const int panelHeight = SCREEN_H - (panelY * 2);
    const int centerX = SCREEN_W / 2;
    const int listLeftX = panelX + 82;
    const int sectionRightX = panelX + panelWidth - 80;
    const int rowScale = 2;
    int controlLabelColumnWidth = maxControlLabelWidth(movementControls, movementRowCount, rowScale);

    int magnetControlLabelWidth = maxControlLabelWidth(magnetControls, magnetRowCount, rowScale);
    if (magnetControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = magnetControlLabelWidth;

    int systemControlLabelWidth = maxControlLabelWidth(systemControls, systemRowCount, rowScale);
    if (systemControlLabelWidth > controlLabelColumnWidth)
        controlLabelColumnWidth = systemControlLabelWidth;

    const int actionLabelX = listLeftX + controlLabelColumnWidth + 34;

    drawOverlayFrame(renderer, panelX, panelY, panelWidth, panelHeight);
    font.drawCentered(renderer, "PAUSED", centerX, panelY + 18, 7, ACCENT_COLOR);

    const ColoredTextSegment resumePrompt[] = {
        {"ENTER", PANEL_BORDER},
        {" / ", SECONDARY_TEXT_COLOR},
        {"P / ESC TO RESUME", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegments(renderer, resumePrompt, sizeof(resumePrompt) / sizeof(resumePrompt[0]), centerX, panelY + 68, 3);

    const ColoredTextSegment restartPrompt[] = {
        {"R", ACCENT_COLOR},
        {" TO RESTART LEVEL", SECONDARY_TEXT_COLOR}
    };
    drawCenteredSegments(renderer, restartPrompt, sizeof(restartPrompt) / sizeof(restartPrompt[0]), centerX, panelY + 92, 3);

    drawControlsHeader(renderer, centerX, panelY + 128);

    int controlsY = panelY + 162;
    controlsY = drawControlSection(renderer, "MOVEMENT", movementControls, movementRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 6);
    controlsY = drawControlSection(renderer, "MAGNET", magnetControls, magnetRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 6);
    drawControlSection(renderer, "SYSTEM", systemControls, systemRowCount, listLeftX, actionLabelX, sectionRightX, controlsY, rowScale, 15, 0);
}
