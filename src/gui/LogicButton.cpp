#include "LogicButton.h"
#include "Theme.h"

LogicButton::LogicButton(int x, int y, int w, int h, const std::string& t, TTF_Font* f,
                         Shape s, int rad)
    : Widget(x, y, w, h), text(t), shape(s), radius(rad), font(f),
      on(false), led{0,0,0,0}, momentary(false), pressed(false) {}

void LogicButton::draw(SDL_Renderer* r) {
    if(shape == TRANSPORT) {
        // 黒い丸型トランスポートボタン
        int rad = bounds.h / 2 - 1;
        int cx = bounds.x + bounds.w / 2;
        int cy = bounds.y + bounds.h / 2;
        theme::fillCircle(r, cx, cy, rad, pressed ? theme::kBtnPressedBottom : theme::kBtnBottom);
        theme::drawCircle(r, cx, cy, rad, pressed ? theme::kBtnTop : theme::kBtnBottom);
        theme::drawCircle(r, cx, cy, rad - 1, {150,150,155,255});
        if(on) {
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            theme::fillCircle(r, cx, cy, rad - 2, led);
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        }
        return;
    }
    SDL_Rect rc = bounds;
    if(shape == ROUND) {
        theme::fillRoundRect(r, rc, radius, pressed ? theme::kBtnPressedBottom : theme::kBtnBottom);
        // 上面のハイライト
        SDL_Rect top = { rc.x, rc.y, rc.w, 1 };
        theme::hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y, pressed ? (SDL_Color){30,30,33,255} : (SDL_Color){150,150,155,255});
        // LED
        if(on && led.a != 0) {
            SDL_Rect ledrc = { rc.x + 3, rc.y + 3, rc.w - 6, 2 };
            theme::fillRect(r, ledrc, led);
        }
        // ラベル
        if(font && !text.empty()) {
            theme::text(r, font, text, rc.x + rc.w / 2, rc.y + rc.h / 2 - theme::textH(font) / 2,
                        pressed ? theme::kTextMid : theme::kTextLight, true);
        }
        return;
    }
    // RECT: ベベル付き
    theme::bevelBtn(r, rc, pressed);
    if(on && led.a != 0) {
        SDL_Rect ledrc = { rc.x + 3, rc.y + 3, rc.w - 6, 2 };
        theme::fillRect(r, ledrc, led);
    }
    if(font && !text.empty()) {
        theme::text(r, font, text, rc.x + rc.w / 2, rc.y + rc.h / 2 - theme::textH(font) / 2 + 1,
                    pressed ? theme::kTextMid : theme::kTextLight, true);
    }
}

bool LogicButton::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        if(contains(e.button.x, e.button.y)) {
            pressed = true;
            if(momentary) on = true;
            if(onClick) onClick();
            return true;
        }
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
        if(pressed) {
            pressed = false;
            if(momentary) on = false;
            return true;
        }
    }
    return false;
}
