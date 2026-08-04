#include "Project.h"
#include <algorithm>
#include <cmath>
#include <iostream>

Project::Project()
    : bpm(120.0), playing(false) {
    track.name = "Audio 1";
}

Project::~Project() {
    shutdownAudio();
}

bool Project::initAudio() {
    if(!engine.init()) return false;
    engine.addTrack(&track);
    return true;
}

void Project::shutdownAudio() {
    engine.stopAll();
    engine.shutdown();
}

bool Project::loadSample(const std::string& path) {
    if(!track.loadWav(path)) {
        std::cerr << "Project: Failed to load " << path << std::endl;
        return false;
    }
    engine.setClick(true, bpm);
    return true;
}

void Project::play() {
    if(playing) {
        stop();
        return;
    }
    if(track.length() == 0) return;
    if(track.playhead >= track.length()) track.playhead = 0;
    engine.setPlaying(&track, true);
    playing = true;
    engine.setClick(true, bpm);
}

void Project::stop() {
    engine.stopAll();
    playing = false;
}

void Project::setBpm(double b) {
    if(b < 40.0) b = 40.0;
    if(b > 300.0) b = 300.0;
    bpm = b;
    if(playing) engine.setClick(true, bpm);
}

double Project::samplesPerBeat() const {
    return (60.0 / bpm) * (double)kSampleRate;
}

double Project::samplesPerBar() const {
    return samplesPerBeat() * 4.0;
}

double Project::barLengthSec() const {
    return 4.0 * 60.0 / bpm;
}

double Project::positionSec() const {
    return (double)engine.getPlayhead(&track) / (double)kSampleRate;
}

double Project::durationSec() const {
    return track.durationSec();
}

int Project::currentBar() const {
    double pos = (double)engine.getPlayhead(&track);
    return (int)(pos / samplesPerBar()) + 1;
}

int Project::currentBeat() const {
    double pos = (double)engine.getPlayhead(&track);
    double spb = samplesPerBeat();
    double spBar = samplesPerBar();
    return (int)((pos - (int)(pos / spBar) * spBar) / spb) + 1;
}

int Project::currentTick() const {
    double pos = (double)engine.getPlayhead(&track);
    double spb = samplesPerBeat();
    double spBar = samplesPerBar();
    double beatFrac = (pos - (int)(pos / spBar) * spBar) / spb;
    return (int)((beatFrac - (int)beatFrac) * 240.0) + 1;
}

size_t Project::trackIndex() const {
    return 0;
}

std::string Project::basename(const std::string& path) const {
    size_t lastSlash = path.find_last_of("/\\");
    if(lastSlash != std::string::npos)
        return path.substr(lastSlash + 1);
    return path;
}
