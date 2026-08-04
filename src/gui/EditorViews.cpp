#include "EditorViews.h"
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
const int kMenuH = 26;
const int kToolY = 26;
const int kToolH = 42;
const int kInfoH = 20;
const int kContentY = 68;

bool in(const SDL_Rect& rc, int x, int y) {
    return x >= rc.x && x < rc.x + rc.w && y >= rc.y && y < rc.y + rc.h;
}
} // namespace

EditorView::EditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l,
                       const char* t)
    : View(w, h, s, m, l), title(t), play(false), rec(false), playBar(0.0) {}

void EditorView::drawToolbar(SDL_Renderer* r, const char* popups[], int count) {
    SDL_Rect bar = { 0, kToolY, bounds.w, kToolH };
    theme::metalPanel(r, bar, theme::kBarTop, theme::kBarBottom);
    theme::hline(r, 0, bounds.w - 1, kToolY + kToolH - 1, {26, 26, 29, 255});
    wtext(r, fMid, title, 12, kToolY + 12, theme::kTextLight);
    int x = 130;
    for(int i = 0; i < count; ++i) {
        drawPopup(r, x, kToolY + 11, 100, popups[i]);
        x += 108;
    }
    // ミニトランスポート
    SDL_Rect lcd = { bounds.w - 210, kToolY + 11, 56, 20 };
    theme::lcdFrame(r, lcd);
    wtext(r, fSmall, "120", lcd.x + lcd.w - 4, lcd.y + 4, theme::kLcdAmber, false, true);
    const char* g[3] = { "\xE2\x96\xA0", "\xE2\x96\xB6", "\xE2\x97\x8F" };
    for(int i = 0; i < 3; ++i) {
        SDL_Rect b = { bounds.w - 148 + i * 44, kToolY + 11, i == 1 ? 40 : 30, 20 };
        theme::fillRoundRect(r, b, 4, {36, 36, 40, 255});
        theme::hline(r, b.x + 1, b.x + b.w - 2, b.y, {120, 120, 126, 255});
        wtext(r, fSmall, g[i], b.x + b.w / 2, b.y + 3, theme::kTextLight, true);
    }
}

void EditorView::draw(SDL_Renderer* r) {
    theme::fillRect(r, 0, 0, bounds.w, bounds.h, {30, 30, 33, 255});
    static const char* items[] = { "Lumi", "File", "Edit", "Options", "Audio",
                                   "MIDI", "Window", "Help" };
    drawMenuBar(r, items, 8);
    drawContent(r);
    SDL_Rect rc = { 0, bounds.h - kInfoH, bounds.w, kInfoH };
    theme::gradRect(r, rc, theme::kInfoBgTop, theme::kInfoBgBottom);
    theme::hline(r, 0, bounds.w - 1, rc.y, {26, 26, 29, 255});
    wtext(r, fSmall, "Lumi - Logic Pro 9 style UI (visual only)", 8, rc.y + 4, theme::kTextMid);
}

bool EditorView::handleEvent(const SDL_Event& e) {
    if(e.type != SDL_MOUSEBUTTONDOWN || e.button.button != SDL_BUTTON_LEFT) return false;
    // ミニトランスポート
    SDL_Rect playB = { bounds.w - 108, kToolY + 11, 40, 20 };
    SDL_Rect recB = { bounds.w - 64, kToolY + 11, 30, 20 };
    if(in(playB, e.button.x, e.button.y)) { play = !play; return true; }
    if(in(recB, e.button.x, e.button.y)) { rec = !rec; return true; }
    return false;
}

void EditorView::drawTable(SDL_Renderer* r, const char* header[], int hCount,
                           const char** rows, int rowCount, int colCount) {
    int colW = (bounds.w - 16) / colCount;
    int rowH = 17;
    int y = kContentY;
    theme::gradRect(r, { 0, y, bounds.w, 20 }, {86, 86, 92, 255}, {62, 62, 66, 255});
    for(int c = 0; c < hCount; ++c)
        wtext(r, fSmall, header[c], 8 + c * colW, y + 3, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 19, {26, 26, 29, 255});
    y += 20;
    for(int row = 0; row < rowCount; ++row) {
        if(y + rowH > bounds.h - kInfoH) break;
        if(row % 2 == 1) theme::fillRect(r, 0, y, bounds.w, rowH, {38, 38, 42, 255});
        else theme::fillRect(r, 0, y, bounds.w, rowH, {44, 44, 48, 255});
        if(row == 0) theme::fillRect(r, 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        for(int c = 0; c < colCount; ++c) {
            wtext(r, fSmall, rows[row * colCount + c], 8 + c * colW, y + 2,
                  row == 0 ? theme::kTextLight : theme::kTextMid);
        }
        theme::hline(r, 0, bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
}

void EditorView::drawStaff(SDL_Renderer* r, int x, int y, int w, int bars) {
    theme::fillRect(r, x, y, w, 120, {214, 212, 200, 255});
    SDL_Color line = {40, 40, 42, 255};
    for(int i = 0; i < 5; ++i)
        theme::hline(r, x, x + w - 1, y + 20 + i * 12, line);
    // 小節線
    int bw = (w - 20) / bars;
    for(int i = 0; i <= bars; ++i)
        theme::vline(r, x + 20 + i * bw, y + 16, y + 68, line);
    // 小節番号
    for(int i = 0; i < bars; ++i) {
        char num[8];
        snprintf(num, 8, "%d", i + 1);
        wtext(r, fSmall, num, x + 20 + i * bw + bw / 2, y + 76, {40, 40, 42, 255}, true);
    }
}

void EditorView::drawTrebleClef(SDL_Renderer* r, int cx, int cy, int h) {
    // スタイライズしたト音記号(螺旋+縦線+点)
    SDL_Color c = {20, 20, 24, 255};
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    for(double t = 0; t < 2.6 * 3.14159265; t += 0.12) {
        double rad = 1.5 + t * 0.55;
        int px = cx + (int)(rad * cos(t));
        int py = cy - (int)(rad * sin(t) * 1.1) - (int)(h * 0.05);
        SDL_RenderDrawPoint(r, px, py);
        SDL_RenderDrawPoint(r, px + 1, py);
    }
    SDL_RenderDrawLine(r, cx - 1, cy - (int)(h * 0.4), cx - 1, cy + (int)(h * 0.5));
    SDL_RenderDrawLine(r, cx, cy - (int)(h * 0.4), cx, cy + (int)(h * 0.5));
    theme::fillCircle(r, cx - 1, cy + (int)(h * 0.55), 2, c);
    theme::fillCircle(r, cx - 1, cy + (int)(h * 0.62), 2, c);
    // 上端のカール
    theme::drawCircle(r, cx - 2, cy - (int)(h * 0.4), 4, c);
}

void EditorView::drawNote(SDL_Renderer* r, int x, int y, bool filled) {
    SDL_Color c = {20, 20, 24, 255};
    if(filled) theme::fillCircle(r, x, y, 3, c);
    else theme::drawCircle(r, x, y, 3, c);
    theme::vline(r, x + 4, y - 3, y - 14, c);
}

// ---------------- Piano Roll ----------------
PianoRollView::PianoRollView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Piano Roll") {}

void PianoRollView::drawContent(SDL_Renderer* r) {
    const char* p[5] = { "1/16", "Velocity", "1/16", "0", "CH 1" };
    drawToolbar(r, p, 5);

    int kbW = 48;
    int x0 = kbW;
    int y0 = kContentY;
    int gw = bounds.w - kbW;
    int gh = bounds.h - kInfoH - y0;
    // キーボード
    theme::fillRect(r, 0, y0, kbW, gh, {44, 44, 48, 255});
    const int rowH = 14;
    int rows = gh / rowH;
    for(int i = 0; i < rows; ++i) {
        int pitch = (i / 7) * 12 + (i % 7 == 0 ? 0 : (i % 7 == 1 ? 2 : (i % 7 == 2 ? 4 :
                    (i % 7 == 3 ? 5 : (i % 7 == 4 ? 7 : (i % 7 == 5 ? 9 : 11))))));
        int y = y0 + i * rowH;
        bool black = (i % 7 == 1 || i % 7 == 2 || i % 7 == 4 || i % 7 == 5 || i % 7 == 6);
        theme::fillRect(r, 0, y, kbW, rowH - 1,
                        black ? (SDL_Color){30, 30, 32, 255} : (SDL_Color){60, 60, 64, 255});
        if(pitch % 12 == 0) theme::hline(r, 0, kbW - 1, y, theme::kGridMajor);
        if(!black) {
            char nm[4];
            snprintf(nm, 4, "%s%d", (i % 7 == 0 ? "C" : (i % 7 == 3 ? "F" : "")), 4);
            wtext(r, fSmall, nm, 4, y + 2, theme::kTextMid);
        }
    }
    // グリッド
    theme::fillRect(r, x0, y0, gw, gh, theme::kArrangeBg);
    for(int b = 0; b < 32; ++b) {
        int x = x0 + b * 34;
        if(x >= bounds.w) break;
        theme::vline(r, x, y0, y0 + gh - 1, b % 4 == 0 ? theme::kGridBar : theme::kGridBeat);
    }
    // C行を目立たせる
    for(int i = 0; i < rows; i += 7) {
        int y = y0 + i * rowH;
        theme::hline(r, x0, bounds.w - 1, y, {70, 90, 120, 255});
    }
    // ノート(グリーン)
    static const int notes[6][3] = { { 1, 5, 4 }, { 2, 8, 3 }, { 3, 12, 5 },
                                     { 4, 6, 4 }, { 5, 10, 4 }, { 6, 4, 6 } };
    for(int i = 0; i < 6; ++i) {
        int bx = x0 + notes[i][0] * 34;
        int by = y0 + notes[i][1] * rowH;
        SDL_Rect rc = { bx + 1, by, notes[i][2] * 34 - 2, rowH - 2 };
        theme::fillRect(r, rc, {86, 200, 110, 255});
        theme::fillRect(r, rc.x, rc.y, rc.w, 2, {160, 240, 180, 255});
    }
}

// ---------------- Score ----------------
ScoreView::ScoreView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Score") {}

void ScoreView::drawContent(SDL_Renderer* r) {
    const char* p[3] = { "Note Size", "Page View", "1/16" };
    drawToolbar(r, p, 3);
    int x = 20, y = 120;
    drawStaff(r, x, y, bounds.w - 40, 4);
    drawTrebleClef(r, x + 24, y + 40, 56);
    // 拍子記号 4/4
    wtext(r, fMid, "4", x + 44, y + 22, {20, 20, 24, 255});
    wtext(r, fMid, "4", x + 44, y + 46, {20, 20, 24, 255});
    // メロディ
    int bx = x + 70;
    int bw = (bounds.w - 40 - 20 - bx) / 4;
    int noteY[16] = { 40, 52, 64, 40, 64, 52, 64, 40, 52, 40, 28, 52, 64, 40, 52, 64 };
    for(int i = 0; i < 16; ++i) {
        int nx = bx + i * bw / 4;
        drawNote(r, nx + bw / 8, y + noteY[i] - 20 + 40, (i % 4 != 2));
    }
    // 歌詞風
    wtext(r, fSmall, "Lumi - a light DAW", bx + 10, y + 92, {60, 60, 64, 255});
}

// ---------------- Hyper Editor ----------------
HyperView::HyperView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Hyper Editor") {}

void HyperView::drawContent(SDL_Renderer* r) {
    const char* p[3] = { "Event Type", "1/16", "0" };
    drawToolbar(r, p, 3);
    const char* lanes[6] = { "Velo", "PitchB", "After", "Pan", "Expr", "Time" };
    int laneH = 46;
    int y0 = kContentY + 4;
    for(int i = 0; i < 6; ++i) {
        int ly = y0 + i * laneH;
        SDL_Color laneTop = i % 2 ? (SDL_Color){46, 46, 50, 255} : (SDL_Color){40, 40, 44, 255};
        SDL_Color laneBot = i % 2 ? (SDL_Color){40, 40, 44, 255} : (SDL_Color){34, 34, 38, 255};
        theme::gradRect(r, { 0, ly, bounds.w, laneH - 4 }, laneTop, laneBot);
        theme::fillRect(r, 0, ly, 60, laneH - 4, {58, 58, 62, 255});
        theme::vline(r, 59, ly, ly + laneH - 4, {26, 26, 29, 255});
        wtext(r, fSmall, lanes[i], 8, ly + 15, theme::kTextMid);
        // 値バー
        for(int b = 0; b < 12; ++b) {
            int v = 30 + ((b * 37 + i * 53) % (laneH - 20));
            SDL_Color c = i == 1 ? theme::kLedYellow : theme::kLedGreen;
            if(i == 0) c = {120, 200, 230, 255};
            theme::fillRect(r, 60 + b * 34 + 6, ly + laneH - 8 - v, 22, v, c);
        }
    }
    // 上部ルーラー
    int yr = y0 - 18;
    theme::gradRect(r, { 0, yr, bounds.w, 18 }, theme::kRulerTop, theme::kRulerBottom);
    for(int b = 0; b < 12; ++b) {
        char num[8];
        snprintf(num, 8, "%d", b + 1);
        wtext(r, fSmall, num, 66 + b * 34, yr + 3, theme::kTextLight);
        theme::vline(r, 60 + b * 34, yr, yr + 18, theme::kGridBar);
    }
}

// ---------------- Event List ----------------
EventListView::EventListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Event List") {}

void EventListView::drawContent(SDL_Renderer* r) {
    const char* p[2] = { "Insert", "Filter" };
    drawToolbar(r, p, 2);
    const char* header[] = { "Bar", "Beat", "Tick", "Length", "Type", "Ch", "Pitch", "Vel", "#" };
    static const char* rows[8][9] = {
        { "1", "1", "1", "2.4.4", "Note", "1", "C3", "108", "1" },
        { "1", "2", "1", "1.2.3", "Note", "1", "E3", "96", "2" },
        { "1", "3", "1", "1.1.2", "Note", "1", "G3", "112", "3" },
        { "2", "1", "1", "2.4.4", "Note", "1", "C4", "100", "4" },
        { "2", "2", "1", "1.2.3", "Note", "1", "E4", "92", "5" },
        { "3", "1", "1", "2.4.4", "Note", "1", "G4", "118", "6" },
        { "4", "1", "1", "0.0.1", "PitchB", "1", "0", "64", "7" },
        { "4", "1", "1", "0.0.1", "ProgCh", "1", "24", "-", "8" }
    };
    const char* flat[72];
    for(int i = 0; i < 8; ++i)
        for(int j = 0; j < 9; ++j) flat[i * 9 + j] = rows[i][j];
    drawTable(r, header, 9, flat, 8, 9);
}

// ---------------- Marker List ----------------
MarkerListView::MarkerListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Marker List") {}

void MarkerListView::drawContent(SDL_Renderer* r) {
    const char* p[1] = { "Marker 1" };
    drawToolbar(r, p, 1);
    const char* header[] = { "Bar", "Marker", "Text" };
    static const char* rows[6][3] = {
        { "1", "A", "Intro" },
        { "5", "B", "Verse 1" },
        { "9", "C", "Chorus" },
        { "13", "D", "Verse 2" },
        { "17", "E", "Outro" },
        { "21", "F", "End" }
    };
    const char* flat[18];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 3; ++j) flat[i * 3 + j] = rows[i][j];
    drawTable(r, header, 3, flat, 6, 3);
}

// ---------------- Tempo List ----------------
TempoListView::TempoListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Tempo List") {}

void TempoListView::drawContent(SDL_Renderer* r) {
    const char* p[1] = { "Insert" };
    drawToolbar(r, p, 1);
    const char* header[] = { "Bar", "Tempo", "Type" };
    static const char* rows[6][3] = {
        { "1", "120.0", "Even" },
        { "4", "124.0", "Even" },
        { "8", "118.0", "Ramp" },
        { "12", "126.0", "Even" },
        { "16", "120.0", "Ramp" },
        { "20", "112.0", "Even" }
    };
    const char* flat[18];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 3; ++j) flat[i * 3 + j] = rows[i][j];
    drawTable(r, header, 3, flat, 6, 3);
}

// ---------------- Transform ----------------
TransformView::TransformView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Transform") {}

void TransformView::drawContent(SDL_Renderer* r) {
    const char* p[2] = { "All Events", "Apply" };
    drawToolbar(r, p, 2);
    const char* header[] = { "Conditions", "Value" };
    static const char* rows[6][2] = {
        { "Status", "Note" },
        { "Channel", "Any" },
        { "Pitch", "C3 - G4" },
        { "Velocity", "> 64" },
        { "Length", "Any" },
        { "Position", "Any" }
    };
    const char* flat[12];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 2; ++j) flat[i * 2 + j] = rows[i][j];
    drawTable(r, header, 2, flat, 6, 2);
    // オペレーション
    int y = kContentY + 20 + 6 * 17 + 30;
    theme::gradRect(r, { 0, y, bounds.w, 22 }, {66, 66, 71, 255}, {52, 52, 56, 255});
    wtext(r, fSmall, "Operations:", 8, y + 4, theme::kTextLight);
    static const char* ops[4] = { "Multiply Velocity", "Set Pitch", "Transpose", "Humanize" };
    for(int i = 0; i < 4; ++i) {
        int oy = y + 26 + i * 18;
        theme::fillRect(r, 1, oy, bounds.w - 2, 17, {44, 44, 48, 255});
        theme::fillRect(r, 8, oy + 2, 12, 12, theme::kLedGreen);
        wtext(r, fSmall, ops[i], 26, oy + 2, theme::kTextMid);
    }
}

// ---------------- Sample Editor ----------------
SampleEditorView::SampleEditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Sample Editor") {}

void SampleEditorView::drawContent(SDL_Renderer* r) {
    const char* p[4] = { "Pointer", "Loop", "1x", "Zoom" };
    drawToolbar(r, p, 4);
    // ファイル情報
    int y = kContentY;
    theme::gradRect(r, { 0, y, bounds.w, 26 }, {58, 58, 62, 255}, {46, 46, 50, 255});
    wtext(r, fSmall, "af01.wav  |  44.1kHz  16bit  Stereo  |  0.8 MB  |  12.3 sec",
          10, y + 6, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 25, {26, 26, 29, 255});
    // 波形表示
    int wx = 10, wy = y + 34;
    int ww = bounds.w - 20, wh = bounds.h - kInfoH - wy - 40;
    theme::fillRect(r, wx, wy, ww, wh, {10, 10, 14, 255});
    SDL_Rect wr = { wx, wy, ww, wh };
    theme::drawRect(r, wr, {80, 80, 86, 255});
    // グリッド
    for(int i = 1; i < 12; ++i) {
        int gx = wx + i * ww / 12;
        theme::vline(r, gx, wy, wy + wh - 1, i % 2 ? (SDL_Color){40, 40, 46, 255} : (SDL_Color){60, 60, 68, 255});
    }
    int mid = wy + wh / 2;
    theme::hline(r, wx, wx + ww - 1, mid, {40, 40, 46, 255});
    // 波形
    SDL_SetRenderDrawColor(r, 120, 200, 255, 255);
    for(int c = 0; c < ww; ++c) {
        double t = c * 0.08;
        double v = 0.6 * sin(t) + 0.3 * sin(t * 2.7) + 0.15 * sin(t * 0.5);
        int amp = (int)((wh - 10) * 0.5 * v);
        if(c < ww / 3) amp = (int)(amp * 0.6);
        if(c > ww * 2 / 3) amp = (int)(amp * 0.7);
        SDL_RenderDrawLine(r, wx + c, mid, wx + c, mid - amp);
    }
    // ループ領域(グリーン帯)
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_Color loopC = {90, 220, 120, 70};
    theme::fillRect(r, wx + ww / 5, wy, ww / 5, wh, loopC);
    SDL_Color loopLine = {90, 220, 120, 255};
    theme::vline(r, wx + ww / 5, wy, wy + wh - 1, loopLine);
    theme::vline(r, wx + ww * 2 / 5, wy, wy + wh - 1, loopLine);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    wtext(r, fSmall, "Loop", wx + ww / 5 + 4, wy + 2, theme::kLcdText);
}

// ---------------- Environment ----------------
EnvironmentView::EnvironmentView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l)
    : EditorView(w, h, s, m, l, "Environment") {}

void EnvironmentView::drawContent(SDL_Renderer* r) {
    const char* p[2] = { "Mixer", "View 1" };
    drawToolbar(r, p, 2);
    theme::fillRect(r, 0, kContentY, bounds.w, bounds.h - kInfoH - kContentY,
                    {36, 36, 40, 255});
    const char* objs[12] = { "Cables", "Mixer", "Instrument", "Audio", "Fader",
                             "Monitor", "Mapper", "Transformer", "Splitter",
                             "Multi Instr", "GM Mixer", "Clock" };
    int cellW = 120, cellH = 64;
    int cols = (bounds.w - 40) / cellW;
    int x0 = 20, y0 = kContentY + 20;
    for(int i = 0; i < 12; ++i) {
        int cx = x0 + (i % cols) * cellW;
        int cy = y0 + (i / cols) * cellH;
        bool sel = (i == 0);
        SDL_Rect rc = { cx, cy, cellW - 8, cellH - 8 };
        theme::fillRoundRect(r, rc, 5, sel ? (SDL_Color){86, 122, 178, 255}
                                           : (SDL_Color){56, 56, 60, 255});
        theme::hline(r, rc.x + 2, rc.x + rc.w - 3, rc.y + 1, {120, 120, 126, 255});
        theme::hline(r, rc.x + 2, rc.x + rc.w - 3, rc.y + rc.h - 2, {24, 24, 26, 255});
        theme::fillRect(r, rc.x + 6, rc.y + 6, 10, 10, theme::kLedGreen);
        wtext(r, fSmall, objs[i], rc.x + 22, rc.y + 7, theme::kTextLight);
        wtext(r, fSmall, i == 1 ? "Object 1" : "no cabel", rc.x + 6, rc.y + 24, theme::kTextMid);
    }
    // ケーブル(視覚のみ)
    SDL_SetRenderDrawColor(r, 220, 200, 80, 255);
    int mx = x0 + 0 * cellW + (cellW - 8) / 2 + 5;
    int my = y0 + 0 * cellH + cellH - 8;
    int m2x = x0 + 1 * cellW + (cellW - 8) / 2 + 5;
    SDL_RenderDrawLine(r, mx, my, mx + 30, my + 16);
    SDL_RenderDrawLine(r, mx + 30, my + 16, m2x, my + 16);
    SDL_RenderDrawLine(r, m2x, my + 16, m2x, y0);
}
