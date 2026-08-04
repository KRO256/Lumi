#pragma once
#include <SDL.h>
#include <functional>

class Widget {
public:
    SDL_Rect bounds;
    std::function<void()> onClick;// 簡易コールバック
    bool focused;
    bool visible;

    Widget(int x, int y, int w, int h) : bounds{x,y,w,h}, focused(false), visible(true) {}
    virtual ~Widget() = default;

    void show(bool v) { visible = v; }
    bool isVisible() const { return visible; }

    virtual void draw(SDL_Renderer* renderer) = 0;
    virtual bool handleEvent(const SDL_Event&) { return false; }
    virtual bool focusable() const { return false; }

    bool contains(int mx, int my) const {
        return (mx >= bounds.x && mx < bounds.x + bounds.w &&
                my >= bounds.y && my < bounds.y + bounds.h);
    }
};