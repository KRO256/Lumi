#include "Track.h"
#include "WaveLoader.h"

Track::Track() : Track("Track") {}

Track::Track(const std::string& n)
    : name(n), volume(1.0f), pan(0.0f), muted(false), soloed(false),
      playhead(0), playing(false), plugin(nullptr) {}

bool Track::loadWav(const std::string& path) {
    std::vector<float> l, r;
    if(!wave::load(path, l, r)) return false;
    left.swap(l);
    right.swap(r);
    fileName = path;
    playhead = 0;
    playing = false;
    return true;
}

void Track::cut(double startSec, double endSec) {
    if(endSec <= startSec || length() == 0) return;
    size_t a = (size_t)(startSec * (double)kSampleRate);
    size_t b = (size_t)(endSec * (double)kSampleRate);
    if(a >= length()) return;
    if(b > length()) b = length();
    if(b <= a) return;
    playing = false;
    left.erase(left.begin() + a, left.begin() + b);
    right.erase(right.begin() + a, right.begin() + b);
    clampPlayhead();
}

void Track::clear() {
    left.clear();
    right.clear();
    playhead = 0;
    playing = false;
}

void Track::clampPlayhead() {
    if(playhead > length()) playhead = length();
}
