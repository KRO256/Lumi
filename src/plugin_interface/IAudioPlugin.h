#pragma once
#include <string>

// すべてのプラグインが実装するインターフェース
class IAudioPlugin {
public:
    virtual ~IAudioPlugin() = default;
    virtual const char* getName() const = 0;
    virtual void process(float* left, float* right, int numSamples) = 0;
    // 状態をクリアする(トラックの再生開始・停止時に呼ばれる)
    virtual void reset() {}
    // パラメータ操作用に後で追加
};

// プラグインのエントリポイント
extern "C" {
    typedef IAudioPlugin* (*CreatePluginFunc)();
    typedef void (*DestroyPluginFunc)(IAudioPlugin*);
}