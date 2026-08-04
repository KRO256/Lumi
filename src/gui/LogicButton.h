#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>

// Logic風のダークベベルボタン。LED色・トグル動作・角丸をサポート
class LogicButton : public Widget {
public:
    enum Shape { RECT, ROUND, TRANSPORT }; // TRANSPORT = 黒い丸型

    std::string text;
    Shape shape;
    int radius;
    TTF_Font* font;
    bool on;                  // トグルLED状態
    SDL_Color led;            // LED点灯色 (a=0 でLEDなし)
    bool momentary;           // trueならクリック中だけ点灯

    LogicButton(int x, int y, int w, int h, const std::string& t, TTF_Font* f,
                Shape s = RECT, int rad = 4);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void setOn(bool v) { on = v; }
    bool isOn() const { return on; }
    void setLed(const SDL_Color& c) { led = c; }

private:
    bool pressed;
};
