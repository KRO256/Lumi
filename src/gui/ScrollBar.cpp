#include "ScrollBar.h"
#include "Theme.h"

namespace {
bool inRect(const SDL_Rect& rc, int x, int y) {
    return x >= rc.x && x < rc.x + rc.w && y >= rc.y && y < rc.y + rc.h;
}
}

ScrollBar::ScrollBar(int x, int y, int w, int h, bool vert, float r)
    : Widget(x, y, w, h), vertical(vert), ratio(r), offset(0), dragging(false) {}

SDL_Rect ScrollBar::thumbRect() const {
    if(vertical) {
        int th = (int)(bounds.h * ratio);
        if(th < 16) th = 16;
        if(th > bounds.h) th = bounds.h;
        int ty = bounds.y + offset;
        int maxY = bounds.y + bounds.h - th;
        if(ty < bounds.y) ty = bounds.y;
        if(ty > maxY) ty = maxY;
        return { bounds.x + 1, ty, bounds.w - 2, th };
    }
    int tw = (int)(bounds.w * ratio);
    if(tw < 16) tw = 16;
    if(tw > bounds.w) tw = bounds.w;
    int tx = bounds.x + offset;
    int maxX = bounds.x + bounds.w - tw;
    if(tx < bounds.x) tx = bounds.x;
    if(tx > maxX) tx = maxX;
    return { tx, bounds.y + 1, tw, bounds.h - 2 };
}

void ScrollBar::draw(SDL_Renderer* r) {
    theme::gradRect(r, bounds, {40, 40, 43, 255}, {30, 30, 32, 255});
    SDL_Rect t = thumbRect();
    theme::gradRect(r, t, {130, 130, 135, 255}, {86, 86, 90, 255});
    theme::hline(r, t.x, t.x + t.w - 1, t.y, {165, 165, 170, 255});
    theme::hline(r, t.x, t.x + t.w - 1, t.y + t.h - 1, {52, 52, 55, 255});
    if(vertical) {
        theme::fillRect(r, bounds.x, bounds.y, bounds.w, 12, {58, 58, 62, 255});
        theme::fillRect(r, bounds.x, bounds.y + bounds.h - 12, bounds.w, 12, {58, 58, 62, 255});
        int mx = bounds.x + bounds.w / 2;
        for(int dy = 0; dy < 3; ++dy) {
            theme::hline(r, mx - dy, mx + dy, bounds.y + 4 + dy, {200, 200, 205, 255});
            theme::hline(r, mx - dy, mx + dy, bounds.y + bounds.h - 7 - dy, {200, 200, 205, 255});
        }
    } else {
        theme::fillRect(r, bounds.x, bounds.y, 12, bounds.h, {58, 58, 62, 255});
        theme::fillRect(r, bounds.x + bounds.w - 12, bounds.y, 12, bounds.h, {58, 58, 62, 255});
        int my = bounds.y + bounds.h / 2;
        for(int dx = 0; dx < 3; ++dx) {
            int x1 = bounds.x + 4 + dx;
            int x2 = bounds.x + bounds.w - 7 - dx;
            theme::vline(r, x1, my - dx, my + dx, {200, 200, 205, 255});
            theme::vline(r, x2, my - dx, my + dx, {200, 200, 205, 255});
        }
    }
}

void ScrollBar::setOffsetFromMouse(int m) {
    int travel, thumb, pos;
    if(vertical) {
        travel = bounds.h - 24;
        thumb = (int)(bounds.h * ratio);
        if(thumb < 16) thumb = 16;
        pos = m - bounds.y - thumb / 2;
    } else {
        travel = bounds.w - 24;
        thumb = (int)(bounds.w * ratio);
        if(thumb < 16) thumb = 16;
        pos = m - bounds.x - thumb / 2;
    }
    if(pos < 0) pos = 0;
    if(pos > travel) pos = travel;
    offset = pos;
    if(onChange) onChange();
}

bool ScrollBar::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        if(vertical) {
            SDL_Rect up = { bounds.x, bounds.y, bounds.w, 12 };
            SDL_Rect down = { bounds.x, bounds.y + bounds.h - 12, bounds.w, 12 };
            if(inRect(up, e.button.x, e.button.y)) {
                offset -= 12; if(offset < 0) offset = 0;
                if(onChange) onChange(); return true;
            }
            if(inRect(down, e.button.x, e.button.y)) {
                offset += 12;
                if(onChange) onChange(); return true;
            }
            SDL_Rect t = thumbRect();
            if(e.button.y < t.y) {
                offset -= 24; if(offset < 0) offset = 0;
                if(onChange) onChange(); return true;
            }
            if(e.button.y > t.y + t.h) {
                offset += 24;
                if(onChange) onChange(); return true;
            }
            dragging = true;
            setOffsetFromMouse(e.button.y);
        } else {
            SDL_Rect up2 = { bounds.x, bounds.y, 12, bounds.h };
            SDL_Rect dn2 = { bounds.x + bounds.w - 12, bounds.y, 12, bounds.h };
            if(inRect(up2, e.button.x, e.button.y)) {
                offset -= 12; if(offset < 0) offset = 0;
                if(onChange) onChange(); return true;
            }
            if(inRect(dn2, e.button.x, e.button.y)) {
                offset += 12;
                if(onChange) onChange(); return true;
            }
            SDL_Rect t = thumbRect();
            if(e.button.x < t.x) {
                offset -= 24; if(offset < 0) offset = 0;
                if(onChange) onChange(); return true;
            }
            if(e.button.x > t.x + t.w) {
                offset += 24;
                if(onChange) onChange(); return true;
            }
            dragging = true;
            setOffsetFromMouse(e.button.x);
        }
        if(onChange) onChange();
        return true;
    }
    if(e.type == SDL_MOUSEMOTION && dragging) {
        if(vertical) setOffsetFromMouse(e.motion.y);
        else setOffsetFromMouse(e.motion.x);
        return true;
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
        dragging = false;
        return true;
    }
    return false;
}
