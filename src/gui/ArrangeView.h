#pragma once
#include "View.h"
#include <vector>
#include <string>

// LP9 Arrange Window 全体(UIのみ)
class ArrangeView : public View {
public:
    struct Region {
        int barStart, barLen;
        std::string name;
        int kind; // 0 audio / 1 midi / 2 drummer
        Region(int b, int l, const std::string& n, int k)
            : barStart(b), barLen(l), name(n), kind(k) {}
    };
    struct TrackInfo {
        std::string name;
        int kind; // 0 audio / 1 instrument / 2 drums / 3 aux / 4 bus / 5 master
        bool r, m, s;
        float vol, pan;
        std::vector<Region> regions;
        TrackInfo(const std::string& n, int k)
            : name(n), kind(k), r(false), m(false), s(false), vol(0.8f), pan(0.0f) {}
    };

    ArrangeView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;

    // 状態
    std::vector<TrackInfo> tracks;
    int selectedTrack;
    int selectedTool;
    int screenset;
    int bottomTab;      // 0 Library 1 Media 2 Loops 3 Bin 4 Movie
    bool play, record, cycle, soloG, muteG, pauseOn, punchOn, midiOn, clickOn;
    double playBar;

private:
    enum {
        CID_REW = 1000, CID_FWD, CID_CYCLE, CID_SOLO, CID_MUTE,
        CID_STOP, CID_PLAY, CID_REC, CID_PAUSE, CID_PUNCH, CID_MIDI, CID_CLICK,
        CID_SS1, CID_HELP,
        CID_TOOL0, CID_SS0
    };

    struct Hot { SDL_Rect rc; int id; };
    std::vector<Hot> hot;

    void buildHot();
    void drawMenu(SDL_Renderer* r);
    void drawTransport(SDL_Renderer* r);
    void drawTools(SDL_Renderer* r);
    void drawInspector(SDL_Renderer* r);
    void drawArrange(SDL_Renderer* r);
    void drawRuler(SDL_Renderer* r);
    void drawTrackHeaders(SDL_Renderer* r);
    void drawBottom(SDL_Renderer* r);
    void drawInfoLine(SDL_Renderer* r);
    void drawKnobAt(SDL_Renderer* r, int cx, int cy, int size, float v);
    void drawToolIcon(SDL_Renderer* r, int cx, int cy, int tool);
    void drawWaveformIn(SDL_Renderer* r, int x, int y, int w, int h, unsigned seed);
    void drawRegion(SDL_Renderer* r, const Region& rg, int trackIdx, int rowY);

    static const char* toolName(int t);
};