#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>

class TextField : public Widget {
    std::string text;
    TTF_Font* font;
    SDL_Color bg, fg;
public:
    TextField(int x, int y, int w, int h, const std::string& init, TTF_Font* f,
              SDL_Color b={40,40,40,255}, SDL_Color c={255,255,255,255});
    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    bool focusable() const override { return true; }
    const std::string& getText() const { return text; }
    void setText(const std::string& t) { text = t; }
};