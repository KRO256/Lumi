#include "WaveView.h"

namespace {
const double kRate = 44100.0;
const size_t kBucket = 64;
}

WaveView::WaveView(int px, int py, int pw, int ph, double pps)
    : x(px), y(py), w(pw), h(ph), pxPerSec(pps),
      track(nullptr), engine(nullptr),
      selecting(false), selX0(0), selX1(0) {}

void WaveView::setTrack(Track* t) {
    track = t;
    clearSelection();
    rebuildPeaks();
}

void WaveView::setEngine(AudioEngine* e) {
    engine = e;
}

void WaveView::refresh() {
    rebuildPeaks();
}

void WaveView::rebuildPeaks() {
    peaks.clear();
    if(!track || track->length() == 0) return;
    size_t n = (track->length() + kBucket - 1) / kBucket;
    peaks.resize(n);
    for(size_t b = 0; b < n; ++b) {
        float mn = 1e30f, mx = -1e30f;
        size_t s = b * kBucket;
        size_t e = s + kBucket;
        if(e > track->length()) e = track->length();
        for(size_t i = s; i < e; ++i) {
            float v = track->left[i];
            if(v < mn) mn = v;
            if(v > mx) mx = v;
        }
        peaks[b].mn = mn;
        peaks[b].mx = mx;
    }
}

void WaveView::draw(SDL_Renderer* r) {
    SDL_Rect bg = { x, y, w, h };
    SDL_SetRenderDrawColor(r, 20, 20, 28, 255);
    SDL_RenderFillRect(r, &bg);
    SDL_SetRenderDrawColor(r, 80, 80, 90, 255);
    SDL_RenderDrawRect(r, &bg);

    if(!track || peaks.empty()) return;

    float amp = (h - 8) * 0.5f;
    int midY = y + h / 2;
    size_t bucketCount = peaks.size();

    // 波形(ピクセル列ごとにピーク範囲を引く)
    SDL_SetRenderDrawColor(r, 120, 180, 255, 255);
    for(int c = 0; c < w; ++c) {
        double t0 = c / pxPerSec;
        double t1 = (c + 1) / pxPerSec;
        size_t b0 = (size_t)(t0 * kRate / (double)kBucket);
        size_t b1 = (size_t)(t1 * kRate / (double)kBucket);
        if(b0 >= bucketCount) break;
        if(b1 >= bucketCount) b1 = bucketCount - 1;
        float mn = 1e30f, mx = -1e30f;
        for(size_t b = b0; b <= b1; ++b) {
            if(peaks[b].mn < mn) mn = peaks[b].mn;
            if(peaks[b].mx > mx) mx = peaks[b].mx;
        }
        int yTop = midY - (int)(mx * amp);
        int yBot = midY - (int)(mn * amp);
        if(yBot - yTop < 1) yBot = yTop + 1;
        SDL_RenderDrawLine(r, x + c, yTop, x + c, yBot);
    }

    // 選択範囲
    int sa = selX0 < selX1 ? selX0 : selX1;
    int sb = selX0 > selX1 ? selX0 : selX1;
    if(selecting || sb - sa > 2) {
        if(sa < 0) sa = 0;
        if(sb > w) sb = w;
        if(sb - sa > 2) {
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(r, 255, 220, 60, 70);
            SDL_Rect sel = { x + sa, y, sb - sa, h };
            SDL_RenderFillRect(r, &sel);
            SDL_SetRenderDrawColor(r, 255, 220, 60, 255);
            SDL_RenderDrawRect(r, &sel);
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        }
    }

    // 再生位置
    if(engine) {
        size_t pos = engine->getPlayhead(track);
        int px = (int)((double)pos / kRate * pxPerSec);
        if(px >= 0 && px < w) {
            SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
            SDL_RenderDrawLine(r, x + px, y, x + px, y + h);
        }
    }
}

bool WaveView::handleEvent(const SDL_Event& e) {
    if(e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        if(e.button.x >= x && e.button.x < x + w &&
           e.button.y >= y && e.button.y < y + h) {
            selecting = true;
            selX0 = selX1 = e.button.x - x;
            return true;
        }
    }
    if(e.type == SDL_MOUSEMOTION && selecting) {
        selX1 = e.motion.x - x;
        return true;
    }
    if(e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT && selecting) {
        selecting = false;
        selX1 = e.button.x - x;
        return true;
    }
    return false;
}

bool WaveView::getSelection(double& startSec, double& endSec) const {
    if(!track) return false;
    int sa = selX0 < selX1 ? selX0 : selX1;
    int sb = selX0 > selX1 ? selX0 : selX1;
    if(sb - sa < 3) return false;
    startSec = sa / pxPerSec;
    endSec = sb / pxPerSec;
    return true;
}

void WaveView::clearSelection() {
    selecting = false;
    selX0 = 0;
    selX1 = 0;
}