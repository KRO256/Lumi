#pragma once
#include "Widget.h"

// 縦型レベルメーター(グリーン→イエロー→レッド)
class Meter : public Widget {
public:
    float level; // 0.0〜1.0(描画時はピークホールド付き)
    float hold;  // ピークホールド値

    Meter(int x, int y, int w, int h, float init = 0.2f);
    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event&) override { return false; }
    void setLevel(float l);
};