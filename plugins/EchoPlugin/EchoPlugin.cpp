#include "plugin_interface/IAudioPlugin.h"
#include <vector>
#include <algorithm>

// フィードバックエコー。サンプルレートは44100Hz前提(0.3秒遅延)
class EchoPlugin : public IAudioPlugin {
    std::vector<float> bufL, bufR;
    size_t delay;
    size_t pos;
    float feedback;
    float mix;

public:
    EchoPlugin() : delay(13230), pos(0), feedback(0.4f), mix(0.5f) {
        bufL.assign(delay, 0.0f);
        bufR.assign(delay, 0.0f);
    }

    const char* getName() const override { return "Echo"; }

    void reset() override {
        std::fill(bufL.begin(), bufL.end(), 0.0f);
        std::fill(bufR.begin(), bufR.end(), 0.0f);
        pos = 0;
    }

    void process(float* left, float* right, int numSamples) override {
        for(int i = 0; i < numSamples; ++i) {
            float dl = bufL[pos];
            float dr = bufR[pos];
            bufL[pos] = left[i] + dl * feedback;
            bufR[pos] = right[i] + dr * feedback;
            left[i] = left[i] * (1.0f - mix) + dl * mix;
            right[i] = right[i] * (1.0f - mix) + dr * mix;
            ++pos;
            if(pos >= delay) pos = 0;
        }
    }
};

extern "C" {
    IAudioPlugin* createPlugin() { return new EchoPlugin(); }
    void destroyPlugin(IAudioPlugin* p) { delete p; }
}