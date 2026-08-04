#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>
#include <vector>
#include <functional>

// LP9下部のタブバー(Library / Media / Apple Loops / Bin ...)
class TabBar : public Widget {
public:
    TTF_Font* font;
    std::vector<std::string> items;
    int selected;
    std::function<void(int)> onSelect;

    TabBar(int x, int y, int w, int h, TTF_Font* f,
           const std::vector<std::string>& it);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void setSelected(int i);
};