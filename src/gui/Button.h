#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>

class Button : public Widget {
    std::string text;
    SDL_Color color, textColor;
    TTF_Font* font;
public:
    Button(int x, int y, int w, int h, const std::string& label,
           TTF_Font* f, SDL_Color bg, SDL_Color fg);
    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
};