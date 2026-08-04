#include "gui/Window.h"
#include "gui/ArrangeView.h"
#include "gui/MixerView.h"
#include "gui/EditorViews.h"
#include <iostream>
#include <vector>
#include <memory>
#include <functional>

// Lumi - Logic Pro 9風UI(機能は未実装、UIのみ)
// キー操作:
//   1: Arrange   x: Mixer     p: Piano Roll  s: Score
//   h: Hyper     e: Event     m: Marker      t: Tempo
//   f: Transform a: Sample    n: Environment
int main(int, char*[]) {
    const int W = 1280, H = 900;
    Window win("Lumi - Logic Pro 9 style UI", W, H);
    TTF_Font* f10 = win.fontAt(10);
    TTF_Font* f12 = win.fontAt(12);
    TTF_Font* f14 = win.fontAt(14);
    TTF_Font* f18 = win.fontAt(18);

    std::vector<View*> views;
    auto add = [&](View* v) { views.push_back(v); win.addWidget(std::unique_ptr<Widget>(v)); };

    add(new ArrangeView(W, H, f12, f14, f18));      // 0 Arrange
    add(new MixerView(W, H, f12, f14, f18));        // 1 Mixer
    add(new PianoRollView(W, H, f12, f14, f18));    // 2 Piano Roll
    add(new ScoreView(W, H, f12, f14, f18));        // 3 Score
    add(new HyperView(W, H, f12, f14, f18));        // 4 Hyper
    add(new EventListView(W, H, f12, f14, f18));    // 5 Event List
    add(new MarkerListView(W, H, f12, f14, f18));   // 6 Marker
    add(new TempoListView(W, H, f12, f14, f18));    // 7 Tempo
    add(new TransformView(W, H, f12, f14, f18));    // 8 Transform
    add(new SampleEditorView(W, H, f12, f14, f18)); // 9 Sample Editor
    add(new EnvironmentView(W, H, f12, f14, f18));  // 10 Environment

    views[0]->show(true);
    for(size_t i = 1; i < views.size(); ++i) views[i]->show(false);

    std::function<void(int)> showView = [&](int idx) {
        if(idx < 0 || idx >= (int)views.size()) return;
        for(size_t i = 0; i < views.size(); ++i) views[i]->show(i == (size_t)idx);
        if(idx == 1) { // Mixer選択時にArrangeの再生状態を反映
            views[1]->focused = false;
        }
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
        default: break;
        }
    };

    win.run();
    return 0;
}
