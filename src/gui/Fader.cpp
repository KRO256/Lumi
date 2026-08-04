#include "Fader.h"
#include "Theme.h"

Fader::Fader(int x, int y, int w, int h, float init)
    : Widget(x, y, w, h), value(init), dragging(false) {}

void Fader::setValue(float v) {
    if(v < 0.0f) v = 0.0f;
    if(v > 1.0f) v = 1.0f;
    value = v;
}

SDL_Rect Fader::capRect() const {
    int capH = 18;
    int travel = bounds.h - capH;
    int y = bounds.y + (int)(travel * (1.0f - value));
    return { bounds.x, y, bounds.w, capH };
}

void Fader::draw(SDL_Renderer* r) {
    // 溝
    SDL_Rect groove = { bounds.x + bounds.w / 2 - 4, bounds.y, 8, bounds.h };
    theme::fillRoundRect(r, groove, 4, {52, 52, 56, 255});
    // 中心線
    theme::vline(r, bounds.x + bounds.w / 2, bounds.y, bounds.y + bounds.h - 1, {96, 96, 102, 255});
    // 0dBマーク
    int unity = bounds.y + (int)(bounds.h * (1.0f - 0.75f));
    theme::fillRect(r, bounds.x + bounds.w / 2 - 8, unity, 16, 1, {150, 150, 155, 255});

    // キャップ
    SDL_Rect cap = capRect();
    theme::gradRect(r, cap, {150, 150, 154, 255}, {96, 96, 100, 255});
    theme::hline(r, cap.x, cap.x + cap.w - 1, cap.y, {205, 205, 210, 255});
    theme::hline(r, cap.x, cap.x + cap.w - 1, cap.y + cap.h - 1, {55, 55, 58, 255});
    // キャップ上のフィルインジケータ
    theme::hline(r, cap.x + 2, cap.x + cap.w - 3, cap.y + cap.h / 2, {235, 235, 240, 255});
}

bool Fader::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        dragging = true;
        setValue(1.0f - (float)(e.button.y - bounds.y) / (float)bounds.h);
        if(onChange) onChange(value);
        return true;
    }
    if(e.type == SDL_MOUSEMOTION && dragging) {
        setValue(1.0f - (float)(e.motion.y - bounds.y) / (float)bounds.h);
        if(onChange) onChange(value);
        return true;
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
        dragging = false;
        return true;
    }
    return false;
}
