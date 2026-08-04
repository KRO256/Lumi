#pragma once
#include "AudioEngine.h"
#include "Track.h"
#include "PluginManager.h"
#include <string>

class Project {
public:
    static const int kSampleRate = 44100;

    AudioEngine engine;
    PluginManager plugins;
    Track track;

    double bpm;
    bool playing;

    Project();
    ~Project();

    bool initAudio();
    void shutdownAudio();

    bool loadSample(const std::string& path);
    void play();
    void stop();

    void setBpm(double b);
    double samplesPerBeat() const;
    double samplesPerBar() const;
    double barLengthSec() const;
    double positionSec() const;
    double durationSec() const;

    int currentBar() const;
    int currentBeat() const;
    int currentTick() const;

    size_t trackIndex() const;

private:
    std::string basename(const std::string& path) const;
};
