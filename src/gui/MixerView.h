#pragma once
#include "View.h"
#include "Knob.h"
#include "Fader.h"
#include "Meter.h"
#include "core/Project.h"
#include <vector>
#include <memory>

class MixerView : public View {
public:
    MixerView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* proj);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;

    Project* proj;
    int selectedStrip;

private:
    struct Strip {
        std::string name;
        int kind;
        bool r, s, m;
        float vol, pan;
        std::unique_ptr<Fader> fader;
        std::unique_ptr<Knob> panKnob;
        std::unique_ptr<Meter> meter;
        Strip(const std::string& n, int k)
            : name(n), kind(k), r(false), s(false), m(false),
              vol(0.8f), pan(0.0f) {}
    };

    std::vector<std::unique_ptr<Strip>> strips;
    bool play;

    void buildHot();
    void drawTopBar(SDL_Renderer* r);
    void drawStrip(SDL_Renderer* r, int index, int x);
    void drawKnobAt(SDL_Renderer* r, int cx, int cy, int size, float v);

    enum { CID_SINGLE = 1, CID_ARRANGE, CID_ALL, CID_IO, CID_SENDS, CID_INS,
           CID_EQ, CID_GROUP, CID_STOP, CID_PLAY, CID_REC, CID_STRIP0 };
    struct Hot { SDL_Rect rc; int id; };
    std::vector<Hot> hot;
};
