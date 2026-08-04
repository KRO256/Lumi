#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>

class Label : public Widget {
    TTF_Font* font;
    SDL_Color fg;
    std::string text;
public:
    Label(int x, int y, const std::string& t, TTF_Font* f,
          SDL_Color c={255,255,255,255});
    void setText(const std::string& t);
    const std::string& getText() const { return text; }
    void draw(SDL_Renderer* renderer) override;
};