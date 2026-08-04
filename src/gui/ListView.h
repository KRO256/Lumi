#pragma once
#include "Widget.h"
#include <SDL_ttf.h>
#include <string>
#include <vector>

// リスト表示(ライブラリ/メディア/Bin/イベントリスト用)
// headline=true でヘッダ行+2カラム(Title / Note)を描画
class ListView : public Widget {
public:
    struct Item {
        std::string title;
        std::string note;
        SDL_Color led; // a=0 ならLEDなし
        bool indent;
        Item(const std::string& t, const std::string& n = "",
             const SDL_Color& l = {0,0,0,0}, bool ind = false)
            : title(t), note(n), led(l), indent(ind) {}
    };

    std::vector<Item> items;
    int selected;
    TTF_Font* font;
    bool headline;

    ListView(int x, int y, int w, int h, TTF_Font* f, bool head = false);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    void show(); // 可視化(選択リセット)
};