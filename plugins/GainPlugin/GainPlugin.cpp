#include "plugin_interface/IAudioPlugin.h"

class GainPlugin : public IAudioPlugin {
    float gain = 1.0f;
public:
    const char* getName() const override { return "Gain"; }
    void process(float* left, float* right, int numSamples) override {
        for(int i=0; i<numSamples; ++i) {
            left[i]  *= gain;
            right[i] *= gain;
        }
    }
};

extern "C" {
    IAudioPlugin* createPlugin() {
        return new GainPlugin();
    }
    void destroyPlugin(IAudioPlugin* p) {
        delete p;
    }
}