#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>

// LCDディスプレイ(黒地+緑テキスト)。ラベル付きで値を表示
class Lcd : public Widget {
public:
    TTF_Font* font;
    std::string label;
    std::string value;
    SDL_Color valueColor;
    bool dim; // 消灯/無効表示

    Lcd(int x, int y, int w, int h, TTF_Font* f);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event&) override { return false; }
    void setValue(const std::string& v, const SDL_Color& c);
    void setText(const std::string& v) { value = v; }
};