#pragma once
#include <SDL.h>
#include <vector>
#include <mutex>
#include <cmath>
#include "Track.h"

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    bool init();
    void shutdown();

    void addTrack(Track* t);

    void setMasterVolume(float v);
    float getMasterVolume() const { return masterVolume; }
    void setMasterPan(float p) { masterPan = p; }
    float getMasterPan() const { return masterPan; }

    void setTrackVolume(Track* t, float v);
    void setTrackPan(Track* t, float p);
    void setTrackMuted(Track* t, bool m);
    void setTrackSoloed(Track* t, bool s);

    size_t getPlayhead(const Track* t) const;
    void setPlaying(Track* t, bool playing);
    void seek(Track* t, size_t samplePos);
    void stopAll();

    void setClick(bool on, double bpm);
    bool isClickOn() const { return clickOn; }
    double getClickBpm() const { return clickBpm; }

    float getTrackLevel(size_t index) const;
    float getMasterLevel() const { return masterLevel; }

    static void audioCallback(void* userdata, Uint8* stream, int len);
    void fill(Uint8* stream, int len);

private:
    SDL_AudioDeviceID dev;
    SDL_AudioSpec obtained;
    std::vector<Track*> tracks;
    std::vector<float> mixL, mixR;
    std::vector<float> tmpL, tmpR;
    float masterVolume;
    float masterPan;

    bool clickOn;
    double clickBpm;
    size_t clickPos;
    int beatCount;

    std::vector<float> trackLevel;
    float masterLevel;

    mutable std::mutex mtx;
};
