#pragma once
#include "View.h"
#include "core/Project.h"
#include <vector>
#include <string>

class ArrangeView : public View {
public:
    ArrangeView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* proj);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;

    Project* proj;

private:
    int selectedTool;
    bool bpmDragging;
    int bpmDragX;

    enum {
        CID_REW = 1000, CID_FWD, CID_CYCLE, CID_SOLO, CID_MUTE,
        CID_STOP, CID_PLAY, CID_REC, CID_PAUSE, CID_PUNCH, CID_MIDI, CID_CLICK,
        CID_TOOL0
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
    void drawRegion(SDL_Renderer* r, int trackIdx, int rowY);
    void drawRealWaveform(SDL_Renderer* r, int x0, int y0, int w, int h);

    static const char* toolName(int t);
};
