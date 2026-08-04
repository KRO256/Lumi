#include "TextField.h"
#include "Theme.h"

TextField::TextField(int x, int y, int w, int h, const std::string& init, TTF_Font* f,
                     SDL_Color b, SDL_Color c)
    : Widget(x,y,w,h), text(init), font(f), bg(b), fg(c) {}

void TextField::draw(SDL_Renderer* renderer) {
    // LCD風の凹んだフィールド
    theme::fillRoundRect(renderer, bounds, 3, {20, 20, 22, 255});
    theme::hline(renderer, bounds.x + 1, bounds.x + bounds.w - 2, bounds.y, {96, 96, 102, 255});
    theme::vline(renderer, bounds.x, bounds.y, bounds.y + bounds.h - 1, {96, 96, 102, 255});
    theme::hline(renderer, bounds.x + 1, bounds.x + bounds.w - 2, bounds.y + bounds.h - 1, {50, 50, 54, 255});
    theme::vline(renderer, bounds.x + bounds.w - 1, bounds.y, bounds.y + bounds.h - 1, {50, 50, 54, 255});
    if(!font) return;
    std::string shown = focused ? text + "_" : text;
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, shown.c_str(), fg);
    if(!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    if(tex) {
        SDL_Rect dst = { bounds.x + 4, bounds.y + (bounds.h - surf->h) / 2,
                         surf->w, surf->h };
        if(dst.w > bounds.w - 8) dst.w = bounds.w - 8; // クリップ
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}

bool TextField::handleEvent(const SDL_Event& e) {
    if(!focused) return false;
    if(e.type == SDL_TEXTINPUT) {
        text += e.text.text;
        return true;
    }
    if(e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE && !text.empty()) {
        text.erase(text.end() - 1);
        return true;
    }
    return false;
}