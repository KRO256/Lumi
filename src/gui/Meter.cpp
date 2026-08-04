#include "Meter.h"
#include "Theme.h"

Meter::Meter(int x, int y, int w, int h, float init)
    : Widget(x, y, w, h), level(init), hold(init) {}

void Meter::setLevel(float l) {
    if(l < 0.0f) l = 0.0f;
    if(l > 1.0f) l = 1.0f;
    level = l;
    if(l > hold) hold = l;
    else hold -= 0.002f;
    if(hold < 0.0f) hold = 0.0f;
}

void Meter::draw(SDL_Renderer* r) {
    theme::fillRoundRect(r, bounds, 2, {20, 20, 22, 255});
    // バックプレート内のレール
    theme::fillRect(r, bounds.x + 1, bounds.y + 1, bounds.w - 2, bounds.h - 1, {34, 34, 37, 255});

    // セグメント表示(下から上へ 10セグメント)
    int segCnt = 10;
    int segH = (bounds.h - 3) / segCnt;
    for(int s = 0; s < segCnt; ++s) {
        float th = (float)(s + 1) / (float)segCnt; // このセグメントまで達したら点灯
        SDL_Color c;
        if(s >= 8)     c = {236, 58, 46, 255};     // 上位20% レッド
        else if(s >= 6) c = {226, 204, 40, 255};   // 黄色
        else            c = {64, 200, 84, 255};    // 緑
        if(level + 0.001f >= th) {
            int yy = bounds.y + bounds.h - 2 - s * segH;
            theme::fillRect(r, bounds.x + 2, yy - segH + 1, bounds.w - 4, segH - 1, c);
        }
    }
    // ピークホールド点
    int hp = bounds.y + (int)(bounds.h * (1.0f - hold)) - 1;
    theme::fillRect(r, bounds.x + 1, hp, bounds.w - 1, 2, {255, 255, 255, 255});
}