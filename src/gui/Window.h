#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <memory>
#include <functional>
#include "Widget.h"

class WaveView;

class Window {
    SDL_Window*   win;
    SDL_Renderer* renderer;
    TTF_Font*     fonts[8];
    static const int kFontSizes[8];
    std::vector<std::unique_ptr<Widget>> widgets;
    Widget* focusedWidget;
    WaveView* waveView;
    bool running;
public:
    std::function<void()> onFrame;            // 毎フレーム描画直前に呼ばれる
    std::function<void(SDL_Keycode)> onKey;   // 未処理キーイベント

    Window(const char* title, int w, int h);
    ~Window();
    void addWidget(std::unique_ptr<Widget> w);
    void setWaveView(WaveView* wv);
    void run();
    SDL_Renderer* getRenderer() { return renderer; }
    TTF_Font*     getFont() { return fonts[4]; }           // 16px(後方互換)
    TTF_Font*     fontAt(int px);                          // サイズ指定
};
