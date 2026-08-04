#include "ArrangeView.h"
#include "ScrollBar.h"
#include "ListView.h"
#include <cmath>
#include <algorithm>
#include <cstdio>

namespace {
// ---- レイアウト定数 ----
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
const int kTabTopY = 710;          // 下部タブ開始
const int kPanelY = 736;           // パネル内容開始
const int kGridX = kInspectW + kHeaderW;
const double kPxPerBar = 58.0;
const double kTempo = 120.0;

bool in(const SDL_Rect& rc, int x, int y) {
    return x >= rc.x && x < rc.x + rc.w && y >= rc.y && y < rc.y + rc.h;
}
} // namespace

const char* ArrangeView::toolName(int t) {
    static const char* n[13] = {
        "Pointer", "Pencil", "Eraser", "Text", "Scissors", "Glue", "Solo",
        "Marquee", "Zoom", "Flex", "Crossfade", "Sample Edit", "Automation"
    };
    return n[t];
}

ArrangeView::ArrangeView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : View(w, h, s, m, l), selectedTrack(0), selectedTool(0), screenset(1),
      bottomTab(0), play(false), record(false), cycle(false), soloG(false),
      muteG(false), pauseOn(false), punchOn(false), midiOn(false),
      clickOn(true), playBar(0.0) {
    const char* names[12] = {
        "Audio 1", "Audio 2", "Acoustic Gt", "Bass", "Piano", "Strings",
        "Drum Kit", "Percussion", "Lead Synth", "FX Track", "Bus 1", "Master"
    };
    int kinds[12] = { 0,0,0, 1,1,1, 2,2, 1, 0, 4, 5 };
    for(int i = 0; i < 12; ++i) tracks.push_back(TrackInfo(names[i], kinds[i]));
    tracks[0].regions.push_back(Region(1, 5, "Intro", 0));
    tracks[1].regions.push_back(Region(4, 9, "Sample", 0));
    tracks[2].regions.push_back(Region(5, 9, "Guitar", 0));
    tracks[3].regions.push_back(Region(1, 10, "Bass Line", 1));
    tracks[4].regions.push_back(Region(4, 9, "Rhodes", 1));
    tracks[5].regions.push_back(Region(1, 16, "Pad", 1));
    tracks[6].regions.push_back(Region(2, 13, "Drums", 2));
    tracks[7].regions.push_back(Region(8, 9, "Shaker", 2));
    tracks[8].regions.push_back(Region(2, 5, "Lead", 1));
    tracks[9].regions.push_back(Region(10, 2, "Sfx", 0));
    tracks[6].r = true;
    tracks[0].s = true;
}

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
    case 0: // pointer(矢印)
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx + 2, cy - 5);
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx + 5, cy + 2);
        SDL_RenderDrawLine(r, cx - 4, cy + 4, cx - 1, cy - 4);
        break;
    case 1: // pencil
        SDL_RenderDrawLine(r, cx - 5, cy + 4, cx + 4, cy - 5);
        SDL_RenderDrawLine(r, cx + 1, cy - 4, cx + 4, cy - 5);
        break;
    case 2: // eraser(長方形)
        theme::drawRect(r, { cx - 5, cy - 4, 9, 8 }, c);
        SDL_RenderDrawLine(r, cx - 5, cy + 4, cx + 4, cy - 5);
        break;
    case 3: // text
        theme::text(r, fSmall, "T", cx, cy - 5, c, true);
        break;
    case 4: // scissors(2本の線)
        SDL_RenderDrawLine(r, cx - 5, cy - 5, cx + 4, cy + 4);
        SDL_RenderDrawLine(r, cx + 4, cy - 5, cx - 5, cy + 4);
        break;
    case 5: // glue
        theme::text(r, fSmall, "G", cx, cy - 5, c, true);
        break;
    case 6: // solo
        theme::text(r, fSmall, "S", cx, cy - 5, c, true);
        break;
    case 7: // marquee(点線矩形)
        for(int dx = 0; dx <= 10; dx += 3) {
            SDL_RenderDrawPoint(r, cx - 5 + dx, cy - 4);
            SDL_RenderDrawPoint(r, cx - 5 + dx, cy + 4);
        }
        for(int dy = 0; dy <= 8; dy += 3) {
            SDL_RenderDrawPoint(r, cx - 5, cy - 4 + dy);
            SDL_RenderDrawPoint(r, cx + 5, cy - 4 + dy);
        }
        break;
    case 8: // zoom(虫めがね)
        theme::drawCircle(r, cx - 2, cy - 2, 4, c);
        SDL_RenderDrawLine(r, cx + 1, cy + 1, cx + 5, cy + 5);
        break;
    case 9: // flex
        for(int x = -5; x <= 5; ++x)
            SDL_RenderDrawPoint(r, cx + x, cy - 4 + (x < 0 ? -x : x) / 2);
        break;
    case 10: // crossfade
        theme::text(r, fSmall, "X", cx, cy - 5, c, true);
        break;
    case 11: // sample edit(波形)
        for(int x = -5; x <= 5; ++x) {
            int yy = (int)(sin(x * 1.2) * 4);
            SDL_RenderDrawPoint(r, cx + x, cy + yy);
        }
        break;
    case 12: // automation
        theme::text(r, fSmall, "A", cx, cy - 5, c, true);
        break;
    }
}

void ArrangeView::buildHot() {
    hot.clear();
    // トランスポート
    struct T { int x, w, id; };
    T tr[12] = {
        { 868, 30, CID_REW }, { 900, 30, CID_FWD }, { 932, 30, CID_CYCLE },
        { 964, 30, CID_SOLO }, { 996, 30, CID_MUTE }, { 1032, 34, CID_STOP },
        { 1070, 46, CID_PLAY }, { 1120, 34, CID_REC }, { 1170, 28, CID_PAUSE },
        { 1202, 24, CID_PUNCH }, { 1228, 24, CID_MIDI }, { 1254, 24, CID_CLICK }
    };
    for(int i = 0; i < 12; ++i)
        hot.push_back({ { tr[i].x, 34, tr[i].w, 38 }, tr[i].id });
    // スクリーンセット 1..3(右側)
    for(int i = 0; i < 3; ++i)
        hot.push_back({ { 1016 + i * 26, 88, 24, 20 }, CID_SS1 + i });
    // ヘルプ
    hot.push_back({ { 1248, 88, 26, 20 }, CID_HELP });
    // ツール
    for(int i = 0; i < 13; ++i)
        hot.push_back({ { 8 + i * 27, 86, 24, 22 }, CID_TOOL0 + i });
    // トラックヘッダ(R/M/Sを先に判定、行選択は最後)
    for(int i = 0; i < 12; ++i) {
        int y = kGridTop + kRulerH + i * kTrackH;
        hot.push_back({ { kInspectW + kHeaderW - 50, y + 3, 15, 13 }, 2000 + i * 10 + 1 }); // S
        hot.push_back({ { kInspectW + kHeaderW - 33, y + 3, 15, 13 }, 2000 + i * 10 + 2 }); // M
        hot.push_back({ { kInspectW + kHeaderW - 16, y + 3, 15, 13 }, 2000 + i * 10 + 3 }); // R
        hot.push_back({ { kInspectW, y, kHeaderW, kTrackH }, 2000 + i * 10 });             // 行
    }
    // 下部タブ
    int tw = (bounds.w - kInspectW) / 5;
    for(int i = 0; i < 5; ++i)
        hot.push_back({ { kInspectW + i * tw, kTabTopY, tw, kTabH }, 3000 + i });
}

void ArrangeView::draw(SDL_Renderer* r) {
    // 背景
    theme::fillRect(r, 0, 0, bounds.w, bounds.h, {30, 30, 33, 255});
    buildHot();
    drawMenu(r);
    drawTransport(r);
    drawTools(r);
    drawInspector(r);
    drawArrange(r);
    drawBottom(r);
    drawInfoLine(r);
    // 再生位置アニメーション
    if(play) {
        playBar += (kTempo / 60.0 / 4.0) / 60.0;
        if(cycle) { if(playBar > 8.0) playBar -= 8.0; }
        if(playBar > 64.0) playBar = 0.0;
    }
}

bool ArrangeView::handleEvent(const SDL_Event& e) {
    if(e.type != SDL_MOUSEBUTTONDOWN || e.button.button != SDL_BUTTON_LEFT) return false;
    buildHot();
    for(size_t i = 0; i < hot.size(); ++i) {
        if(!in(hot[i].rc, e.button.x, e.button.y)) continue;
        int id = hot[i].id;
        if(id >= CID_REW && id <= CID_CLICK) {
            switch(id) {
            case CID_REW: playBar = 0.0; play = false; break;
            case CID_FWD: playBar += 0.25; if(playBar > 64.0) playBar = 64.0; break;
            case CID_CYCLE: cycle = !cycle; break;
            case CID_SOLO: soloG = !soloG; break;
            case CID_MUTE: muteG = !muteG; break;
            case CID_STOP: play = false; playBar = 0.0; break;
            case CID_PLAY: play = !play; break;
            case CID_REC: record = !record; break;
            case CID_PAUSE: pauseOn = !pauseOn; break;
            case CID_PUNCH: punchOn = !punchOn; break;
            case CID_MIDI: midiOn = !midiOn; break;
            case CID_CLICK: clickOn = !clickOn; break;
            }
            return true;
        }
        if(id >= CID_SS1 && id <= CID_SS1 + 2) { screenset = id - CID_SS1 + 1; return true; }
        if(id == CID_HELP) { return true; }
        if(id >= CID_TOOL0 && id < CID_TOOL0 + 13) { selectedTool = id - CID_TOOL0; return true; }
        if(id >= 2000 && id < 3000) {
            int ti = (id - 2000) / 10;
            int sub = (id - 2000) % 10;
            if(ti >= 0 && ti < 12) {
                if(sub == 1) tracks[ti].s = !tracks[ti].s;
                else if(sub == 2) tracks[ti].m = !tracks[ti].m;
                else if(sub == 3) tracks[ti].r = !tracks[ti].r;
                else selectedTrack = ti;
            }
            return true;
        }
        if(id >= 3000 && id < 3000 + 5) { bottomTab = id - 3000; return true; }
        return true;
    }
    // ルーラー/アレンジ領域クリック → 再生位置
    if(e.button.x > kGridX - 1 && e.button.x < bounds.w - kScrollW &&
       e.button.y > kGridTop && e.button.y < kTabTopY) {
        double bar = (e.button.x - kGridX) / kPxPerBar;
        if(bar < 0) bar = 0;
        playBar = bar;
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

    // ---- LCD群 ----
    struct L { int x, w; const char* lbl; std::string val; SDL_Color c; };
    char posv[32], timev[32], tempv[16];
    int barN = (int)playBar + 1;
    double frac = playBar - (int)playBar;
    int beatN = (int)(frac * 4.0) + 1;
    snprintf(posv, 32, "%02d.%d.%d", barN, beatN, 1);
    int secs = (int)(playBar * 4.0 * (60.0 / kTempo));
    snprintf(timev, 32, "%d:%02d:%02d", secs / 60, secs % 60, 0);
    snprintf(tempv, 16, "%.0f", kTempo);
    L lcds[3] = {
        { 12, 172, "POS", posv, record ? theme::kLcdRed : theme::kLcdText },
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
    // 拍子/調/移調ポップアップ
    drawPopup(r, 398, 36, 44, "4/4");
    drawPopup(r, 448, 36, 58, "C Maj");
    drawPopup(r, 512, 36, 50, "+0");
    // マスターボリューム/パン
    wtext(r, fSmall, "VOL", 584, 28, theme::kTextMid);
    drawKnobAt(r, 592, 46, 26, 0.85f);
    SDL_Rect volLcd = { 612, 38, 36, 16 };
    theme::lcdFrame(r, volLcd);
    wtext(r, fSmall, "0.0", volLcd.x + volLcd.w - 3, volLcd.y + 2, theme::kLcdText, false, true);
    wtext(r, fSmall, "PAN", 668, 28, theme::kTextMid);
    drawKnobAt(r, 676, 46, 26, 0.5f);
    SDL_Rect panLcd = { 696, 38, 36, 16 };
    theme::lcdFrame(r, panLcd);
    wtext(r, fSmall, "0.0", panLcd.x + panLcd.w - 3, panLcd.y + 2, theme::kLcdText, false, true);
    // LCDモードポップアップ
    drawPopup(r, 748, 36, 86, "LCD Mode");

    // ---- トランスポートボタン ----
    struct B { int x, w; const char* t; bool on; SDL_Color led; bool round; };
    SDL_Color none = {0,0,0,0};
    B bt[12] = {
        { 868, 30, "\xE2\x97\x80\xE2\x97\x80", false, none, false },
        { 900, 30, "\xE2\x96\xB6\xE2\x96\xB6", false, none, false },
        { 932, 30, "CYCL", cycle, theme::kLedYellow, false },
        { 964, 30, "SOLO", soloG, theme::kLedYellow, false },
        { 996, 30, "MUTE", muteG, theme::kLedGreen, false },
        { 1032, 34, "\xE2\x96\xA0", play, theme::kLedYellow, true },
        { 1070, 46, "\xE2\x96\xB6", play, theme::kLedGreen, true },
        { 1120, 34, "\xE2\x97\x8F", record, theme::kLedRed, true },
        { 1170, 28, "||", pauseOn, theme::kLedBlue, false },
        { 1202, 24, "P", punchOn, theme::kLedBlue, false },
        { 1228, 24, "MI", midiOn, theme::kLedGreen, false },
        { 1254, 24, "M", clickOn, theme::kLedGreen, false }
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
    // ボタン間の区切り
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
    // スクリーンセット
    wtext(r, fSmall, "Screenset", 960, 90, theme::kTextMid);
    for(int i = 0; i < 3; ++i) {
        SDL_Rect rc = { 1016 + i * 26, 88, 24, 20 };
        bool sel = (screenset == i + 1);
        theme::fillRoundRect(r, rc, 3, sel ? (SDL_Color){88, 108, 168, 255}
                                          : (SDL_Color){50, 50, 54, 255});
        char b[4];
        snprintf(b, 4, "%d", i + 1);
        wtext(r, fSmall, b, rc.x + rc.w / 2, rc.y + 3, theme::kTextLight, true);
    }
    // ヘルプ
    SDL_Rect help = { 1248, 88, 26, 20 };
    theme::fillRoundRect(r, help, 3, {50, 50, 54, 255});
    wtext(r, fSmall, "?", help.x + help.w / 2, help.y + 3, theme::kTextLight, true);
    // 中央: 説明
    wtext(r, fSmall, "Tools (Click to select)", 380, 90, theme::kTextMid);
}

void ArrangeView::drawInspector(SDL_Renderer* r) {
    int y0 = kGridTop;
    int x0 = 0;
    int w = kInspectW;
    int h = bounds.h - kInfoH - y0;
    theme::metalPanel(r, { x0, y0, w, h }, theme::kPanelTop, theme::kPanelBottom);
    theme::vline(r, w - 1, y0, y0 + h - 1, {26, 26, 29, 255});

    const TrackInfo& tr = tracks[selectedTrack];

    // TRACK INSPECTOR
    theme::fillRect(r, x0, y0, w, 18, {66, 66, 71, 255});
    wtext(r, fSmall, "Track Inspector", x0 + 6, y0 + 3, theme::kTextLight);
    // トラック名
    int cy = y0 + 24;
    theme::fillRoundRect(r, { x0 + 6, cy, w - 12, 20 }, 3, {24, 24, 26, 255});
    wtext(r, fSmall, tr.name, x0 + 10, cy + 3, theme::kTextLight);
    cy += 26;
    drawPopup(r, x0 + 6, cy, 44, "CH 1");
    drawPopup(r, x0 + 56, cy, 44, "Port");
    drawPopup(r, x0 + 106, cy, 84, "Time Q: Off");
    cy += 28;
    drawPopup(r, x0 + 6, cy, 44, "Q");
    drawPopup(r, x0 + 56, cy, 66, "Delay 0");
    drawPopup(r, x0 + 128, cy, 62, "Vel Off");
    cy += 28;
    drawPopup(r, x0 + 6, cy, 62, "Sound");
    drawPopup(r, x0 + 74, cy, 116, "Track Automation");
    cy += 28;
    drawPopup(r, x0 + 6, cy, 70, "Icon");
    drawPopup(r, x0 + 82, cy, 108, "No Track Color");
    cy += 28;

    // ボリューム/パン
    wtext(r, fSmall, "VOL", x0 + 14, cy, theme::kTextMid);
    drawKnobAt(r, x0 + 26, cy + 16, 26, tr.vol);
    wtext(r, fSmall, "PAN", x0 + 74, cy, theme::kTextMid);
    drawKnobAt(r, x0 + 86, cy + 16, 26, (tr.pan + 1.0f) * 0.5f);
    cy += 36;

    // REGION INSPECTOR
    theme::fillRect(r, x0, cy, w, 18, {66, 66, 71, 255});
    wtext(r, fSmall, "Region Inspector", x0 + 6, cy + 3, theme::kTextLight);
    cy += 24;
    if(!tr.regions.empty()) {
        const Region& rg = tr.regions[0];
        theme::fillRoundRect(r, { x0 + 6, cy, w - 12, 20 }, 3, {24, 24, 26, 255});
        wtext(r, fSmall, rg.name, x0 + 10, cy + 3, theme::kTextLight);
        cy += 26;
        drawPopup(r, x0 + 6, cy, 84, "Q: Off");
        drawPopup(r, x0 + 96, cy, 94, "Transpose 0");
        cy += 28;
        drawPopup(r, x0 + 6, cy, 84, "Delay 0");
        drawPopup(r, x0 + 96, cy, 94, "Gain 0dB");
        cy += 28;
        drawPopup(r, x0 + 6, cy, 84, "Fade In 0");
        drawPopup(r, x0 + 96, cy, 94, "Fade Out 0");
    } else {
        wtext(r, fSmall, "No Region selected", x0 + 10, cy + 2, theme::kTextMid);
        cy += 26;
    }
    // ノートパッド風の余白
    cy += 14;
    theme::fillRect(r, x0 + 6, cy, w - 12, 12, {34, 34, 37, 255});
    wtext(r, fSmall, "Notepad: --", x0 + 10, cy + 2, theme::kTextMid);
}

void ArrangeView::drawRuler(SDL_Renderer* r) {
    SDL_Rect rc = { kGridX, kGridTop, bounds.w - kGridX - kScrollW, kRulerH };
    theme::gradRect(r, rc, theme::kRulerTop, theme::kRulerBottom);
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {24, 24, 26, 255});
    // バー番号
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

void ArrangeView::drawArrange(SDL_Renderer* r) {
    // グリッド背景
    int gx = kGridX;
    int gy = kGridTop + kRulerH;
    int gw = bounds.w - kGridX - kScrollW;
    int gh = kTabTopY - gy;
    theme::fillRect(r, gx, gy, gw, gh, theme::kArrangeBg);

    // 縦グリッド(拍/小節/4小節)
    for(int b = 0; b < 64 * 4; ++b) {
        double bx = b * kPxPerBar / 4.0;
        int x = gx + (int)bx;
        if(x >= gx + gw) break;
        theme::vline(r, x, gy, gy + gh, b % 4 == 0 ? theme::kGridBar : theme::kGridBeat);
        if(b % 16 == 0)
            theme::vline(r, x, gy, gy + gh, theme::kGridMajor);
    }
    // 横線(トラック境界)
    for(int i = 0; i <= 12; ++i)
        theme::hline(r, gx, gx + gw - 1, gy + i * kTrackH, theme::kGridBeat);

    drawRuler(r);

    // トラックヘッダ
    drawTrackHeaders(r);

    // リージョン
    for(size_t i = 0; i < tracks.size(); ++i) {
        int rowY = gy + (int)i * kTrackH;
        for(size_t j = 0; j < tracks[i].regions.size(); ++j)
            drawRegion(r, tracks[i].regions[j], (int)i, rowY);
    }

    // 再生位置
    int px = gx + (int)(playBar * kPxPerBar);
    if(px >= gx && px < gx + gw) {
        SDL_SetRenderDrawColor(r, 255, 60, 60, 255);
        SDL_RenderDrawLine(r, px, kGridTop, px, kTabTopY);
        theme::fillRect(r, px - 3, kGridTop, 7, 5, {255, 60, 60, 255});
    }

    // 縦スクロールバー
    ScrollBar vs(gx + gw, gy, kScrollW, gh, true, 1.0f);
    vs.draw(r);
    // 横スクロールバー
    ScrollBar hs(gx, kTabTopY - 14, gw + kScrollW, 14, false, 0.6f);
    hs.draw(r);
}

void ArrangeView::drawTrackHeaders(SDL_Renderer* r) {
    int gy = kGridTop + kRulerH;
    for(int i = 0; i < 12; ++i) {
        int y = gy + i * kTrackH;
        bool sel = (i == selectedTrack);
        SDL_Rect rc = { kInspectW, y, kHeaderW, kTrackH };
        if(sel) {
            theme::gradRect(r, rc, {74, 96, 150, 255}, {52, 70, 116, 255});
            theme::fillRect(r, rc.x, rc.y, 3, rc.h, {140, 190, 255, 255});
        } else {
            theme::gradRect(r, rc, theme::kTrackHeaderTop, theme::kTrackHeaderBottom);
        }
        theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {26, 26, 29, 255});
        const TrackInfo& tr = tracks[i];
        // 色ストライプ
        SDL_Color stripe = { 60, 120, 200, 255 };
        if(tr.kind == 1) stripe = { 200, 150, 60, 255 };
        if(tr.kind == 2) stripe = { 200, 90, 60, 255 };
        if(tr.kind == 4) stripe = { 90, 160, 90, 255 };
        if(tr.kind == 5) stripe = { 160, 60, 160, 255 };
        theme::fillRect(r, rc.x + 4, rc.y + 4, 3, rc.h - 8, stripe);
        // 名前
        wtext(r, fSmall, tr.name, rc.x + 11, rc.y + 5,
              sel ? theme::kTextLight : theme::kTextMid);
        // R M S
        SDL_Color sLed = tr.s ? theme::kLedYellow : (SDL_Color){70, 70, 74, 255};
        SDL_Color mLed = tr.m ? theme::kLedGreen : (SDL_Color){70, 70, 74, 255};
        SDL_Color rLed = tr.r ? theme::kLedRed : (SDL_Color){70, 70, 74, 255};
        theme::fillRect(r, rc.x + rc.w - 50, rc.y + 3, 15, 13, sLed);
        theme::fillRect(r, rc.x + rc.w - 33, rc.y + 3, 15, 13, mLed);
        theme::fillRect(r, rc.x + rc.w - 16, rc.y + 3, 15, 13, rLed);
        wtext(r, fSmall, "S", rc.x + rc.w - 42, rc.y + 4, theme::kTextDark, true);
        wtext(r, fSmall, "M", rc.x + rc.w - 25, rc.y + 4, theme::kTextDark, true);
        wtext(r, fSmall, "R", rc.x + rc.w - 8, rc.y + 4, theme::kTextDark, true);
        // 下段: 自動化ポップアップ + アイコン
        SDL_Rect aut = { rc.x + 4, rc.y + rc.h - 15, rc.w - 8, 12 };
        theme::fillRoundRect(r, aut, 2, {40, 40, 43, 255});
        wtext(r, fSmall, "Auto \xE2\x96\xBE", aut.x + 3, aut.y + 1,
              sel ? theme::kTextLight : theme::kTextMid);
    }
}

void ArrangeView::drawWaveformIn(SDL_Renderer* r, int x, int y, int w, int h,
                                 unsigned seed) {
    int mid = y + h / 2;
    double amp = (h - 6) * 0.5;
    SDL_SetRenderDrawColor(r, 235, 245, 255, 200);
    for(int c = 0; c < w; ++c) {
        double t = (c + seed) * 0.35 + seed * 0.17;
        double v = 0.55 * sin(t) + 0.30 * sin(t * 2.3 + seed) + 0.15 * sin(t * 0.7);
        int vy = mid - (int)(v * amp);
        SDL_RenderDrawLine(r, x + c, mid, x + c, vy);
    }
}

void ArrangeView::drawRegion(SDL_Renderer* r, const Region& rg, int trackIdx, int rowY) {
    int x0 = kGridX + (int)(rg.barStart * kPxPerBar);
    int x1 = kGridX + (int)((rg.barStart + rg.barLen) * kPxPerBar);
    int gw = bounds.w - kGridX - kScrollW;
    if(x1 <= kGridX || x0 >= kGridX + gw) return;
    if(x0 < kGridX) x0 = kGridX;
    if(x1 > kGridX + gw) x1 = kGridX + gw;
    SDL_Rect rc = { x0, rowY + 2, x1 - x0, kTrackH - 4 };
    if(rc.w < 2) rc.w = 2;

    SDL_Color top, bot;
    if(rg.kind == 0)      { top = theme::kRegionTop;    bot = theme::kRegionBottom; }
    else if(rg.kind == 1) { top = theme::kMidiRegionTop; bot = theme::kMidiRegionBottom; }
    else                  { top = {216, 138, 60, 255};  bot = {150, 92, 30, 255}; }

    theme::gradRect(r, rc, top, bot);
    // エッジ
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y, {200, 214, 255, 255});
    theme::hline(r, rc.x, rc.x + rc.w - 1, rc.y + rc.h - 1, {20, 28, 66, 255});
    theme::vline(r, rc.x, rc.y, rc.y + rc.h - 1, {200, 214, 255, 255});
    theme::vline(r, rc.x + rc.w - 1, rc.y, rc.y + rc.h - 1, {20, 28, 66, 255});

    if(rg.kind == 0) {
        drawWaveformIn(r, rc.x + 2, rc.y + 3, rc.w - 4, rc.h - 6, rg.barStart * 37 + trackIdx * 7);
    } else if(rg.kind == 1) {
        // MIDIノート風
        SDL_SetRenderDrawColor(r, 210, 245, 225, 255);
        for(int n = 0; n < (rc.w - 4) / 9; ++n) {
            int nx = rc.x + 4 + n * 9;
            int nh = 5 + ((n * 13 + trackIdx * 3) % 7);
            int ny = rc.y + rc.h - 6 - nh - ((n * 7 + trackIdx * 5) % 9);
            SDL_Rect note = { nx, ny, 6, nh };
            SDL_RenderFillRect(r, &note);
        }
    } else {
        // ドラムパターン
        SDL_SetRenderDrawColor(r, 255, 220, 140, 255);
        for(int n = 0; n < (rc.w - 4) / 8; ++n) {
            int nx = rc.x + 4 + n * 8;
            int nh = 4 + ((n * 11) % 10);
            SDL_Rect note = { nx, rc.y + rc.h - 8 - nh, 5, nh };
            SDL_RenderFillRect(r, &note);
        }
    }

    // 名前ラベル
    wtext(r, fSmall, rg.name, rc.x + 5, rc.y + 3, {255, 255, 255, 255});

    // 選択ハイライト
    if(trackIdx == selectedTrack) {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_Color hl = { 255, 210, 60, 160 };
        SDL_Rect hb = { rc.x - 1, rc.y - 1, rc.w + 2, rc.h + 2 };
        theme::drawRect(r, hb, hl);
        // ハンドル
        theme::fillRect(r, rc.x - 3, rc.y + rc.h / 2 - 5, 5, 10, {255, 210, 60, 255});
        theme::fillRect(r, rc.x + rc.w - 2, rc.y + rc.h / 2 - 5, 5, 10, {255, 210, 60, 255});
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    }
}

void ArrangeView::drawBottom(SDL_Renderer* r) {
    int x0 = kInspectW;
    int w = bounds.w - kInspectW;
    // タブバー
    const char* tabs[5] = { "Library", "Media", "Apple Loops", "Bin", "Movie" };
    int tw = w / 5;
    theme::gradRect(r, { x0, kTabTopY, w, kTabH }, theme::kBarTop, theme::kBarBottom);
    for(int i = 0; i < 5; ++i) {
        SDL_Rect rc = { x0 + i * tw, kTabTopY, tw, kTabH };
        bool sel = (i == bottomTab);
        theme::fillRoundRect(r, { rc.x + 2, rc.y + 2, tw - 4, kTabH - 2 }, 4,
                             sel ? (SDL_Color){96, 96, 102, 255} : (SDL_Color){50, 50, 54, 255});
        wtext(r, fSmall, tabs[i], rc.x + tw / 2, rc.y + 5,
              sel ? theme::kTextLight : theme::kTextMid, true);
        if(i > 0) theme::vline(r, rc.x, rc.y + 3, rc.y + kTabH - 3, {26, 26, 29, 255});
    }
    // パネル内容
    SDL_Rect panel = { x0, kPanelY, w, bounds.h - kInfoH - kPanelY };
    theme::metalPanel(r, panel, {48, 48, 52, 255}, {38, 38, 41, 255});

    ListView lv(x0 + 4, kPanelY + 4, w - 8, panel.h - 8, fSmall, true);
    if(bottomTab == 0) {
        // Library: カテゴリ+パッチ
        lv.items.clear();
        lv.headline = false;
        static const char* cats[7] = { "Filter", "Distortion", "Delay", "Reverb",
                                       "Echo", "Modulation", "Compressor" };
        for(int i = 0; i < 7; ++i) {
            char buf[64];
            snprintf(buf, 64, "\xE2\x96\xB8 %s", cats[i]);
            SDL_Color led = { 0,0,0,0 };
            if(i == 0) led = theme::kLedBlue;
            lv.items.push_back(ListView::Item(buf, "", led));
        }
        lv.selected = 0;
        lv.draw(r);
        // 右側パッチリスト
        static const char* patches[8] = { "01 Analog Clean", "02 Analog Smooth",
            "03 Vocal A2", "04 All-Pass", "05 Resonant BP", "06 Band Reject",
            "07 High Pass", "08 Sub Filter" };
        int px = x0 + 260;
        int pw = w - 264;
        theme::fillRect(r, px, kPanelY + 4, pw, panel.h - 8, {44, 44, 48, 255});
        wtext(r, fSmall, "Filter Patches", px + 6, kPanelY + 6, theme::kTextMid);
        for(int i = 0; i < 8; ++i) {
            int y = kPanelY + 24 + i * 18;
            if(i == 0) theme::fillRect(r, px + 1, y, pw - 2, 16, {86, 122, 178, 255});
            wtext(r, fSmall, patches[i], px + 8, y + 2,
                  i == 0 ? theme::kTextLight : theme::kTextMid);
        }
    } else if(bottomTab == 1) {
        // Media: Audio Bin
        lv.headline = true;
        lv.items.clear();
        lv.items.push_back(ListView::Item("af01.wav", "0.8 MB"));
        lv.items.push_back(ListView::Item("af02_break.wav", "1.2 MB"));
        lv.items.push_back(ListView::Item("bass_loop.aif", "0.4 MB"));
        lv.items.push_back(ListView::Item("pad_verb.aif", "2.1 MB"));
        lv.items.push_back(ListView::Item("drums_88.aif", "3.4 MB"));
        lv.items.push_back(ListView::Item("vox_take01.wav", "1.0 MB"));
        lv.items.push_back(ListView::Item("vox_take02.wav", "1.0 MB"));
        lv.draw(r);
    } else if(bottomTab == 2) {
        // Apple Loops
        lv.headline = false;
        lv.items.clear();
        lv.items.push_back(ListView::Item("Funky Drummer 01", "", theme::kLedBlue));
        lv.items.push_back(ListView::Item("Deep House Bass 03", "", theme::kLedBlue));
        lv.items.push_back(ListView::Item("Acoustic Pop Guit 07", "", theme::kLedBlue));
        lv.items.push_back(ListView::Item("Analog Pad 12", "", theme::kLedBlue));
        lv.items.push_back(ListView::Item("Shaker Loop 04", "", theme::kLedBlue));
        lv.items.push_back(ListView::Item("Sweep FX 09", "", theme::kLedBlue));
        lv.draw(r);
    } else if(bottomTab == 3) {
        // Bin(プロジェクトファイル)
        lv.headline = true;
        lv.items.clear();
        lv.items.push_back(ListView::Item("Lumi Song.logic", "Project"));
        lv.items.push_back(ListView::Item("Mixdown.aif", "Bounce"));
        lv.items.push_back(ListView::Item("Backup Song.logic", "Backup"));
        lv.draw(r);
    } else {
        // Movie
        wtext(r, fSmall, "QuickTime Movie:", x0 + 10, kPanelY + 8, theme::kTextMid);
        theme::fillRoundRect(r, { x0 + 140, kPanelY + 4, 260, 150 }, 4, {20, 20, 22, 255});
        wtext(r, fSmall, "No movie loaded", x0 + 140 + 130, kPanelY + 80, theme::kTextMid, true);
    }
}

void ArrangeView::drawInfoLine(SDL_Renderer* r) {
    SDL_Rect rc = { 0, bounds.h - kInfoH, bounds.w, kInfoH };
    theme::gradRect(r, rc, theme::kInfoBgTop, theme::kInfoBgBottom);
    theme::hline(r, 0, bounds.w - 1, rc.y, {26, 26, 29, 255});
    wtext(r, fSmall, "Lumi - Logic Pro 9 style UI (visual only)", 8, rc.y + 4, theme::kTextMid);
    char right[128];
    snprintf(right, 128, "Tool: %s   Track: %s   Pos: %d.1.1.1   SampleRate 44100Hz",
             toolName(selectedTool), tracks[selectedTrack].name.c_str(),
             (int)playBar + 1);
    wtext(r, fSmall, right, bounds.w - 8, rc.y + 4, theme::kTextMid, false, true);
}
