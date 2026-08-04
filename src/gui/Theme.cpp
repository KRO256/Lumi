#include "Theme.h"
#include <cmath>
#include <algorithm>

namespace theme {

// ---- パレット ----
const SDL_Color kMenuTop   = {78, 78, 82, 255};
const SDL_Color kMenuBottom= {44, 44, 47, 255};
const SDL_Color kBarTop    = {60, 60, 64, 255};
const SDL_Color kBarBottom = {38, 38, 41, 255};
const SDL_Color kPanelTop  = {54, 54, 58, 255};
const SDL_Color kPanelBottom={40, 40, 43, 255};
const SDL_Color kRulerTop  = {50, 50, 54, 255};
const SDL_Color kRulerBottom={38, 38, 41, 255};
const SDL_Color kTrackHeaderTop  = {48, 48, 52, 255};
const SDL_Color kTrackHeaderBottom={36, 36, 39, 255};
const SDL_Color kArrangeBg = {30, 30, 33, 255};
const SDL_Color kGridBeat = {40, 40, 44, 255};
const SDL_Color kGridBar  = {56, 56, 61, 255};
const SDL_Color kGridMajor= {80, 80, 86, 255};
const SDL_Color kLcdBg     = {6, 6, 10, 255};
const SDL_Color kLcdText   = {166, 218, 96, 255};
const SDL_Color kLcdRed    = {255, 96, 72, 255};
const SDL_Color kLcdAmber  = {255, 186, 64, 255};
const SDL_Color kLcdDim    = {64, 84, 44, 255};
const SDL_Color kBtnTop    = {122, 122, 128, 255};
const SDL_Color kBtnBottom = {62, 62, 66, 255};
const SDL_Color kBtnPressedTop   = {44, 44, 48, 255};
const SDL_Color kBtnPressedBottom= {70, 70, 74, 255};
const SDL_Color kLedRed    = {248, 62, 62, 255};
const SDL_Color kLedGreen  = {118, 224, 122, 255};
const SDL_Color kLedYellow = {255, 206, 40, 255};
const SDL_Color kLedBlue   = {96, 176, 255, 255};
const SDL_Color kTextLight = {235, 235, 238, 255};
const SDL_Color kTextMid   = {168, 168, 174, 255};
const SDL_Color kTextDark  = {30, 30, 32, 255};
const SDL_Color kStripTop    = {200, 200, 203, 255};
const SDL_Color kStripBottom = {166, 166, 170, 255};
const SDL_Color kStripSelTop    = {226, 214, 176, 255};
const SDL_Color kStripSelBottom = {196, 184, 148, 255};
const SDL_Color kRegionTop    = {64, 96, 200, 255};
const SDL_Color kRegionBottom = {28, 44, 116, 255};
const SDL_Color kMidiRegionTop    = {92, 168, 140, 255};
const SDL_Color kMidiRegionBottom = {36, 88, 72, 255};
const SDL_Color kInfoBgTop  = {64, 64, 68, 255};
const SDL_Color kInfoBgBottom = {48, 48, 52, 255};

// ---- 基本 ----
void fillRect(SDL_Renderer* r, int x, int y, int w, int h, const SDL_Color& c) {
    SDL_Rect rc = { x, y, w, h };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(r, &rc);
}
void fillRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(r, &rc);
}
void drawRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderDrawRect(r, &rc);
}
void hline(SDL_Renderer* r, int x0, int x1, int y, const SDL_Color& c) {
    if(x1 < x0) std::swap(x0, x1);
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderDrawLine(r, x0, y, x1, y);
}
void vline(SDL_Renderer* r, int x, int y0, int y1, const SDL_Color& c) {
    if(y1 < y0) std::swap(y0, y1);
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    SDL_RenderDrawLine(r, x, y0, x, y1);
}

void gradRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& top, const SDL_Color& bot) {
    if(rc.h <= 0) return;
    for(int y = 0; y < rc.h; ++y) {
        float t = rc.h <= 1 ? 0.f : (float)y / (float)(rc.h - 1);
        SDL_Color c = {
            (Uint8)(top.r + (int)((bot.r - top.r) * t)),
            (Uint8)(top.g + (int)((bot.g - top.g) * t)),
            (Uint8)(top.b + (int)((bot.b - top.b) * t)), 255
        };
        SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
        SDL_RenderDrawLine(r, rc.x, rc.y + y, rc.x + rc.w - 1, rc.y + y);
    }
}

void fillRoundRect(SDL_Renderer* r, const SDL_Rect& rc, int radius, const SDL_Color& c) {
    if(radius <= 0) { fillRect(r, rc, c); return; }
    if(radius * 2 > rc.h) radius = rc.h / 2;
    if(radius * 2 > rc.w) radius = rc.w / 2;
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    // 中央帯
    SDL_Rect mid = { rc.x, rc.y + radius, rc.w, rc.h - radius * 2 };
    SDL_RenderFillRect(r, &mid);
    // 左右の角を円で塗る(スキャンラインで近似)
    for(int y = -radius; y <= radius; ++y) {
        int dx = (int)(radius - sqrt((double)radius * radius - (double)y * y));
        hline(r, rc.x, rc.x + dx - 1, rc.y + radius + y, c);
        hline(r, rc.x + rc.w - dx, rc.x + rc.w - 1, rc.y + radius + y, c);
    }
}

void bevelBtn(SDL_Renderer* r, const SDL_Rect& rc, bool pressed) {
    SDL_Color top = pressed ? kBtnPressedTop : kBtnTop;
    SDL_Color bot = pressed ? kBtnPressedBottom : kBtnBottom;
    gradRect(r, rc, top, bot);
    // ベベル(ハイライト/シャドウ)
    const SDL_Color hi  = {150, 150, 155, 255};
    const SDL_Color lo  = {30, 30, 33, 255};
    const SDL_Color mid = {70, 70, 74, 255};
    hline(r, rc.x, rc.x + rc.w - 1, rc.y, pressed ? lo : hi);
    vline(r, rc.x, rc.y, rc.y + rc.h - 1, pressed ? lo : hi);
    hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, pressed ? hi : lo);
    vline(r, rc.x + rc.w - 1, rc.y, rc.y + rc.h - 1, pressed ? hi : lo);
    // 内側の落ち込み線
    if(rc.w > 4 && rc.h > 4) {
        hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y + 1, mid);
        hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y + rc.h - 2, mid);
    }
}

void fillCircle(SDL_Renderer* r, int cx, int cy, int rad, const SDL_Color& c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    for(int y = -rad; y <= rad; ++y) {
        int dx = (int)sqrt((double)rad * rad - (double)y * y);
        hline(r, cx - dx, cx + dx, cy + y, c);
    }
}

void drawCircle(SDL_Renderer* r, int cx, int cy, int rad, const SDL_Color& c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
    for(int i = 0; i <= rad * 2 + 1; ++i) {
        double a = 3.14159265358979 * 2.0 * i / (rad * 2 + 1);
        int px = cx + (int)(rad * cos(a));
        int py = cy + (int)(rad * sin(a));
        SDL_RenderDrawPoint(r, px, py);
    }
}

void text(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
          const SDL_Color& c, bool center, bool right) {
    if(!f || s.empty()) return;
    SDL_Surface* surf = TTF_RenderUTF8_Blended(f, s.c_str(), c);
    if(!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(r, surf);
    if(tex) {
        SDL_Rect dst = { x, y, surf->w, surf->h };
        if(center) dst.x = x - surf->w / 2;
        if(right)  dst.x = x - surf->w;
        SDL_RenderCopy(r, tex, nullptr, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}

void lcdText(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
             const SDL_Color& c, bool right) {
    text(r, f, s, x, y, c, false, right);
}

int textW(TTF_Font* f, const std::string& s) {
    if(!f) return 0;
    int w = 0, h = 0;
    TTF_SizeUTF8(f, s.c_str(), &w, &h);
    return w;
}
int textH(TTF_Font* f) {
    if(!f) return 0;
    return TTF_FontHeight(f);
}

void lcdFrame(SDL_Renderer* r, const SDL_Rect& rc) {
    fillRoundRect(r, rc, 4, kLcdBg);
    // 外枠の金属ベベル
    const SDL_Color lo = {20, 20, 22, 255};
    const SDL_Color hi = {110, 110, 116, 255};
    hline(r, rc.x, rc.x + rc.w - 1, rc.y, hi);
    vline(r, rc.x, rc.y, rc.y + rc.h - 1, hi);
    hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, lo);
    vline(r, rc.x + rc.w - 1, rc.y, rc.y + rc.h - 1, lo);
}

void metalPanel(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& top, const SDL_Color& bot) {
    gradRect(r, rc, top, bot);
    // ブラシメタル調の細線
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_Color hair = {255, 255, 255, 14};
    for(int y = 2; y < rc.h - 1; y += 4) {
        hline(r, rc.x, rc.x + rc.w - 1, rc.y + y, hair);
    }
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

void selectedGlow(SDL_Renderer* r, const SDL_Rect& rc, int radius) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    const SDL_Color sel = {120, 170, 255, 90};
    SDL_Rect inner = { rc.x + 1, rc.y + 1, rc.w - 2, rc.h - 2 };
    fillRoundRect(r, inner, radius, sel);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}

} // namespace theme
