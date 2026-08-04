#include "gui/Window.h"
#include "gui/ArrangeView.h"
#include "gui/MixerView.h"
#include "gui/EditorViews.h"
#include "core/Project.h"
#include <iostream>
#include <vector>
#include <memory>
#include <functional>

int main(int, char*[]) {
    const int W = 1280, H = 900;
    Window win("Lumi DAW", W, H);
    TTF_Font* f10 = win.fontAt(10);
    TTF_Font* f12 = win.fontAt(12);
    TTF_Font* f14 = win.fontAt(14);
    TTF_Font* f18 = win.fontAt(18);

    Project proj;
    if(!proj.initAudio()) {
        std::cerr << "Failed to initialize audio engine" << std::endl;
    }

    SampleEditorView* se = new SampleEditorView(W, H, f12, f14, f18, &proj);

    std::vector<View*> views;
    auto add = [&](View* v) { views.push_back(v); win.addWidget(std::unique_ptr<Widget>(v)); };

    add(new ArrangeView(W, H, f12, f14, f18, &proj));         // 0 Arrange
    add(new MixerView(W, H, f12, f14, f18, &proj));           // 1 Mixer
    add(new PianoRollView(W, H, f12, f14, f18, &proj));       // 2 Piano Roll
    add(new ScoreView(W, H, f12, f14, f18, &proj));           // 3 Score
    add(new HyperView(W, H, f12, f14, f18, &proj));           // 4 Hyper
    add(new EventListView(W, H, f12, f14, f18, &proj));       // 5 Event List
    add(new MarkerListView(W, H, f12, f14, f18, &proj));      // 6 Marker
    add(new TempoListView(W, H, f12, f14, f18, &proj));       // 7 Tempo
    add(new TransformView(W, H, f12, f14, f18, &proj));       // 8 Transform
    add(se);                                                   // 9 Sample Editor
    add(new EnvironmentView(W, H, f12, f14, f18, &proj));     // 10 Environment

    views[0]->show(true);
    for(size_t i = 1; i < views.size(); ++i) views[i]->show(false);

    std::function<void(int)> showView = [&](int idx) {
        if(idx < 0 || idx >= (int)views.size()) return;
        for(size_t i = 0; i < views.size(); ++i) views[i]->show(i == (size_t)idx);
    };

    win.onKey = [&](SDL_Keycode k) {
        switch(k) {
        case SDLK_1: showView(0); break;
        case SDLK_x: showView(1); break;
        case SDLK_p: showView(2); break;
        case SDLK_s: showView(3); break;
        case SDLK_h: showView(4); break;
        case SDLK_e: showView(5); break;
        case SDLK_m: showView(6); break;
        case SDLK_t: showView(7); break;
        case SDLK_f: showView(8); break;
        case SDLK_a: showView(9); break;
        case SDLK_n: showView(10); break;
        case SDLK_SPACE: proj.play(); break;
        case SDLK_RETURN:
        case SDLK_ESCAPE:
            break;
        default: break;
        }
    };

    win.onDropFile = [&](const char* path) {
        proj.loadSample(path);
        se->samplePath = path;
        se->refreshWaveform();
        showView(9);
    };

    win.run();
    return 0;
}
