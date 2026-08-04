#include "MixerView.h"
#include <cmath>
#include <cstdio>

namespace {
const int kMenuH = 26;
const int kBarY = 26;
const int kBarH = 70;
const int kStripY = 96;
const int kStripW = 160;
const int kInfoH = 20;
const int kStripH = 762;

bool in(const SDL_Rect& rc, int x, int y) {
    return x >= rc.x && x < rc.x + rc.w && y >= rc.y && y < rc.y + rc.h;
}
} // namespace

MixerView::MixerView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : View(w, h, s, m, l), proj(p), selectedStrip(0), play(false) {
    strips.push_back(std::unique_ptr<Strip>(new Strip("Audio 1", 0)));
    strips.push_back(std::unique_ptr<Strip>(new Strip("Master", 5)));
    strips[0]->r = true;
}

void MixerView::drawKnobAt(SDL_Renderer* r, int cx, int cy, int size, float v) {
    int rad = size / 2;
    theme::fillCircle(r, cx, cy, rad - 1, {70, 70, 74, 255});
    theme::fillCircle(r, cx, cy, rad - 4, {108, 108, 112, 255});
    theme::drawCircle(r, cx, cy, rad - 1, {160, 160, 164, 255});
    theme::drawCircle(r, cx, cy, rad - 4, {60, 60, 64, 255});
    double a = (-135.0 + 270.0 * v) * 3.14159265358979 / 180.0;
    int ix = cx + (int)((rad - 5) * cos(a));
    int iy = cy + (int)((rad - 5) * sin(a));
    SDL_SetRenderDrawColor(r, 235, 235, 240, 255);
    SDL_RenderDrawLine(r, cx, cy, ix, iy);
    theme::fillCircle(r, cx, cy, 2, {235, 235, 240, 255});
}

void MixerView::buildHot() {
    hot.clear();
    struct B { int x, w, id; };
    B seg[3] = { { 8, 60, CID_SINGLE }, { 70, 60, CID_ARRANGE }, { 132, 44, CID_ALL } };
    for(int i = 0; i < 3; ++i)
        hot.push_back({ { seg[i].x, kBarY + 14, seg[i].w, 20 }, seg[i].id });
    B toggles[5] = {
        { 200, 44, CID_IO }, { 246, 56, CID_SENDS }, { 304, 60, CID_INS },
        { 366, 40, CID_EQ }, { 408, 56, CID_GROUP }
    };
    for(int i = 0; i < 5; ++i)
        hot.push_back({ { toggles[i].x, kBarY + 14, toggles[i].w, 20 }, toggles[i].id });
    hot.push_back({ { 1170, 30, 30, 30 }, CID_STOP });
    hot.push_back({ { 1204, 30, 44, 30 }, CID_PLAY });
    hot.push_back({ { 1252, 30, 30, 30 }, CID_REC });
    for(int i = 0; i < (int)strips.size(); ++i)
        hot.push_back({ { i * kStripW, kStripY, kStripW, kStripH }, CID_STRIP0 + i });
}

void MixerView::drawTopBar(SDL_Renderer* r) {
    SDL_Rect rc = { 0, kBarY, bounds.w, kBarH };
    theme::metalPanel(r, rc, theme::kBarTop, theme::kBarBottom);
    theme::hline(r, 0, bounds.w - 1, kBarY + kBarH - 1, {26, 26, 29, 255});
    wtext(r, fSmall, "View:", 12, kBarY + 18, theme::kTextMid);
    const char* segs[3] = { "Single", "Arrange", "All" };
    for(int i = 0; i < 3; ++i) {
        SDL_Rect s = { 44 + i * 64, kBarY + 14, 60, 20 };
        theme::fillRoundRect(r, s, 4, i == 0 ? (SDL_Color){88, 108, 168, 255}
                                             : (SDL_Color){52, 52, 56, 255});
        wtext(r, fSmall, segs[i], s.x + 30, s.y + 3, theme::kTextLight, true);
    }
    wtext(r, fSmall, "Show:", 264, kBarY + 18, theme::kTextMid);
    const char* toggleNames[5] = { "I/O", "Sends", "Inserts", "EQ", "Group" };
    for(int i = 0; i < 5; ++i) {
        SDL_Rect s = { 300 + i * 46, kBarY + 14, 42, 20 };
        theme::fillRoundRect(r, s, 4, (SDL_Color){86, 86, 92, 255});
        wtext(r, fSmall, toggleNames[i], s.x + 21, s.y + 3, theme::kTextLight, true);
    }
    wtext(r, fSmall, "Tempo", 1140, kBarY + 10, theme::kTextMid);
    SDL_Rect lcd = { 1140, kBarY + 22, 52, 22 };
    theme::lcdFrame(r, lcd);
    char bpmStr[16];
    snprintf(bpmStr, 16, "%.0f", proj->bpm);
    wtext(r, fSmall, bpmStr, lcd.x + lcd.w - 4, lcd.y + 5, theme::kLcdAmber, false, true);
    for(int i = 0; i < 3; ++i) {
        int bx[3] = { 1170, 1204, 1252 };
        SDL_Rect b = { bx[i], kBarY + 14, i == 1 ? 44 : 30, 30 };
        theme::fillRoundRect(r, b, 4, {36, 36, 40, 255});
        theme::hline(r, b.x + 1, b.x + b.w - 2, b.y, {120, 120, 126, 255});
        theme::hline(r, b.x + 1, b.x + b.w - 2, b.y + b.h - 1, {20, 20, 22, 255});
        const char* glyph[3] = { "\xE2\x96\xA0", "\xE2\x96\xB6", "\xE2\x97\x8F" };
        wtext(r, fSmall, glyph[i], b.x + b.w / 2, b.y + 8, theme::kTextLight, true);
        if(i == 1 && proj->playing) theme::fillRect(r, b.x + 3, b.y + 3, b.w - 6, 4, theme::kLedGreen);
    }
}

void MixerView::drawStrip(SDL_Renderer* r, int index, int x) {
    Strip& st = *strips[index];
    bool sel = (index == selectedStrip);
    SDL_Rect rc = { x, kStripY, kStripW, kStripH };
    theme::gradRect(r, rc, sel ? theme::kStripSelTop : theme::kStripTop,
                    sel ? theme::kStripSelBottom : theme::kStripBottom);
    theme::vline(r, x + kStripW - 1, kStripY, kStripY + kStripH - 1, {120, 120, 125, 255});

    int iy = kStripY + 4;
    SDL_Rect io = { x + 3, iy, kStripW - 7, 40 };
    theme::gradRect(r, io, {86, 86, 92, 255}, {58, 58, 63, 255});
    theme::hline(r, io.x, io.x + io.w - 1, io.y + io.h - 1, {34, 34, 37, 255});
    wtext(r, fSmall, "In", io.x + 3, io.y + 2, theme::kTextMid);
    wtext(r, fSmall, "1/2", io.x + io.w - 3, io.y + 2, theme::kTextLight, false, true);
    wtext(r, fSmall, "Out", io.x + 3, io.y + 20, theme::kTextMid);
    wtext(r, fSmall, "1/2", io.x + io.w - 3, io.y + 20, theme::kTextLight, false, true);
    int y = kStripY + 48;

    wtext(r, fSmall, "Inserts", x + 4, y, theme::kTextDark);
    y += 13;
    for(int k = 0; k < 5; ++k) {
        theme::fillRect(r, x + 3, y, kStripW - 7, 13, {34, 34, 37, 255});
        theme::hline(r, x + 3, x + kStripW - 5, y, {110, 110, 116, 255});
        if(k == 0 && index == 0 && proj->track.plugin) {
            wtext(r, fSmall, "Gain", x + 6, y + 1, theme::kLedGreen);
        } else {
            wtext(r, fSmall, "No Insert", x + 6, y + 1, theme::kTextLight);
        }
        y += 14;
    }
    wtext(r, fSmall, "Sends", x + 4, y, theme::kTextDark);
    y += 13;
    theme::fillRect(r, x + 3, y, kStripW - 7, 13, {34, 34, 37, 255});
    wtext(r, fSmall, "1 (Off)", x + 6, y + 1, theme::kTextLight);
    y += 16;

    if(!st.panKnob) {
        st.panKnob.reset(new Knob(x + 24, y, 30, (st.pan + 1.0f) * 0.5f, -1.0f, 1.0f));
    }
    theme::fillRect(r, x + 3, y + 2, kStripW - 7, 40, {60, 60, 64, 255});
    theme::hline(r, x + 3, x + kStripW - 5, y + 2, {110, 110, 116, 255});
    st.panKnob->draw(r);
    wtext(r, fSmall, "EQ", x + 8, y + 2, theme::kTextMid);
    y += 46;

    SDL_Color sLed = st.s ? theme::kLedYellow : (SDL_Color){70, 70, 74, 255};
    SDL_Color mLed = st.m ? theme::kLedGreen : (SDL_Color){70, 70, 74, 255};
    SDL_Color rLed = st.r ? theme::kLedRed : (SDL_Color){70, 70, 74, 255};
    theme::fillRect(r, x + 3, y, 22, 15, rLed);
    theme::fillRect(r, x + 28, y, 22, 15, sLed);
    theme::fillRect(r, x + 53, y, 22, 15, mLed);
    wtext(r, fSmall, "R", x + 14, y + 2, theme::kTextDark, true);
    wtext(r, fSmall, "S", x + 39, y + 2, theme::kTextDark, true);
    wtext(r, fSmall, "M", x + 64, y + 2, theme::kTextDark, true);
    y += 19;

    if(!st.fader) st.fader.reset(new Fader(x + 16, y, 34, 300, st.vol));
    if(!st.meter) st.meter.reset(new Meter(x + 70, y, 14, 300, 0.0f));
    st.fader->setValue(st.vol);
    st.fader->draw(r);

    float lvl = 0.0f;
    if(index == 0) {
        lvl = proj->engine.getTrackLevel(0) * st.vol;
    } else {
        lvl = proj->engine.getMasterLevel();
    }
    if(st.m) lvl = 0.0f;
    st.meter->setLevel(lvl);
    st.meter->draw(r);
    y += 304;

    SDL_Rect val = { x + 6, y, kStripW - 14, 16 };
    theme::lcdFrame(r, val);
    char volStr[16];
    snprintf(volStr, 16, "%.1f", st.vol);
    wtext(r, fSmall, volStr, val.x + val.w - 3, val.y + 2, theme::kLcdText, false, true);
    y += 20;

    SDL_Rect name = { x, y, kStripW, kStripH - (y - kStripY) };
    theme::gradRect(r, name, {74, 74, 79, 255}, {56, 56, 60, 255});
    wtext(r, fSmall, st.name, x + kStripW / 2, y + 4, theme::kTextLight, true);
}

void MixerView::draw(SDL_Renderer* r) {
    theme::fillRect(r, 0, 0, bounds.w, bounds.h, {30, 30, 33, 255});
    buildHot();
    static const char* items[] = { "Lumi", "File", "Edit", "Options", "Audio",
                                   "MIDI", "Window", "Help" };
    drawMenuBar(r, items, 8);
    drawTopBar(r);
    for(int i = 0; i < (int)strips.size(); ++i) drawStrip(r, i, i * kStripW);

    SDL_Rect rc = { 0, bounds.h - kInfoH, bounds.w, kInfoH };
    theme::gradRect(r, rc, theme::kInfoBgTop, theme::kInfoBgBottom);
    theme::hline(r, 0, bounds.w - 1, rc.y, {26, 26, 29, 255});
    wtext(r, fSmall, "Mixer - Lumi DAW", 8, rc.y + 4, theme::kTextMid);
    char s[64];
    snprintf(s, 64, "Selected: %s", strips[selectedStrip]->name.c_str());
    wtext(r, fSmall, s, bounds.w - 8, rc.y + 4, theme::kTextMid, false, true);
}

bool MixerView::handleEvent(const SDL_Event& e) {
    for(size_t i = 0; i < strips.size(); ++i) {
        Strip& st = *strips[i];
        if(st.fader && st.fader->contains(e.button.x, e.button.y)) {
            if(e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEMOTION) {
                st.fader->handleEvent(e);
                st.vol = st.fader->getValue();
                if(i == 0) proj->engine.setTrackVolume(&proj->track, st.vol);
                else proj->engine.setMasterVolume(st.vol);
            }
        }
        if(st.panKnob && st.panKnob->contains(e.button.x, e.button.y)) {
            if(e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEMOTION) {
                st.panKnob->handleEvent(e);
                st.pan = st.panKnob->getValue() * 2.0f - 1.0f;
                if(i == 0) proj->engine.setTrackPan(&proj->track, st.pan);
                else proj->engine.setMasterPan(st.pan);
            }
        }
    }
    if(e.type != SDL_MOUSEBUTTONDOWN || e.button.button != SDL_BUTTON_LEFT) return false;
    buildHot();
    for(size_t i = 0; i < hot.size(); ++i) {
        if(!in(hot[i].rc, e.button.x, e.button.y)) continue;
        int id = hot[i].id;
        switch(id) {
        case CID_SINGLE: case CID_ARRANGE: case CID_ALL: break;
        case CID_IO: case CID_SENDS: case CID_INS: case CID_EQ: case CID_GROUP: break;
        case CID_STOP: proj->stop(); break;
        case CID_PLAY: proj->play(); break;
        case CID_REC: break;
        default:
            if(id >= CID_STRIP0 && id < CID_STRIP0 + (int)strips.size())
                selectedStrip = id - CID_STRIP0;
        }
        return true;
    }
    return false;
}
