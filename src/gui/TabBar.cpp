#include "TabBar.h"
#include "Theme.h"

TabBar::TabBar(int x, int y, int w, int h, TTF_Font* f,
               const std::vector<std::string>& it)
    : Widget(x, y, w, h), font(f), items(it), selected(0) {}

void TabBar::setSelected(int i) {
    if(i >= 0 && i < (int)items.size()) {
        selected = i;
        if(onSelect) onSelect(i);
    }
}

void TabBar::draw(SDL_Renderer* r) {
    theme::gradRect(r, bounds, theme::kBarTop, theme::kBarBottom);
    int tw = bounds.w / (int)items.size();
    for(size_t i = 0; i < items.size(); ++i) {
        SDL_Rect rc = { bounds.x + (int)i * tw, bounds.y, tw, bounds.h };
        if((int)i == selected) {
            theme::fillRoundRect(r, { rc.x + 2, rc.y + 2, tw - 4, bounds.h - 2 }, 4,
                                 {96, 96, 102, 255});
            theme::fillRoundRect(r, { rc.x + 2, rc.y + 4, tw - 4, bounds.h - 6 }, 4,
                                 {72, 72, 77, 255});
        } else {
            theme::fillRect(r, { rc.x + 2, rc.y + 2, tw - 4, bounds.h - 4 }, {56, 56, 60, 255});
        }
        if(font) {
            theme::text(r, font, items[i], rc.x + tw / 2,
                        rc.y + bounds.h / 2 - theme::textH(font) / 2,
                        (int)i == selected ? theme::kTextLight : theme::kTextMid, true);
        }
        if((int)i > 0) theme::vline(r, rc.x, rc.y + 2, rc.y + bounds.h - 2, {26, 26, 29, 255});
    }
}

bool TabBar::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        int tw = bounds.w / (int)items.size();
        int idx = (e.button.x - bounds.x) / tw;
        if(idx >= 0 && idx < (int)items.size()) setSelected(idx);
        return true;
    }
    return false;
}
