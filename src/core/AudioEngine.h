#pragma once
#include <SDL.h>
#include <vector>
#include <mutex>
#include "Track.h"

// 低スペック向けの軽量オーディオエンジン。
// SDL2のプル型コールバックでトラックをミキシングする。
// 再生中はメモリ確保しない(スクラッチバッファはinitで確保)。
class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    bool init();      // SDLオーディオデバイスを開く(44100Hz/ステレオ/F32)
    void shutdown();

    void addTrack(Track* t);
    void setMasterVolume(float v);
    float getMasterVolume() const { return masterVolume; }

    size_t getPlayhead(const Track* t) const;
    void setPlaying(Track* t, bool playing);
    void stopAll();

    static void audioCallback(void* userdata, Uint8* stream, int len);
    void fill(Uint8* stream, int len);

private:
    SDL_AudioDeviceID dev;
    SDL_AudioSpec obtained;
    std::vector<Track*> tracks;
    std::vector<float> mixL, mixR;  // ミックスバッファ
    std::vector<float> tmpL, tmpR;  // トラック毎の一時バッファ(プラグイン処理用)
    float masterVolume;
    mutable std::mutex mtx;
};
