#pragma once
#include "Widget.h"
#include <functional>

class Slider : public Widget {
    float value;// 0.0～1.0
    SDL_Color bg, fg;
    bool dragging;
public:
    std::function<void(float)> onChange;
    Slider(int x, int y, int w, int h, float init=0.5f,
           SDL_Color bg={80,80,80,255}, SDL_Color fg={0,200,0,255});
    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void setValue(float v);
    float getValue() const { return value; }
};