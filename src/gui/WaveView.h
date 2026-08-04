#pragma once
#include <SDL.h>
#include <vector>
#include "core/Track.h"
#include "core/AudioEngine.h"

// トラック波形表示。マウスドラッグで範囲選択ができる
class WaveView {
public:
    WaveView(int x, int y, int w, int h, double pxPerSec = 60.0);

    void setTrack(Track* t);
    void setEngine(AudioEngine* e);
    void refresh(); // 波形ピークを再計算(編集後)

    void draw(SDL_Renderer* renderer);
    bool handleEvent(const SDL_Event& e);

    bool getSelection(double& startSec, double& endSec) const;
    void clearSelection();

private:
    struct Peak { float mn, mx; };

    int x, y, w, h;
    double pxPerSec;
    Track* track;
    AudioEngine* engine;

    std::vector<Peak> peaks; // 64サンプル毎のピーク(低スペック向けに事前計算)
    bool selecting;
    int selX0, selX1;

    void rebuildPeaks();
};