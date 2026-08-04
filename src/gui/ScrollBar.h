#pragma once
#include "Widget.h"
#include <functional>

// Logic風スクロールバー(縦/横)
class ScrollBar : public Widget {
public:
    bool vertical;
    float ratio; // 表示範囲の割合(0〜1)
    int offset;  // スクロール位置(px)

    ScrollBar(int x, int y, int w, int h, bool vert = true, float r = 0.8f);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    std::function<void()> onChange;

private:
    bool dragging;
    SDL_Rect thumbRect() const;
    void setOffsetFromMouse(int m);
};