#include "Button.h"

Button::Button(int x, int y, int w, int h, const std::string& label,
               TTF_Font* f, SDL_Color bg, SDL_Color fg)
    : Widget(x,y,w,h), text(label), color(bg), textColor(fg), font(f) {}

void Button::draw(SDL_Renderer* renderer) {
    // 背景
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &bounds);
    // 枠線
    SDL_SetRenderDrawColor(renderer, 255,255,255,255);
    SDL_RenderDrawRect(renderer, &bounds);
    // テキスト
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, text.c_str(), textColor);
    if(surf) {
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_Rect dst = { bounds.x + 4, bounds.y + 4, surf->w, surf->h };
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
        SDL_DestroyTexture(tex);
        SDL_FreeSurface(surf);
    }
}

bool Button::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        if(contains(e.button.x, e.button.y)) {
            if(onClick) onClick();
            return true;
        }
    }
    return false;
}