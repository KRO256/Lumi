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

// ---- EditorView base ----
EditorView::EditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l,
                       const char* t, Project* p)
    : View(w, h, s, m, l), title(t), proj(p), rec(false) {}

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
    SDL_Rect lcd = { bounds.w - 210, kToolY + 11, 56, 20 };
    theme::lcdFrame(r, lcd);
    char bpmStr[16];
    snprintf(bpmStr, 16, "%.0f", proj->bpm);
    wtext(r, fSmall, bpmStr, lcd.x + lcd.w - 4, lcd.y + 4, theme::kLcdAmber, false, true);
    SDL_Rect stopB = { bounds.w - 148, kToolY + 11, 30, 20 };
    SDL_Rect playB = { bounds.w - 108, kToolY + 11, 40, 20 };
    SDL_Rect recB  = { bounds.w - 64,  kToolY + 11, 30, 20 };
    theme::fillRoundRect(r, stopB, 4, {36, 36, 40, 255});
    theme::fillRoundRect(r, playB, 4, {36, 36, 40, 255});
    theme::fillRoundRect(r, recB, 4, {36, 36, 40, 255});
    if(!proj->playing) {
        theme::fillRoundRect(r, {stopB.x + 3, stopB.y + 3, stopB.w - 6, 4}, 2, theme::kLedYellow);
    }
    if(proj->playing) {
        theme::fillRoundRect(r, {playB.x + 3, playB.y + 3, playB.w - 6, 4}, 2, theme::kLedGreen);
    }
    wtext(r, fSmall, "\xE2\x96\xA0", stopB.x + 15, stopB.y + 3, theme::kTextLight, true);
    wtext(r, fSmall, "\xE2\x96\xB6", playB.x + 20, playB.y + 3, theme::kTextLight, true);
    wtext(r, fSmall, "\xE2\x97\x8F", recB.x + 15, recB.y + 3, theme::kTextLight, true);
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
    wtext(r, fSmall, "Lumi DAW", 8, rc.y + 4, theme::kTextMid);
}

bool EditorView::handleEvent(const SDL_Event& e) {
    if(e.type != SDL_MOUSEBUTTONDOWN || e.button.button != SDL_BUTTON_LEFT) return false;
    SDL_Rect stopB = { bounds.w - 148, kToolY + 11, 30, 20 };
    SDL_Rect playB = { bounds.w - 108, kToolY + 11, 40, 20 };
    SDL_Rect recB  = { bounds.w - 64,  kToolY + 11, 30, 20 };
    if(in(playB, e.button.x, e.button.y)) { proj->play(); return true; }
    if(in(stopB, e.button.x, e.button.y)) { proj->stop(); return true; }
    if(in(recB, e.button.x, e.button.y)) { rec = !rec; return true; }
    return false;
}

// ---- Piano Roll ----
PianoRollView::PianoRollView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Piano Roll", p) {}

void PianoRollView::drawContent(SDL_Renderer* r) {
    const char* pp[5] = { "1/16", "Velocity", "1/16", "0", "CH 1" };
    drawToolbar(r, pp, 5);
    int kbW = 48;
    int x0 = kbW;
    int y0 = kContentY;
    int gw = bounds.w - kbW;
    int gh = bounds.h - kInfoH - y0;
    theme::fillRect(r, 0, y0, kbW, gh, {44, 44, 48, 255});
    const int rowH = 14;
    int rows = gh / rowH;
    for(int i = 0; i < rows; ++i) {
        int y = y0 + i * rowH;
        bool black = (i % 7 == 1 || i % 7 == 2 || i % 7 == 4 || i % 7 == 5 || i % 7 == 6);
        theme::fillRect(r, 0, y, kbW, rowH - 1,
                        black ? (SDL_Color){30, 30, 32, 255} : (SDL_Color){60, 60, 64, 255});
        if(!black) {
            char nm[4];
            snprintf(nm, 4, "%s%d", (i % 7 == 0 ? "C" : (i % 7 == 3 ? "F" : "")), 4);
            wtext(r, fSmall, nm, 4, y + 2, theme::kTextMid);
        }
    }
    theme::fillRect(r, x0, y0, gw, gh, theme::kArrangeBg);
    for(int b = 0; b < 32; ++b) {
        int x = x0 + b * 34;
        if(x >= bounds.w) break;
        theme::vline(r, x, y0, y0 + gh - 1, b % 4 == 0 ? theme::kGridBar : theme::kGridBeat);
    }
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

// ---- Score ----
ScoreView::ScoreView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Score", p) {}

void ScoreView::drawContent(SDL_Renderer* r) {
    const char* pp[3] = { "Note Size", "Page View", "1/16" };
    drawToolbar(r, pp, 3);
    int x = 20, y = 120;
    theme::fillRect(r, x, y, bounds.w - 40, 120, {214, 212, 200, 255});
    SDL_Color line = {40, 40, 42, 255};
    for(int i = 0; i < 5; ++i)
        theme::hline(r, x, x + bounds.w - 41, y + 20 + i * 12, line);
    int bw = (bounds.w - 60) / 4;
    for(int i = 0; i <= 4; ++i)
        theme::vline(r, x + 20 + i * bw, y + 16, y + 68, line);
    for(int i = 0; i < 4; ++i) {
        char num[8];
        snprintf(num, 8, "%d", i + 1);
        wtext(r, fSmall, num, x + 20 + i * bw + bw / 2, y + 76, {40, 40, 42, 255}, true);
    }
    SDL_Color c = {20, 20, 24, 255};
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    for(double t = 0; t < 2.6 * 3.14159265; t += 0.12) {
        double rad = 1.5 + t * 0.55;
        int px = x + 24 + (int)(rad * cos(t));
        int py = y + 40 - (int)(rad * sin(t) * 1.1);
        SDL_RenderDrawPoint(r, px, py);
        SDL_RenderDrawPoint(r, px + 1, py);
    }
    int bx = x + 70;
    int noteY[16] = { 40, 52, 64, 40, 64, 52, 64, 40, 52, 40, 28, 52, 64, 40, 52, 64 };
    for(int i = 0; i < 16; ++i) {
        int nx = bx + i * bw / 4;
        int ny = y + noteY[i];
        if(i % 4 != 2) theme::fillCircle(r, nx + bw / 8, ny, 3, c);
        else theme::drawCircle(r, nx + bw / 8, ny, 3, c);
        theme::vline(r, nx + bw / 8 + 4, ny - 3, ny - 14, c);
    }
    wtext(r, fSmall, "Lumi DAW", bx + 10, y + 92, {60, 60, 64, 255});
}

// ---- Hyper ----
HyperView::HyperView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Hyper Editor", p) {}

void HyperView::drawContent(SDL_Renderer* r) {
    const char* pp[3] = { "Event Type", "1/16", "0" };
    drawToolbar(r, pp, 3);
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
        for(int b = 0; b < 12; ++b) {
            int v = 30 + ((b * 37 + i * 53) % (laneH - 20));
            SDL_Color c2 = i == 1 ? theme::kLedYellow : theme::kLedGreen;
            if(i == 0) c2 = {120, 200, 230, 255};
            theme::fillRect(r, 60 + b * 34 + 6, ly + laneH - 8 - v, 22, v, c2);
        }
    }
    int yr = y0 - 18;
    theme::gradRect(r, { 0, yr, bounds.w, 18 }, theme::kRulerTop, theme::kRulerBottom);
    for(int b = 0; b < 12; ++b) {
        char num[8];
        snprintf(num, 8, "%d", b + 1);
        wtext(r, fSmall, num, 66 + b * 34, yr + 3, theme::kTextLight);
        theme::vline(r, 60 + b * 34, yr, yr + 18, theme::kGridBar);
    }
}

// ---- Event List ----
EventListView::EventListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Event List", p) {}

void EventListView::drawContent(SDL_Renderer* r) {
    const char* pp[2] = { "Insert", "Filter" };
    drawToolbar(r, pp, 2);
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
    int colW = (bounds.w - 16) / 9;
    int rowH = 17;
    int y = kContentY + 42;
    theme::gradRect(r, { 0, y, bounds.w, 20 }, {86, 86, 92, 255}, {62, 62, 66, 255});
    for(int c = 0; c < 9; ++c)
        wtext(r, fSmall, header[c], 8 + c * colW, y + 3, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 19, {26, 26, 29, 255});
    y += 20;
    for(int row = 0; row < 8; ++row) {
        if(y + rowH > bounds.h - kInfoH) break;
        if(row % 2 == 1) theme::fillRect(r, 0, y, bounds.w, rowH, {38, 38, 42, 255});
        else theme::fillRect(r, 0, y, bounds.w, rowH, {44, 44, 48, 255});
        if(row == 0) theme::fillRect(r, 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        for(int c = 0; c < 9; ++c)
            wtext(r, fSmall, flat[row * 9 + c], 8 + c * colW, y + 2,
                  row == 0 ? theme::kTextLight : theme::kTextMid);
        theme::hline(r, 0, bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
}

// ---- Marker List ----
MarkerListView::MarkerListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Marker List", p) {}

void MarkerListView::drawContent(SDL_Renderer* r) {
    const char* pp[1] = { "Marker 1" };
    drawToolbar(r, pp, 1);
    const char* header[] = { "Bar", "Marker", "Text" };
    static const char* rows[6][3] = {
        { "1", "A", "Intro" }, { "5", "B", "Verse 1" }, { "9", "C", "Chorus" },
        { "13", "D", "Verse 2" }, { "17", "E", "Outro" }, { "21", "F", "End" }
    };
    const char* flat[18];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 3; ++j) flat[i * 3 + j] = rows[i][j];
    int colW = (bounds.w - 16) / 3;
    int rowH = 17;
    int y = kContentY + 42;
    theme::gradRect(r, { 0, y, bounds.w, 20 }, {86, 86, 92, 255}, {62, 62, 66, 255});
    for(int c = 0; c < 3; ++c)
        wtext(r, fSmall, header[c], 8 + c * colW, y + 3, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 19, {26, 26, 29, 255});
    y += 20;
    for(int row = 0; row < 6; ++row) {
        if(y + rowH > bounds.h - kInfoH) break;
        if(row % 2 == 1) theme::fillRect(r, 0, y, bounds.w, rowH, {38, 38, 42, 255});
        else theme::fillRect(r, 0, y, bounds.w, rowH, {44, 44, 48, 255});
        if(row == 0) theme::fillRect(r, 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        for(int c = 0; c < 3; ++c)
            wtext(r, fSmall, flat[row * 3 + c], 8 + c * colW, y + 2,
                  row == 0 ? theme::kTextLight : theme::kTextMid);
        theme::hline(r, 0, bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
}

// ---- Tempo List ----
TempoListView::TempoListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Tempo List", p) {}

void TempoListView::drawContent(SDL_Renderer* r) {
    const char* pp[1] = { "Insert" };
    drawToolbar(r, pp, 1);
    const char* header[] = { "Bar", "Tempo", "Type" };
    char bpmStr[16];
    snprintf(bpmStr, 16, "%.1f", proj->bpm);
    static const char* rows[6][3] = {
        { "1", bpmStr, "Even" },
        { "4", "124.0", "Even" },
        { "8", "118.0", "Ramp" },
        { "12", "126.0", "Even" },
        { "16", "120.0", "Ramp" },
        { "20", "112.0", "Even" }
    };
    const char* flat[18];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 3; ++j) flat[i * 3 + j] = rows[i][j];
    int colW = (bounds.w - 16) / 3;
    int rowH = 17;
    int y = kContentY + 42;
    theme::gradRect(r, { 0, y, bounds.w, 20 }, {86, 86, 92, 255}, {62, 62, 66, 255});
    for(int c = 0; c < 3; ++c)
        wtext(r, fSmall, header[c], 8 + c * colW, y + 3, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 19, {26, 26, 29, 255});
    y += 20;
    for(int row = 0; row < 6; ++row) {
        if(y + rowH > bounds.h - kInfoH) break;
        if(row % 2 == 1) theme::fillRect(r, 0, y, bounds.w, rowH, {38, 38, 42, 255});
        else theme::fillRect(r, 0, y, bounds.w, rowH, {44, 44, 48, 255});
        if(row == 0) theme::fillRect(r, 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        for(int c = 0; c < 3; ++c)
            wtext(r, fSmall, flat[row * 3 + c], 8 + c * colW, y + 2,
                  row == 0 ? theme::kTextLight : theme::kTextMid);
        theme::hline(r, 0, bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
}

// ---- Transform ----
TransformView::TransformView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Transform", p) {}

void TransformView::drawContent(SDL_Renderer* r) {
    const char* pp[2] = { "All Events", "Apply" };
    drawToolbar(r, pp, 2);
    const char* header[] = { "Conditions", "Value" };
    static const char* rows[6][2] = {
        { "Status", "Note" }, { "Channel", "Any" }, { "Pitch", "C3 - G4" },
        { "Velocity", "> 64" }, { "Length", "Any" }, { "Position", "Any" }
    };
    const char* flat[12];
    for(int i = 0; i < 6; ++i)
        for(int j = 0; j < 2; ++j) flat[i * 2 + j] = rows[i][j];
    int colW = (bounds.w - 16) / 2;
    int rowH = 17;
    int y = kContentY + 42;
    theme::gradRect(r, { 0, y, bounds.w, 20 }, {86, 86, 92, 255}, {62, 62, 66, 255});
    for(int c = 0; c < 2; ++c)
        wtext(r, fSmall, header[c], 8 + c * colW, y + 3, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 19, {26, 26, 29, 255});
    y += 20;
    for(int row = 0; row < 6; ++row) {
        if(y + rowH > bounds.h - kInfoH) break;
        if(row % 2 == 1) theme::fillRect(r, 0, y, bounds.w, rowH, {38, 38, 42, 255});
        else theme::fillRect(r, 0, y, bounds.w, rowH, {44, 44, 48, 255});
        if(row == 0) theme::fillRect(r, 1, y, bounds.w - 2, rowH, {86, 122, 178, 255});
        for(int c = 0; c < 2; ++c)
            wtext(r, fSmall, flat[row * 2 + c], 8 + c * colW, y + 2,
                  row == 0 ? theme::kTextLight : theme::kTextMid);
        theme::hline(r, 0, bounds.w - 1, y + rowH - 1, {26, 26, 29, 255});
        y += rowH;
    }
    int oy = y + 30;
    theme::gradRect(r, { 0, oy, bounds.w, 22 }, {66, 66, 71, 255}, {52, 52, 56, 255});
    wtext(r, fSmall, "Operations:", 8, oy + 4, theme::kTextLight);
    static const char* ops[4] = { "Multiply Velocity", "Set Pitch", "Transpose", "Humanize" };
    for(int i = 0; i < 4; ++i) {
        int ooy = oy + 26 + i * 18;
        theme::fillRect(r, 1, ooy, bounds.w - 2, 17, {44, 44, 48, 255});
        theme::fillRect(r, 8, ooy + 2, 12, 12, theme::kLedGreen);
        wtext(r, fSmall, ops[i], 26, ooy + 2, theme::kTextMid);
    }
}

// ---- Sample Editor (REAL) ----
SampleEditorView::SampleEditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Sample Editor", p),
      waveView(10, 134, w - 20, h - 134 - kInfoH - 40),
      pathFieldX(10), pathFieldY(96), pathFieldW(620), pathFieldH(22),
      loadBtnX(640), loadBtnY(96), loadBtnW(70), loadBtnH(22),
      cutBtnX(716), cutBtnY(96), cutBtnW(60), cutBtnH(22),
      clearBtnX(782), clearBtnY(96), clearBtnW(60), clearBtnH(22) {
    waveView.setTrack(&proj->track);
    waveView.setEngine(&proj->engine);
}

void SampleEditorView::refreshWaveform() {
    waveView.setTrack(&proj->track);
    waveView.setEngine(&proj->engine);
}

void SampleEditorView::drawContent(SDL_Renderer* r) {
    const char* pp[2] = { "Edit", "View" };
    drawToolbar(r, pp, 2);

    int y = kContentY;
    theme::gradRect(r, { 0, y, bounds.w, 26 }, {58, 58, 62, 255}, {46, 46, 50, 255});
    std::string fname = proj->track.fileName;
    char info[256];
    if(!fname.empty()) {
        double dur = proj->durationSec();
        snprintf(info, 256, "%s  |  44.1kHz  Stereo  |  %.1f sec",
                 fname.c_str(), dur);
    } else {
        snprintf(info, 256, "No sample loaded - type path below and click Load");
    }
    wtext(r, fSmall, info, 10, y + 6, theme::kTextLight);
    theme::hline(r, 0, bounds.w - 1, y + 25, {26, 26, 29, 255});

    SDL_Rect pathBg = { pathFieldX, pathFieldY, pathFieldW, pathFieldH };
    theme::fillRoundRect(r, pathBg, 3, {20, 20, 22, 255});
    theme::hline(r, pathBg.x + 1, pathBg.x + pathBg.w - 2, pathBg.y, {96, 96, 102, 255});
    theme::vline(r, pathBg.x, pathBg.y, pathBg.y + pathBg.h - 1, {96, 96, 102, 255});
    theme::hline(r, pathBg.x + 1, pathBg.x + pathBg.w - 2, pathBg.y + pathBg.h - 1, {50, 50, 54, 255});
    theme::vline(r, pathBg.x + pathBg.w - 1, pathBg.y, pathBg.y + pathBg.h - 1, {50, 50, 54, 255});
    if(!samplePath.empty()) {
        wtext(r, fSmall, samplePath, pathBg.x + 6, pathBg.y + 4, theme::kTextLight);
    } else {
        wtext(r, fSmall, "/path/to/sample.wav", pathBg.x + 6, pathBg.y + 4, theme::kLcdDim);
    }

    SDL_Rect loadR = { loadBtnX, loadBtnY, loadBtnW, loadBtnH };
    SDL_Rect cutR = { cutBtnX, cutBtnY, cutBtnW, cutBtnH };
    SDL_Rect clearR = { clearBtnX, clearBtnY, clearBtnW, clearBtnH };
    theme::fillRoundRect(r, loadR, 4, {86, 122, 178, 255});
    wtext(r, fSmall, "Load", loadR.x + loadR.w / 2, loadR.y + 3, theme::kTextLight, true);
    theme::fillRoundRect(r, cutR, 4, {178, 120, 86, 255});
    wtext(r, fSmall, "Cut", cutR.x + cutR.w / 2, cutR.y + 3, theme::kTextLight, true);
    theme::fillRoundRect(r, clearR, 4, {178, 86, 86, 255});
    wtext(r, fSmall, "Clear", clearR.x + clearR.w / 2, clearR.y + 3, theme::kTextLight, true);

    waveView.draw(r);

    int selY = bounds.h - kInfoH - 18;
    double selStart = 0, selEnd = 0;
    if(waveView.getSelection(selStart, selEnd)) {
        char selInfo[128];
        snprintf(selInfo, 128, "Selection: %.3f sec - %.3f sec (%.3f sec)",
                 selStart, selEnd, selEnd - selStart);
        wtext(r, fSmall, selInfo, 10, selY, theme::kTextLight);
    } else {
        wtext(r, fSmall, "Drag on waveform to select a range", 10, selY, theme::kTextMid);
    }
}

bool SampleEditorView::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        SDL_Rect loadR = { loadBtnX, loadBtnY, loadBtnW, loadBtnH };
        SDL_Rect cutR = { cutBtnX, cutBtnY, cutBtnW, cutBtnH };
        SDL_Rect clearR = { clearBtnX, clearBtnY, clearBtnW, clearBtnH };
        if(in(loadR, e.button.x, e.button.y)) {
            if(!samplePath.empty()) {
                proj->loadSample(samplePath);
                refreshWaveform();
            }
            return true;
        }
        if(in(cutR, e.button.x, e.button.y)) {
            double s = 0, e2 = 0;
            if(waveView.getSelection(s, e2)) {
                proj->track.cut(s, e2);
                waveView.clearSelection();
                refreshWaveform();
            }
            return true;
        }
        if(in(clearR, e.button.x, e.button.y)) {
            proj->track.clear();
            waveView.clearSelection();
            refreshWaveform();
            return true;
        }
    }
    waveView.handleEvent(e);
    EditorView::handleEvent(e);
    return false;
}

// ---- Environment ----
EnvironmentView::EnvironmentView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p)
    : EditorView(w, h, s, m, l, "Environment", p) {}

void EnvironmentView::drawContent(SDL_Renderer* r) {
    const char* pp[2] = { "Mixer", "View 1" };
    drawToolbar(r, pp, 2);
    theme::fillRect(r, 0, kContentY, bounds.w, bounds.h - kInfoH - kContentY, {36, 36, 40, 255});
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
        wtext(r, fSmall, i == 1 ? "Object 1" : "no cable", rc.x + 6, rc.y + 24, theme::kTextMid);
    }
    SDL_SetRenderDrawColor(r, 220, 200, 80, 255);
    int mx = x0 + 0 * cellW + (cellW - 8) / 2 + 5;
    int my = y0 + 0 * cellH + cellH - 8;
    int m2x = x0 + 1 * cellW + (cellW - 8) / 2 + 5;
    SDL_RenderDrawLine(r, mx, my, mx + 30, my + 16);
    SDL_RenderDrawLine(r, mx + 30, my + 16, m2x, my + 16);
    SDL_RenderDrawLine(r, m2x, my + 16, m2x, y0);
}
