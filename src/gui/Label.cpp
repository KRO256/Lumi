#include "Label.h"

Label::Label(int x, int y, const std::string& t, TTF_Font* f, SDL_Color c)
    : Widget(x, y, 0, 0), font(f), fg(c), text(t) {
    setText(t);
}

void Label::setText(const std::string& t) {
    text = t;
    int tw = 0, th = 0;
    if(font) TTF_SizeUTF8(font, text.c_str(), &tw, &th);
    bounds.w = tw;
    bounds.h = th;
}

void Label::draw(SDL_Renderer* renderer) {
    if(!font || text.empty()) return;
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, text.c_str(), fg);
    if(!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    if(tex) {
        SDL_Rect dst = { bounds.x, bounds.y, surf->w, surf->h };
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}