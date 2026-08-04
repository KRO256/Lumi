#include "ListView.h"
#include "Theme.h"

ListView::ListView(int x, int y, int w, int h, TTF_Font* f, bool head)
    : Widget(x, y, w, h), selected(-1), font(f), headline(head) {}

void ListView::show() { selected = -1; }

void ListView::draw(SDL_Renderer* r) {
    theme::fillRect(r, bounds, {44, 44, 48, 255});
    int headerH = headline ? 20 : 0;
    int rowH = 18;
    int colW = bounds.w / 2;
    if(headline) {
        theme::gradRect(r, { bounds.x, bounds.y, bounds.w, headerH },
                        {86, 86, 92, 255}, {62, 62, 66, 255});
        if(font) {
            theme::text(r, font, "Name", bounds.x + 8, bounds.y + 3, theme::kTextLight);
            theme::text(r, font, "Note", bounds.x + colW + 8, bounds.y + 3, theme::kTextLight);
        }
        theme::hline(r, bounds.x, bounds.x + bounds.w - 1, bounds.y + headerH - 1,
                     {26, 26, 29, 255});
    }
    int y = bounds.y + headerH;
    for(size_t i = 0; i < items.size(); ++i) {
        if(y + rowH > bounds.y + bounds.h) break;
        if((int)i == selected) {
            theme::fillRect(r, bounds.x + 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        } else if((int)i % 2 == 1) {
            theme::fillRect(r, bounds.x, y, bounds.w, rowH, {40, 40, 44, 255});
        }
        int x = bounds.x + 3;
        if(items[i].indent) x += 12;
        if(items[i].led.a != 0)
            theme::fillRect(r, x, y + rowH / 2 - 1, 8, 3, items[i].led);
        int tx = x + (items[i].led.a != 0 ? 12 : 0);
        SDL_Color tc = (int)i == selected ? theme::kTextLight : theme::kTextMid;
        if(font) theme::text(r, font, items[i].title, tx, y + 2, tc);
        if(items[i].note.size() > 0 && font)
            theme::text(r, font, items[i].note, bounds.x + colW + 8, y + 2, tc);
        theme::hline(r, bounds.x, bounds.x + bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
}

bool ListView::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT &&
       contains(e.button.x, e.button.y)) {
        int headerH = headline ? 20 : 0;
        int rowH = 18;
        int idx = (e.button.y - bounds.y - headerH) / rowH;
        if(idx >= 0 && idx < (int)items.size()) selected = idx;
        return true;
    }
    return false;
}
