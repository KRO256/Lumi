#pragma once
#include <string>
#include <vector>
#include "plugin_interface/IAudioPlugin.h"

// 1本のサンプルトラック。floatステレオでサンプルを保持する
class Track {
public:
    static const size_t kSampleRate = 44100;

    std::string name;
    std::string fileName;           // 読み込んだサンプルのファイル名(表示用)
    std::vector<float> left, right; // モノラルでも左右両方に入れる
    float volume;                   // 0.0〜1.0
    float pan;                      // -1.0(左) 〜 1.0(右)
    bool muted;                     // ミュート
    bool soloed;                    // ソロ
    size_t playhead;                // 再生位置(samples)
    bool playing;
    IAudioPlugin* plugin;           // トラック挿入エフェクト(PluginManager所有、自分では消さない)

    Track();
    explicit Track(const std::string& name);

    bool loadWav(const std::string& path);
    size_t length() const { return left.size(); }
    double durationSec() const { return (double)length() / (double)kSampleRate; }

    // 最小オーディオ編集: 範囲を削除(カット)
    void cut(double startSec, double endSec);
    void clear();

private:
    void clampPlayhead();
};
