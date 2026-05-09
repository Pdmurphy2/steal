#include "TinyBitmapFont.hpp"
#include <cctype>

using namespace std;

const TinyBitmapFont::Glyph& TinyBitmapFont::glyphFor(char ch) {
    // Each glyph is a 3 by 5 bitmap stored as text
    static const Glyph BLANK = {"000", "000", "000", "000", "000"};
    static const Glyph COLON = {"000", "010", "000", "010", "000"};
    static const Glyph DASH = {"000", "000", "111", "000", "000"};
    static const Glyph SLASH = {"001", "001", "010", "100", "100"};
    static const Glyph ZERO = {"111", "101", "101", "101", "111"};
    static const Glyph ONE = {"010", "110", "010", "010", "111"};
    static const Glyph TWO = {"111", "001", "111", "100", "111"};
    static const Glyph THREE = {"111", "001", "111", "001", "111"};
    static const Glyph FOUR = {"101", "101", "111", "001", "001"};
    static const Glyph FIVE = {"111", "100", "111", "001", "111"};
    static const Glyph SIX = {"111", "100", "111", "101", "111"};
    static const Glyph SEVEN = {"111", "001", "010", "010", "010"};
    static const Glyph EIGHT = {"111", "101", "111", "101", "111"};
    static const Glyph NINE = {"111", "101", "111", "001", "111"};
    static const Glyph A = {"111", "101", "111", "101", "101"};
    static const Glyph B = {"110", "101", "110", "101", "110"};
    static const Glyph C = {"111", "100", "100", "100", "111"};
    static const Glyph D = {"110", "101", "101", "101", "110"};
    static const Glyph E = {"111", "100", "110", "100", "111"};
    static const Glyph F = {"111", "100", "110", "100", "100"};
    static const Glyph G = {"111", "100", "101", "101", "111"};
    static const Glyph H = {"101", "101", "111", "101", "101"};
    static const Glyph I = {"111", "010", "010", "010", "111"};
    static const Glyph J = {"001", "001", "001", "101", "111"};
    static const Glyph K = {"101", "101", "110", "101", "101"};
    static const Glyph L = {"100", "100", "100", "100", "111"};
    static const Glyph M = {"101", "111", "111", "101", "101"};
    static const Glyph N = {"101", "111", "111", "111", "101"};
    static const Glyph O = {"111", "101", "101", "101", "111"};
    static const Glyph P = {"111", "101", "111", "100", "100"};
    static const Glyph Q = {"111", "101", "101", "111", "001"};
    static const Glyph R = {"111", "101", "111", "110", "101"};
    static const Glyph S = {"111", "100", "111", "001", "111"};
    static const Glyph T = {"111", "010", "010", "010", "010"};
    static const Glyph U = {"101", "101", "101", "101", "111"};
    static const Glyph V = {"101", "101", "101", "101", "010"};
    static const Glyph W = {"101", "101", "111", "111", "101"};
    static const Glyph X = {"101", "101", "010", "101", "101"};
    static const Glyph Y = {"101", "101", "010", "010", "010"};
    static const Glyph Z = {"111", "001", "010", "100", "111"};

    // The font treats lowercase letters as uppercase and skips unsupported symbols
    const int normalizedChar = std::toupper(static_cast<unsigned char>(ch));
    switch (normalizedChar) {
        case ' ': return BLANK;
        case ':': return COLON;
        case '-': return DASH;
        case '/': return SLASH;
        case '0': return ZERO;
        case '1': return ONE;
        case '2': return TWO;
        case '3': return THREE;
        case '4': return FOUR;
        case '5': return FIVE;
        case '6': return SIX;
        case '7': return SEVEN;
        case '8': return EIGHT;
        case '9': return NINE;
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'D': return D;
        case 'E': return E;
        case 'F': return F;
        case 'G': return G;
        case 'H': return H;
        case 'I': return I;
        case 'J': return J;
        case 'K': return K;
        case 'L': return L;
        case 'M': return M;
        case 'N': return N;
        case 'O': return O;
        case 'P': return P;
        case 'Q': return Q;
        case 'R': return R;
        case 'S': return S;
        case 'T': return T;
        case 'U': return U;
        case 'V': return V;
        case 'W': return W;
        case 'X': return X;
        case 'Y': return Y;
        case 'Z': return Z;
        default: return BLANK;
    }
}

int TinyBitmapFont::measureText(const string& text, int scale) const {
    if (text.empty())
        return 0;

    // Each character is 3 pixels wide with 1 pixel of spacing between characters
    return (int)text.size() * (scale * 4) - scale;
}

void TinyBitmapFont::draw(SDL_Renderer* renderer, const string& text, int x, int y, int scale, 
                          const SDL_Color& color) const {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    int cursorX = x;
    for (char ch : text) {
        const Glyph& glyph = glyphFor(ch);
        // Draw one scaled rectangle for every filled pixel in the glyph
        for (int row = 0; row < (int)glyph.size(); ++row) {
            for (int col = 0; col < 3; ++col) {
                if (glyph[row][col] != '1')
                    continue;

                SDL_Rect pixelRect = {
                    cursorX + (col * scale),
                    y + (row * scale),
                    scale,
                    scale
                };
                SDL_RenderFillRect(renderer, &pixelRect);
            }
        }

        cursorX += scale * 4;
    }
}

void TinyBitmapFont::drawCentered(SDL_Renderer* renderer, const string& text, int centerX, int y, int scale, const SDL_Color& color) const {
    draw(renderer, text, centerX - (measureText(text, scale) / 2), y, scale, color);
}
