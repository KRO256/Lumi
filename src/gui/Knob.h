#pragma once
#include "Widget.h"
#include <functional>

// 回転ノブ(LP9のパン/レベルノブ風)
class Knob : public Widget {
public:
    std::function<void(float)> onChange;

    Knob(int x, int y, int size, float init = 0.5f, float min = -1.0f, float max = 1.0f);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void setValue(float v);
    float getValue() const { return value; }

private:
    float value; // 0.0〜1.0(内部)
    float min, max;
    bool dragging;
    int lastY;
};