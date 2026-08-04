#include "AudioEngine.h"
#include <iostream>
#include <cstring>

AudioEngine::AudioEngine() : dev(0), masterVolume(1.0f) {
    SDL_zero(obtained);
}

AudioEngine::~AudioEngine() {
    shutdown();
}

bool AudioEngine::init() {
    if(SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        std::cerr << "AudioEngine: SDL audio init failed: "
                  << SDL_GetError() << std::endl;
        return false;
    }
    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = 44100;
    want.format = AUDIO_F32SYS;
    want.channels = 2;
    want.samples = 512;
    want.callback = AudioEngine::audioCallback;
    want.userdata = this;

    dev = SDL_OpenAudioDevice(nullptr, 0, &want, &obtained, 0);
    if(!dev) {
        std::cerr << "AudioEngine: " << SDL_GetError() << std::endl;
        return false;
    }

    size_t frames = (size_t)obtained.samples;
    mixL.assign(frames, 0.0f);
    mixR.assign(frames, 0.0f);
    tmpL.assign(frames, 0.0f);
    tmpR.assign(frames, 0.0f);

    SDL_PauseAudioDevice(dev, 0); // 再生開始
    return true;
}

void AudioEngine::shutdown() {
    if(dev) {
        SDL_CloseAudioDevice(dev);
        dev = 0;
    }
}

void AudioEngine::addTrack(Track* t) {
    std::lock_guard<std::mutex> lock(mtx);
    tracks.push_back(t);
}

void AudioEngine::setMasterVolume(float v) {
    masterVolume = v;
}

size_t AudioEngine::getPlayhead(const Track* t) const {
    std::lock_guard<std::mutex> lock(mtx);
    return t->playhead;
}

void AudioEngine::setPlaying(Track* t, bool p) {
    std::lock_guard<std::mutex> lock(mtx);
    if(p) {
        if(t->length() == 0) return;
        if(t->playhead >= t->length()) t->playhead = 0;
        if(t->plugin) t->plugin->reset();
    }
    t->playing = p;
}

void AudioEngine::stopAll() {
    std::lock_guard<std::mutex> lock(mtx);
    for(size_t i = 0; i < tracks.size(); ++i) {
        tracks[i]->playing = false;
        tracks[i]->playhead = 0;
        if(tracks[i]->plugin) tracks[i]->plugin->reset();
    }
}

void AudioEngine::audioCallback(void* userdata, Uint8* stream, int len) {
    static_cast<AudioEngine*>(userdata)->fill(stream, len);
}

void AudioEngine::fill(Uint8* stream, int len) {
    int bps = SDL_AUDIO_BITSIZE(obtained.format) / 8;
    int ch = obtained.channels;
    int frames = len / (ch * bps);
    if(frames <= 0) return;

    std::lock_guard<std::mutex> lock(mtx);
    std::fill(mixL.begin(), mixL.end(), 0.0f);
    std::fill(mixR.begin(), mixR.end(), 0.0f);

    for(size_t ti = 0; ti < tracks.size(); ++ti) {
        Track* t = tracks[ti];
        if(!t->playing || t->length() == 0) continue;

        size_t idx = t->playhead;
        size_t n = 0;
        while(n < (size_t)frames && idx < t->length()) {
            tmpL[n] = t->left[idx];
            tmpR[n] = t->right[idx];
            ++idx;
            ++n;
        }
        if(n > 0 && t->plugin) {
            t->plugin->process(tmpL.data(), tmpR.data(), (int)n);
        }
        float gL = t->volume * (t->pan > 0.0f ? 1.0f - t->pan : 1.0f);
        float gR = t->volume * (t->pan < 0.0f ? 1.0f + t->pan : 1.0f);
        for(size_t i = 0; i < n; ++i) {
            mixL[i] += tmpL[i] * gL;
            mixR[i] += tmpR[i] * gR;
        }
        t->playhead = idx;
        if(idx >= t->length()) t->playing = false;
    }

    if(obtained.format == AUDIO_F32SYS) {
        float* out = reinterpret_cast<float*>(stream);
        for(int i = 0; i < frames; ++i) {
            out[i * 2] = mixL[i] * masterVolume;
            out[i * 2 + 1] = mixR[i] * masterVolume;
        }
    } else {
        Sint16* out = reinterpret_cast<Sint16*>(stream);
        for(int i = 0; i < frames; ++i) {
            float l = mixL[i] * masterVolume;
            float r = mixR[i] * masterVolume;
            if(l > 1.0f) l = 1.0f; else if(l < -1.0f) l = -1.0f;
            if(r > 1.0f) r = 1.0f; else if(r < -1.0f) r = -1.0f;
            out[i * 2] = (Sint16)(l * 32767.0f);
            out[i * 2 + 1] = (Sint16)(r * 32767.0f);
        }
    }
}
