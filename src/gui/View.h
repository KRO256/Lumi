#pragma once
#include "Widget.h"
#include "Theme.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <memory>
#include <functional>

// LP9風UIウィジェット共通の小さな補助。ビュー全体(ウィンドウいっぱい)を描くWidgetの基底
class View : public Widget {
public:
    TTF_Font* fSmall;  // 11〜12px
    TTF_Font* fMid;    // 14px
    TTF_Font* fLarge;  // 18px

    View(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
        : Widget(0, 0, w, h), fSmall(s), fMid(m), fLarge(l) {}

    // 共通:メニューバー(LP9風)
    void drawMenuBar(SDL_Renderer* r, const char** items, int count);
    // 共通:パネル背景(タイトル付き)
    void drawPanel(SDL_Renderer* r, int x, int y, int w, int h,
                   const std::string& title);
    // 共通:ポップアップボタン(タイトル+▾)
    void drawPopup(SDL_Renderer* r, int x, int y, int w, const std::string& label,
                   bool on = false);
    // 共通:角丸ボタン
    void drawSmallBtn(SDL_Renderer* r, int x, int y, int w, int h,
                      const std::string& label, bool on = false);
    // 文字列(ビュー内の便利関数)
    void wtext(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
               const SDL_Color& c, bool center = false, bool right = false);
};