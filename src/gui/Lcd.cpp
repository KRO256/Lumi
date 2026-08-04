#include "Lcd.h"
#include "Theme.h"

Lcd::Lcd(int x, int y, int w, int h, TTF_Font* f)
    : Widget(x, y, w, h), font(f),
      valueColor(theme::kLcdText), dim(false) {}

void Lcd::setValue(const std::string& v, const SDL_Color& c) {
    value = v;
    valueColor = c;
}

void Lcd::draw(SDL_Renderer* r) {
    theme::lcdFrame(r, bounds);
    int pad = 5;
    // ラベル(左上・薄緑)
    if(font && !label.empty()) {
        theme::lcdText(r, font, label, bounds.x + pad, bounds.y + 2,
                       dim ? theme::kLcdDim : theme::kLcdAmber);
    }
    // 値(右寄せ)
    if(font && !value.empty()) {
        theme::lcdText(r, font, value,
                       bounds.x + bounds.w - pad,
                       bounds.y + bounds.h / 2 - theme::textH(font) / 2,
                       dim ? theme::kLcdDim : valueColor, true);
    }
}
