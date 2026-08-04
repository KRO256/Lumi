#include "Slider.h"

Slider::Slider(int x, int y, int w, int h, float init, SDL_Color b, SDL_Color f)
    : Widget(x,y,w,h), value(init), bg(b), fg(f), dragging(false) {}

void Slider::setValue(float v) {
    if(v < 0.0f) v = 0.0f; else if(v > 1.0f) v = 1.0f;
    value = v;
}

void Slider::draw(SDL_Renderer* renderer) {
    // 背景
    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);
    SDL_RenderFillRect(renderer, &bounds);
    // ツマミ
    int knobW = 8;
    int knobX = bounds.x + static_cast<int>((bounds.w - knobW) * value);
    SDL_Rect knob = { knobX, bounds.y, knobW, bounds.h };
    SDL_SetRenderDrawColor(renderer, fg.r, fg.g, fg.b, fg.a);
    SDL_RenderFillRect(renderer, &knob);
}

bool Slider::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        dragging = true;
        setValue((float)(e.button.x - bounds.x) / (float)bounds.w);
        if(onChange) onChange(value);
        return true;
    }
    if(e.type == SDL_MOUSEMOTION && dragging) {
        setValue((float)(e.motion.x - bounds.x) / (float)bounds.w);
        if(onChange) onChange(value);
        return true;
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
        dragging = false;
        return true;
    }
    return false;
}