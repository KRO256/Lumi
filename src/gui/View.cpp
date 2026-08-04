#include "View.h"

void View::drawMenuBar(SDL_Renderer* r, const char** items, int count) {
    SDL_Rect rc = { 0, 0, bounds.w, 26 };
    theme::gradRect(r, rc, theme::kMenuTop, theme::kMenuBottom);
    int x = 14;
    for(int i = 0; i < count; ++i) {
        wtext(r, fSmall, items[i], x, rc.y + 6, theme::kTextLight);
        x += theme::textW(fSmall, items[i]) + 18;
    }
    theme::hline(r, 0, bounds.w - 1, 25, {26, 26, 29, 255});
}

void View::drawPanel(SDL_Renderer* r, int x, int y, int w, int h,
                     const std::string& title) {
    SDL_Rect rc = { x, y, w, h };
    theme::metalPanel(r, rc, theme::kPanelTop, theme::kPanelBottom);
    // 上にタイトルバー風の帯
    if(!title.empty()) {
        SDL_Rect head = { x, y, w, 18 };
        theme::gradRect(r, head, {66, 66, 71, 255}, {52, 52, 56, 255});
        theme::hline(r, x, x + w - 1, y + 17, {30, 30, 33, 255});
        wtext(r, fSmall, title, x + 6, y + 3, theme::kTextMid);
    }
    theme::hline(r, x, x + w - 1, y, {120, 120, 126, 255});
    theme::vline(r, x, y, y + h - 1, {120, 120, 126, 255});
    theme::hline(r, x, x + w - 1, y + h - 1, {28, 28, 30, 255});
    theme::vline(r, x + w - 1, y, y + h - 1, {28, 28, 30, 255});
}

void View::drawPopup(SDL_Renderer* r, int x, int y, int w, const std::string& label,
                     bool on) {
    SDL_Rect rc = { x, y, w, 20 };
    theme::fillRoundRect(r, rc, 4, on ? (SDL_Color){96, 96, 102, 255} : (SDL_Color){52, 52, 56, 255});
    theme::hline(r, x + 1, x + w - 2, y, {122, 122, 128, 255});
    theme::hline(r, x + 1, x + w - 2, y + 19, {30, 30, 33, 255});
    wtext(r, fSmall, label, x + 5, y + 4, theme::kTextLight);
    // ▾
    int mx = x + w - 9;
    int my = y + 10;
    for(int dy = 0; dy < 3; ++dy)
        theme::hline(r, mx - dy, mx + dy, my - 1 + dy, theme::kTextLight);
}

void View::drawSmallBtn(SDL_Renderer* r, int x, int y, int w, int h,
                        const std::string& label, bool on) {
    SDL_Rect rc = { x, y, w, h };
    theme::fillRoundRect(r, rc, 4, on ? (SDL_Color){86, 86, 92, 255} : (SDL_Color){54, 54, 58, 255});
    theme::hline(r, x + 1, x + w - 2, y, on ? (SDL_Color){40, 40, 44, 255} : (SDL_Color){122, 122, 128, 255});
    theme::hline(r, x + 1, x + w - 2, y + h - 1, on ? (SDL_Color){122, 122, 128, 255} : (SDL_Color){28, 28, 30, 255});
    wtext(r, fSmall, label, x + w / 2, y + (h - theme::textH(fSmall)) / 2,
          on ? theme::kTextLight : theme::kTextMid, true);
}

void View::wtext(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
                 const SDL_Color& c, bool center, bool right) {
    theme::text(r, f, s, x, y, c, center, right);
}
