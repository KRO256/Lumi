#pragma once
#include "Widget.h"
#include <functional>

// 縦型フェーダー(LP9ミキサー風のグレーキャップ)
class Fader : public Widget {
public:
    std::function<void(float)> onChange;

    Fader(int x, int y, int w, int h, float init = 0.5f);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void setValue(float v);
    float getValue() const { return value; }

private:
    float value; // 0.0〜1.0
    bool dragging;
    SDL_Rect capRect() const;
};