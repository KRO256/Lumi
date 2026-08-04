#include "ArrangeView.h"
#include "ScrollBar.h"
#include "ListView.h"
#include <cmath>
#include <algorithm>
#include <cstdio>

namespace {
const int kMenuH = 26;
const int kTransY = 26;
const int kTransH = 56;
const int kToolsY = 82;
const int kToolsH = 32;
const int kGridTop = 114;
const int kInspectW = 196;
const int kHeaderW = 136;
const int kScrollW = 12;
const int kRulerH = 24;
const int kTabH = 26;
const int kInfoH = 20;
const int kTrackH = 46;
const int kTabTopY = 710;
const int kPanelY = 736;
const int kGridX = kInspectW + kHeaderW;
const double kPxPerBar = 58.0;

bool in(const SDL_Rect& rc, int x, int y) {
    return x >= rc.x && x < rc.x + rc.w && y >= rc.y && y < rc.y + rc.h;
}
} // namespace

const char* ArrangeView::toolName(int t) {
    static const char* n[13] = {
        "Pointer", "Pencil", "Eraser", "Text", "Scissors", "Glue", "Solo",
        "Marquee", "Zoom", "Flex", "Crossfade", "Sample Edit", "Automation"
    };
    return (t >= 0 && t < 13) ? n[t] : "";
}

ArrangeView::ArrangeView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : View(w, h, s, m, l), proj(p), selectedTool(0), bpmDragging(false), bpmDragX(0) {}

void ArrangeView::drawKnobAt(SDL_Renderer* r, int cx, int cy, int size, float v) {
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

void ArrangeView::drawToolIcon(SDL_Renderer* r, int cx, int cy, int tool) {
    SDL_Color c = theme::kTextLight;
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    switch(tool) {
    case 0:
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx + 2, cy - 5);
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx + 5, cy + 2);
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx - 1, cy - 4);
        break;
    case 1:
        SDL_RenderDrawLine(r, cx - 5, cy + 4, cx + 4, cy - 5);
        SDL_RenderDrawLine(r, cx + 1, cy - 4, cx + 4, cy - 5);
        break;
    case 2:
        theme::drawRect(r, { cx - 5, cy - 4, 9, 8 }, c);
        SDL_RenderDrawLine(r, cx - 5, cy + 4, cx + 4, cy - 5);
        break;
    case 3: wtext(r, fSmall, "T", cx, cy - 5, c, true); break;
    case 4:
        SDL_RenderDrawLine(r, cx - 5, cy - 5, cx + 4, cy + 4);
        SDL_RenderDrawLine(r, cx + 4, cy - 5, cx - 5, cy + 4);
        break;
    case 5: wtext(r, fSmall, "G", cx, cy - 5, c, true); break;
    case 6: wtext(r, fSmall, "S", cx, cy - 5, c, true); break;
    case 7:
        for(int dx = 0; dx <= 10; dx += 3) {
            SDL_RenderDrawPoint(r, cx - 5 + dx, cy - 4);
            SDL_RenderDrawPoint(r, cx - 5 + dx, cy + 4);
        }
        for(int dy = 0; dy <= 8; dy += 3) {
            SDL_RenderDrawPoint(r, cx - 5, cy - 4 + dy);
            SDL_RenderDrawPoint(r, cx + 5, cy - 4 + dy);
        }
        break;
    case 8:
        theme::drawCircle(r, cx - 2, cy - 2, 4, c);
        SDL_RenderDrawLine(r, cx + 1, cy + 1, cx + 5, cy + 5);
        break;
    case 9:
        for(int x = -5; x <= 5; ++x)
            SDL_RenderDrawPoint(r, cx + x, cy - 4 + (x < 0 ? -x : x) / 2);
        break;
    case 10: wtext(r, fSmall, "X", cx, cy - 5, c, true); break;
    case 11:
        for(int x = -5; x <= 5; ++x) {
            int yy = (int)(sin(x * 1.2) * 4);
            SDL_RenderDrawPoint(r, cx + x, cy + yy);
        }
        break;
    case 12: wtext(r, fSmall, "A", cx, cy - 5, c, true); break;
    }
}

void ArrangeView::buildHot() {
    hot.clear();
    struct T { int x, w, id; };
    T tr[12] = {
        { 868, 30, CID_REW }, { 900, 30, CID_FWD }, { 932, 30, CID_CYCLE },
        { 964, 30, CID_SOLO }, { 996, 30, CID_MUTE }, { 1032, 34, CID_STOP },
        { 1070, 46, CID_PLAY }, { 1120, 34, CID_REC }, { 1170, 28, CID_PAUSE },
        { 1202, 24, CID_PUNCH }, { 1228, 24, CID_MIDI }, { 1254, 24, CID_CLICK }
    };
    for(int i = 0; i < 12; ++i)
        hot.push_back({ { tr[i].x, 34, tr[i].w, 38 }, tr[i].id });
    for(int i = 0; i < 13; ++i)
        hot.push_back({ { 8 + i * 27, 86, 24, 22 }, CID_TOOL0 + i });

    int y = kGridTop + kRulerH;
    hot.push_back({ { kInspectW + kHeaderW - 50, y + 3, 15, 13 }, 2001 });
    hot.push_back({ { kInspectW + kHeaderW - 33, y + 3, 15, 13 }, 2002 });
    hot.push_back({ { kInspectW + kHeaderW - 16, y + 3, 15, 13 }, 2003 });
    hot.push_back({ { kInspectW, y, kHeaderW, kTrackH }, 2000 });
}

void ArrangeView::draw(SDL_Renderer* r) {
    theme::fillRect(r, 0, 0, bounds.w, bounds.h, {30, 30, 33, 255});
    buildHot();
    drawMenu(r);
    drawTransport(r);
    drawTools(r);
    drawInspector(r);
    drawArrange(r);
    drawBottom(r);
    drawInfoLine(r);
}

bool ArrangeView::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEMOTION) {
        if(bpmDragging) {
            int dx = e.motion.x - bpmDragX;
            if(dx != 0) {
                proj->setBpm(proj->bpm + dx * 0.2);
                bpmDragX = e.motion.x;
            }
            return true;
        }
        return false;
    }
    if(e.type == SDL_MOUSEBUTTONUP) {
        if(bpmDragging && e.button.button == SDL_BUTTON_LEFT) {
            bpmDragging = false;
            return true;
        }
        return false;
    }
    if(e.type != SDL_MOUSEBUTTONDOWN || e.button.button != SDL_BUTTON_LEFT) return false;
    buildHot();
    for(size_t i = 0; i < hot.size(); ++i) {
        if(!in(hot[i].rc, e.button.x, e.button.y)) continue;
        int id = hot[i].id;
        if(id >= CID_REW && id <= CID_CLICK) {
            switch(id) {
            case CID_REW: proj->stop(); break;
            case CID_FWD: break;
            case CID_CYCLE: break;
            case CID_SOLO: break;
            case CID_MUTE: break;
            case CID_STOP: proj->stop(); break;
            case CID_PLAY: proj->play(); break;
            case CID_REC: break;
            case CID_PAUSE: break;
            case CID_PUNCH: break;
            case CID_MIDI: break;
            case CID_CLICK:
                proj->engine.setClick(!proj->engine.isClickOn(), proj->bpm);
                break;
            }
            return true;
        }
        if(id >= CID_TOOL0 && id < CID_TOOL0 + 13) { selectedTool = id - CID_TOOL0; return true; }
        if(id == 2000) return true;
        if(id == 2001) { proj->track.soloed = !proj->track.soloed; return true; }
        if(id == 2002) { proj->track.muted = !proj->track.muted; return true; }
        if(id == 2003) return true;
        return true;
    }

    SDL_Rect bpmLcd = { 332, 32, 56, 30 };
    if(in(bpmLcd, e.button.x, e.button.y)) {
        bpmDragging = true;
        bpmDragX = e.button.x;
        return true;
    }

    if(e.button.x > kGridX - 1 && e.button.x < bounds.w - kScrollW &&
       e.button.y > kGridTop && e.button.y < kTabTopY) {
        double bar = (e.button.x - kGridX) / kPxPerBar;
        double samplesPerBar = proj->samplesPerBar();
        size_t pos = (size_t)((bar - 1.0) * samplesPerBar);
        if(pos < 0) pos = 0;
        proj->engine.seek(&proj->track, pos);
        return true;
    }
    return false;
}

void ArrangeView::drawMenu(SDL_Renderer* r) {
    static const char* items[] = { "Lumi", "File", "Edit", "Options", "Audio",
                                   "MIDI", "Window", "Help" };
    drawMenuBar(r, items, 8);
}

void ArrangeView::drawTransport(SDL_Renderer* r) {
    SDL_Rect bar = { 0, kTransY, bounds.w, kTransH };
    theme::metalPanel(r, bar, theme::kBarTop, theme::kBarBottom);
    theme::hline(r, 0, bounds.w - 1, kTransY + kTransH - 1, {26, 26, 29, 255});

    int barN = proj->currentBar();
    int beatN = proj->currentBeat();
    int tickN = proj->currentTick();
    char posv[32], timev[32], tempv[16];
    snprintf(posv, 32, "%02d.%d.%d", barN, beatN, tickN);
    double secs = proj->positionSec();
    int isecs = (int)secs;
    int fracs = (int)((secs - isecs) * 100.0);
    snprintf(timev, 32, "%d:%02d:%02d", isecs / 60, isecs % 60, fracs);
    snprintf(tempv, 16, "%.0f", proj->bpm);

    struct L { int x, w; const char* lbl; std::string val; SDL_Color c; };
    L lcds[3] = {
        { 12, 172, "POS", posv, proj->playing ? theme::kLcdRed : theme::kLcdText },
        { 194, 128, "TIME", timev, theme::kLcdText },
        { 332, 56, "BPM", tempv, theme::kLcdAmber }
    };
    for(int i = 0; i < 3; ++i) {
        SDL_Rect rc = { lcds[i].x, 32, lcds[i].w, 30 };
        theme::lcdFrame(r, rc);
        wtext(r, fSmall, lcds[i].lbl, rc.x + 5, rc.y + 2, theme::kLcdDim);
        wtext(r, fSmall, lcds[i].val, rc.x + rc.w - 5, rc.y + rc.h / 2 - theme::textH(fSmall) / 2,
              lcds[i].c, false, true);
    }

    drawPopup(r, 398, 36, 44, "4/4");
    drawPopup(r, 448, 36, 58, "C Maj");
    drawPopup(r, 512, 36, 50, "+0");

    wtext(r, fSmall, "VOL", 584, 28, theme::kTextMid);
    drawKnobAt(r, 592, 46, 26, proj->engine.getMasterVolume());
    wtext(r, fSmall, "PAN", 668, 28, theme::kTextMid);
    drawKnobAt(r, 676, 46, 26, (proj->engine.getMasterPan() + 1.0f) * 0.5f);

    drawPopup(r, 748, 36, 86, "LCD Mode");

    struct B { int x, w; const char* t; bool on; SDL_Color led; bool round; };
    SDL_Color none = {0,0,0,0};
    bool isPlaying = proj->playing;
    bool isClickOn = proj->engine.isClickOn();
    B bt[12] = {
        { 868, 30, "\xE2\x97\x80\xE2\x97\x80", false, none, false },
        { 900, 30, "\xE2\x96\xB6\xE2\x96\xB6", false, none, false },
        { 932, 30, "CYCL", false, theme::kLedYellow, false },
        { 964, 30, "SOLO", false, theme::kLedYellow, false },
        { 996, 30, "MUTE", false, theme::kLedGreen, false },
        { 1032, 34, "\xE2\x96\xA0", isPlaying, theme::kLedYellow, true },
        { 1070, 46, "\xE2\x96\xB6", isPlaying, theme::kLedGreen, true },
        { 1120, 34, "\xE2\x97\x8F", false, theme::kLedRed, true },
        { 1170, 28, "||", false, theme::kLedBlue, false },
        { 1202, 24, "P", false, theme::kLedBlue, false },
        { 1228, 24, "MI", false, theme::kLedGreen, false },
        { 1254, 24, "M", isClickOn, theme::kLedGreen, false }
    };
    for(int i = 0; i < 12; ++i) {
        SDL_Rect rc = { bt[i].x, 34, bt[i].w, 38 };
        theme::fillRoundRect(r, rc, 4, {36, 36, 40, 255});
        theme::hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y, {120, 120, 126, 255});
        theme::hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y + rc.h - 1, {20, 20, 22, 255});
        if(bt[i].on) {
            theme::fillRoundRect(r, { rc.x + 3, rc.y + 3, rc.w - 6, 4 }, 2, bt[i].led);
        }
        wtext(r, fSmall, bt[i].t, rc.x + rc.w / 2, rc.y + (rc.h - theme::textH(fSmall)) / 2 + 3,
              theme::kTextLight, true);
    }
    theme::vline(r, 1030, 36, 70, {26, 26, 29, 255});
}

void ArrangeView::drawTools(SDL_Renderer* r) {
    SDL_Rect bar = { 0, kToolsY, bounds.w, kToolsH };
    theme::metalPanel(r, bar, {52, 52, 56, 255}, {38, 38, 41, 255});
    theme::hline(r, 0, bounds.w - 1, kToolsY + kToolsH - 1, {26, 26, 29, 255});
    for(int i = 0; i < 13; ++i) {
        SDL_Rect rc = { 8 + i * 27, 86, 24, 22 };
        bool sel = (i == selectedTool);
        theme::fillRoundRect(r, rc, 3, sel ? (SDL_Color){88, 108, 168, 255}
                                           : (SDL_Color){52, 52, 56, 255});
        if(!sel) {
            theme::hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y, {110, 110, 116, 255});
            theme::hline(r, rc.x + 1, rc.x + rc.w - 2, rc.y + rc.h - 1, {28, 28, 30, 255});
        }
        drawToolIcon(r, rc.x + 12, rc.y + 11, i);
    }
    wtext(r, fSmall, "Tools", 380, 90, theme::kTextMid);
}

void ArrangeView::drawInspector(SDL_Renderer* r) {
    int y0 = kGridTop;
    int x0 = 0;
    int w = kInspectW;
    int h = bounds.h - kInfoH - y0;
    theme::metalPanel(r, { x0, y0, w, h }, theme::kPanelTop, theme::kPanelBottom);
    theme::vline(r, w - 1, y0, y0 + h - 1, {26, 26, 29, 255});

    theme::fillRect(r, x0, y0, w, 18, {66, 66, 71, 255});
    wtext(r, fSmall, "Track Inspector", x0 + 6, y0 + 3, theme::kTextLight);
    int cy = y0 + 24;
    theme::fillRoundRect(r, { x0 + 6, cy, w - 12, 20 }, 3, {24, 24, 26, 255});
    wtext(r, fSmall, proj->track.name, x0 + 10, cy + 3, theme::kTextLight);
    cy += 26;
    drawPopup(r, x0 + 6, cy, 84, "CH 1");
    drawPopup(r, x0 + 96, cy, 84, "Time Q: Off");
    cy += 28;
    drawPopup(r, x0 + 6, cy, 62, "Sound");
    drawPopup(r, x0 + 74, cy, 116, "Track Automation");
    cy += 28;
    drawPopup(r, x0 + 6, cy, 70, "Icon");
    drawPopup(r, x0 + 82, cy, 108, "No Track Color");
    cy += 28;

    wtext(r, fSmall, "VOL", x0 + 14, cy, theme::kTextMid);
    drawKnobAt(r, x0 + 26, cy + 16, 26, proj->track.volume);
    wtext(r, fSmall, "PAN", x0 + 74, cy, theme::kTextMid);
    drawKnobAt(r, x0 + 86, cy + 16, 26, (proj->track.pan + 1.0f) * 0.5f);
    cy += 36;

    theme::fillRect(r, x0, cy, w, 18, {66, 66, 71, 255});
    wtext(r, fSmall, "Region Inspector", x0 + 6, cy + 3, theme::kTextLight);
    cy += 24;
    if(proj->track.length() > 0) {
        std::string name = proj->track.fileName;
        if(name.empty()) name = "Sample";
        theme::fillRoundRect(r, { x0 + 6, cy, w - 12, 20 }, 3, {24, 24, 26, 255});
        wtext(r, fSmall, name, x0 + 10, cy + 3, theme::kTextLight);
        cy += 26;
        drawPopup(r, x0 + 6, cy, 84, "Q: Off");
        drawPopup(r, x0 + 96, cy, 94, "Transpose 0");
        cy += 28;
        drawPopup(r, x0 + 6, cy, 84, "Delay 0");
        drawPopup(r, x0 + 96, cy, 94, "Gain 0dB");
    } else {
        wtext(r, fSmall, "No Sample Loaded", x0 + 10, cy + 2, theme::kTextMid);
    }
}

void ArrangeView::drawRuler(SDL_Renderer* r) {
    SDL_Rect rc = { kGridX, kGridTop, bounds.w - kGridX - kScrollW, kRulerH };
    theme::gradRect(r, rc, theme::kRulerTop, theme::kRulerBottom);
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {24, 24, 26, 255});
    for(int b = 0; b < 64; ++b) {
        int x = kGridX + (int)(b * kPxPerBar);
        if(x >= rc.x + rc.w) break;
        theme::vline(r, x, rc.y + 4, rc.y + rc.h - 1, b % 4 == 0 ? theme::kGridMajor : theme::kGridBar);
        if(b % 4 == 0) {
            char num[16];
            snprintf(num, 16, "%d", b + 1);
            wtext(r, fSmall, num, x + 2, rc.y + 3, theme::kTextLight);
        }
    }
}

void ArrangeView::drawRealWaveform(SDL_Renderer* r, int x0, int y0, int w, int h) {
    if(proj->track.length() == 0) return;
    int mid = y0 + h / 2;
    float amp = (h - 4) * 0.5f;
    size_t len = proj->track.length();
    for(int c = 0; c < w; ++c) {
        size_t s = (size_t)((double)c / (double)w * (double)len);
        size_t e = (size_t)((double)(c + 1) / (double)w * (double)len);
        if(e <= s) e = s + 1;
        if(e > len) e = len;
        float mn = 1e30f, mx = -1e30f;
        for(size_t i = s; i < e; ++i) {
            float v = proj->track.left[i];
            if(v < mn) mn = v;
            if(v > mx) mx = v;
        }
        int yTop = mid - (int)(mx * amp);
        int yBot = mid - (int)(mn * amp);
        if(yBot - yTop < 1) yBot = yTop + 1;
        SDL_SetRenderDrawColor(r, 120, 180, 255, 255);
        SDL_RenderDrawLine(r, x0 + c, yTop, x0 + c, yBot);
    }
}

void ArrangeView::drawRegion(SDL_Renderer* r, int trackIdx, int rowY) {
    if(proj->track.length() == 0) return;
    double dur = proj->durationSec();
    double barLen = dur / proj->barLengthSec();
    if(barLen < 0.25) barLen = 0.25;
    int x0 = kGridX + (int)(1.0 * kPxPerBar);
    int x1 = kGridX + (int)((1.0 + barLen) * kPxPerBar);
    int gw = bounds.w - kGridX - kScrollW;
    if(x1 <= kGridX || x0 >= kGridX + gw) return;
    if(x0 < kGridX) x0 = kGridX;
    if(x1 > kGridX + gw) x1 = kGridX + gw;
    SDL_Rect rc = { x0, rowY + 2, x1 - x0, kTrackH - 4 };
    if(rc.w < 2) rc.w = 2;

    theme::gradRect(r, rc, theme::kRegionTop, theme::kRegionBottom);
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y, {200, 214, 255, 255});
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {20, 28, 66, 255});
    theme::vline(r, rc.x, rc.y, rc.y + rc.h - 1, {200, 214, 255, 255});
    theme::vline(r, rc.x + rc.w - 1, rc.y, rc.y + rc.h - 1, {20, 28, 66, 255});

    drawRealWaveform(r, rc.x + 2, rc.y + 3, rc.w - 4, rc.h - 6);

    std::string name = proj->track.fileName;
    if(name.empty()) name = "Audio 1";
    wtext(r, fSmall, name, rc.x + 5, rc.y + 3, {255, 255, 255, 255});

    if(trackIdx == 0) {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_Color hl = { 255, 210, 60, 160 };
        SDL_Rect hb = { rc.x - 1, rc.y - 1, rc.w + 2, rc.h + 2 };
        theme::drawRect(r, hb, hl);
        theme::fillRect(r, rc.x - 3, rc.y + rc.h / 2 - 5, 5, 10, {255, 210, 60, 255});
        theme::fillRect(r, rc.x + rc.w - 2, rc.y + rc.h / 2 - 5, 5, 10, {255, 210, 60, 255});
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    }
}

void ArrangeView::drawArrange(SDL_Renderer* r) {
    int gx = kGridX;
    int gy = kGridTop + kRulerH;
    int gw = bounds.w - kGridX - kScrollW;
    int gh = kTabTopY - gy;
    theme::fillRect(r, gx, gy, gw, gh, theme::kArrangeBg);

    for(int b = 0; b < 64 * 4; ++b) {
        double bx = b * kPxPerBar / 4.0;
        int x = gx + (int)bx;
        if(x >= gx + gw) break;
        theme::vline(r, x, gy, gy + gh, b % 4 == 0 ? theme::kGridBar : theme::kGridBeat);
        if(b % 16 == 0)
            theme::vline(r, x, gy, gy + gh, theme::kGridMajor);
    }
    for(int i = 0; i <= 1; ++i)
        theme::hline(r, gx, gx + gw - 1, gy + i * kTrackH, theme::kGridBeat);

    drawRuler(r);
    drawTrackHeaders(r);
    drawRegion(r, 0, gy);

    size_t pos = proj->engine.getPlayhead(&proj->track);
    double posBar = 1.0 + (double)pos / proj->samplesPerBar();
    int px = gx + (int)(posBar * kPxPerBar);
    if(px >= gx && px < gx + gw) {
        SDL_SetRenderDrawColor(r, 255, 60, 60, 255);
        SDL_RenderDrawLine(r, px, kGridTop, px, kTabTopY);
        theme::fillRect(r, px - 3, kGridTop, 7, 5, {255, 60, 60, 255});
    }

    ScrollBar vs(gx + gw, gy, kScrollW, gh, true, 1.0f);
    vs.draw(r);
    ScrollBar hs(gx, kTabTopY - 14, gw + kScrollW, 14, false, 0.6f);
    hs.draw(r);
}

void ArrangeView::drawTrackHeaders(SDL_Renderer* r) {
    int gy = kGridTop + kRulerH;
    bool sel = true;
    SDL_Rect rc = { kInspectW, gy, kHeaderW, kTrackH };
    theme::gradRect(r, rc, {74, 96, 150, 255}, {52, 70, 116, 255});
    theme::fillRect(r, rc.x, rc.y, 3, rc.h, {140, 190, 255, 255});
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {26, 26, 29, 255});

    SDL_Color stripe = { 60, 120, 200, 255 };
    theme::fillRect(r, rc.x + 4, rc.y + 4, 3, rc.h - 8, stripe);
    wtext(r, fSmall, proj->track.name, rc.x + 11, rc.y + 5, theme::kTextLight);

    SDL_Color sLed = proj->track.soloed ? theme::kLedYellow : (SDL_Color){70, 70, 74, 255};
    SDL_Color mLed = proj->track.muted ? theme::kLedGreen : (SDL_Color){70, 70, 74, 255};
    SDL_Color rLed = {70, 70, 74, 255};
    theme::fillRect(r, rc.x + rc.w - 50, rc.y + 3, 15, 13, sLed);
    theme::fillRect(r, rc.x + rc.w - 33, rc.y + 3, 15, 13, mLed);
    theme::fillRect(r, rc.x + rc.w - 16, rc.y + 3, 15, 13, rLed);
    wtext(r, fSmall, "S", rc.x + rc.w - 42, rc.y + 4, theme::kTextDark, true);
    wtext(r, fSmall, "M", rc.x + rc.w - 25, rc.y + 4, theme::kTextDark, true);
    wtext(r, fSmall, "R", rc.x + rc.w - 8, rc.y + 4, theme::kTextDark, true);
    SDL_Rect aut = { rc.x + 4, rc.y + rc.h - 15, rc.w - 8, 12 };
    theme::fillRoundRect(r, aut, 2, {40, 40, 43, 255});
    wtext(r, fSmall, "Auto \xE2\x96\xBE", aut.x + 3, aut.y + 1, theme::kTextLight);
}

void ArrangeView::drawBottom(SDL_Renderer* r) {
    int x0 = kInspectW;
    int w = bounds.w - kInspectW;
    const char* tabs[5] = { "Library", "Media", "Apple Loops", "Bin", "Movie" };
    int tw = w / 5;
    theme::gradRect(r, { x0, kTabTopY, w, kTabH }, theme::kBarTop, theme::kBarBottom);
    for(int i = 0; i < 5; ++i) {
        SDL_Rect rc = { x0 + i * tw, kTabTopY, tw, kTabH };
        theme::fillRoundRect(r, { rc.x + 2, rc.y + 2, tw - 4, kTabH - 2 }, 4,
                             (SDL_Color){50, 50, 54, 255});
        wtext(r, fSmall, tabs[i], rc.x + tw / 2, rc.y + 5, theme::kTextMid, true);
        if(i > 0) theme::vline(r, rc.x, rc.y + 3, rc.y + kTabH - 3, {26, 26, 29, 255});
    }
    SDL_Rect panel = { x0, kPanelY, w, bounds.h - kInfoH - kPanelY };
    theme::metalPanel(r, panel, {48, 48, 52, 255}, {38, 38, 41, 255});
}

void ArrangeView::drawInfoLine(SDL_Renderer* r) {
    SDL_Rect rc = { 0, bounds.h - kInfoH, bounds.w, kInfoH };
    theme::gradRect(r, rc, theme::kInfoBgTop, theme::kInfoBgBottom);
    theme::hline(r, 0, bounds.w - 1, rc.y, {26, 26, 29, 255});
    wtext(r, fSmall, "Lumi DAW", 8, rc.y + 4, theme::kTextMid);
    char right[128];
    snprintf(right, 128, "Tool: %s   Track: %s   Pos: %02d.%d.%d   BPM: %.0f   SampleRate: 44100Hz",
             toolName(selectedTool), proj->track.name.c_str(),
             proj->currentBar(), proj->currentBeat(), proj->currentTick(), proj->bpm);
    wtext(r, fSmall, right, bounds.w - 8, rc.y + 4, theme::kTextMid, false, true);
}
