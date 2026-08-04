#pragma once
#include "View.h"
#include "Knob.h"
#include "Fader.h"
#include "Meter.h"
#include <vector>
#include <memory>

// LP9 Mixer Window(UIのみ)
class MixerView : public View {
public:
    struct Strip {
        std::string name;
        int kind; // 0 audio / 1 instr / 2 drums / 4 bus / 5 master
        bool r, s, m;
        float vol, pan;
        std::unique_ptr<Fader> fader;
        std::unique_ptr<Knob> panKnob;
        std::unique_ptr<Meter> meter;
        Strip(const std::string& n, int k)
            : name(n), kind(k), r(false), s(false), m(false),
              vol(0.78f), pan(0.0f) {}
    };

    MixerView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;

    std::vector<std::unique_ptr<Strip>> strips;
    int selectedStrip;
    bool play, rec, ioOn, sendsOn, insOn, eqOn, groupOn;

private:
    enum { CID_SINGLE = 1, CID_ARRANGE, CID_ALL, CID_IO, CID_SENDS, CID_INS,
           CID_EQ, CID_GROUP, CID_STOP, CID_PLAY, CID_REC,
           CID_STRIP0 };
    struct Hot { SDL_Rect rc; int id; };
    std::vector<Hot> hot;

    void buildHot();
    void drawTopBar(SDL_Renderer* r);
    void drawStrip(SDL_Renderer* r, int index, int x);
    void drawKnobAt(SDL_Renderer* r, int cx, int cy, int size, float v);
    void drawCells(SDL_Renderer* r, int x, int y, int w, int h, int rows);
};