#pragma once
#include <SDL.h>
#include <functional>

class Widget {
public:
    SDL_Rect bounds;
    std::function<void()> onClick;// 簡易コールバック
    bool focused;

    Widget(int x, int y, int w, int h) : bounds{x,y,w,h}, focused(false) {}
    virtual ~Widget() = default;

    virtual void draw(SDL_Renderer* renderer) = 0;
    virtual bool handleEvent(const SDL_Event&) { return false; }
    virtual bool focusable() const { return false; }

    bool contains(int mx, int my) const {
        return (mx >= bounds.x && mx < bounds.x + bounds.w &&
                my >= bounds.y && my < bounds.y + bounds.h);
    }
};