#include "Knob.h"
#include "Theme.h"
#include <cmath>

Knob::Knob(int x, int y, int size, float init, float mn, float mx)
    : Widget(x, y, size, size), value(init), min(mn), max(mx),
      dragging(false), lastY(0) {}

void Knob::setValue(float v) {
    if(v < 0.0f) v = 0.0f;
    if(v > 1.0f) v = 1.0f;
    value = v;
}

void Knob::draw(SDL_Renderer* r) {
    int rad = bounds.w / 2;
    int cx = bounds.x + rad;
    int cy = bounds.y + rad;
    // 面
    theme::fillCircle(r, cx, cy, rad - 1, {70, 70, 74, 255});
    theme::fillCircle(r, cx, cy, rad - 4, {108, 108, 112, 255});
    // 縁のハイライト
    theme::drawCircle(r, cx, cy, rad - 1, {160, 160, 164, 255});
    theme::drawCircle(r, cx, cy, rad - 4, {60, 60, 64, 255});
    // インジケータ(-135°〜+135°)
    double a = -135.0 + 270.0 * value;
    double ar = a * 3.14159265358979 / 180.0;
    int ix = cx + (int)((rad - 6) * cos(ar));
    int iy = cy + (int)((rad - 6) * sin(ar));
    SDL_SetRenderDrawColor(r, 235, 235, 240, 255);
    SDL_RenderDrawLine(r, cx, cy, ix, iy);
    theme::fillCircle(r, cx, cy, 3, {235, 235, 240, 255});
    // ドット目盛り(0度位置)
    theme::fillCircle(r, cx, cy - rad + 2, 1, {50, 50, 54, 255});
}

bool Knob::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        dragging = true;
        lastY = e.button.y;
        return true;
    }
    if(e.type == SDL_MOUSEMOTION && dragging) {
        float delta = (float)(lastY - e.motion.y) / 120.0f;
        setValue(value + delta);
        lastY = e.motion.y;
        if(onChange) onChange(value);
        return true;
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
        dragging = false;
        return true;
    }
    return false;
}
