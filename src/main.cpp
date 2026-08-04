#include "gui/Window.h"
#include "gui/Button.h"
#include "gui/Slider.h"
#include "gui/Label.h"
#include "gui/TextField.h"
#include "gui/WaveView.h"
#include "core/Track.h"
#include "core/AudioEngine.h"
#include "core/PluginManager.h"
#include "core/WaveLoader.h"
#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <cstdio>
#include <cmath>

namespace {
const char* kDemoWav = "assets/demo.wav";

#ifdef _WIN32
const char* kDefaultPlugin = "plugins\\GainPlugin\\GainPlugin.dll";
#elif defined(__APPLE__)
const char* kDefaultPlugin = "plugins/GainPlugin/libGainPlugin.dylib";
#else
const char* kDefaultPlugin = "plugins/GainPlugin/libGainPlugin.so";
#endif

// 初回起動時にデモ用WAV(4秒のコード進行)を生成する
void ensureDemoWav() {
    if(wave::exists(kDemoWav)) return;
    const int rate = 44100;
    const double dur = 4.0;
    const int n = (int)(rate * dur);
    const double pi = 3.14159265358979323846;
    const double freqs[] = { 220.0, 277.18, 329.63, 369.99 };
    std::vector<float> l(n), r(n);
    for(int i = 0; i < n; ++i) {
        double t = (double)i / rate;
        int chord = ((int)(t * 2.0)) % 4; // 0.5秒ごとにコードチェンジ
        double f = freqs[chord];
        double env = 1.0;
        if(t < 0.02) env = t / 0.02;
        if(t > dur - 0.1) env = (dur - t) / 0.1;
        float v = (float)(env * (0.3 * sin(2.0 * pi * f * t) +
                                 0.15 * sin(2.0 * pi * f * 2.0 * t)));
        l[i] = v;
        r[i] = v;
    }
    if(!wave::save(kDemoWav, l, r, rate)) {
        std::cerr << "demo wav save failed" << std::endl;
    }
}
} // namespace

int main(int, char*[]) {
    ensureDemoWav();

    Window win("Lumi DAW Prototype", 980, 640);
    TTF_Font* font = win.getFont();

    // ---- オーディオエンジン ----
    AudioEngine engine;
    if(!engine.init()) {
        std::cerr << "audio init failed" << std::endl;
    }

    // ---- 4本のサンプルトラック ----
    std::vector<Track*> tracks;
    for(int i = 0; i < 4; ++i) {
        Track* t = new Track("Track " + std::to_string(i + 1));
        tracks.push_back(t);
        engine.addTrack(t);
    }
    tracks[0]->loadWav(kDemoWav);

    // ---- プラグインマネージャ(独自形式: dlopen + IAudioPlugin) ----
    PluginManager pm;

    int selected = 0;
    SDL_Color bg = {60,60,180,255};
    SDL_Color fg = {255,255,255,255};

    // ---- ウィジェット生成 ----
    auto makeBtn = [&](int x, int y, int w, int h, const std::string& t) -> Button* {
        Button* b = new Button(x, y, w, h, t, font, bg, fg);
        win.addWidget(std::unique_ptr<Widget>(b));
        return b;
    };
    auto makeField = [&](int x, int y, int w, int h, const std::string& init) -> TextField* {
        TextField* f = new TextField(x, y, w, h, init, font);
        win.addWidget(std::unique_ptr<Widget>(f));
        return f;
    };
    auto makeLabel = [&](int x, int y, const std::string& t, SDL_Color c) -> Label* {
        Label* l = new Label(x, y, t, font, c);
        win.addWidget(std::unique_ptr<Widget>(l));
        return l;
    };
    auto makeSlider = [&](int x, int y, int w, int h, float init) -> Slider* {
        Slider* s = new Slider(x, y, w, h, init);
        win.addWidget(std::unique_ptr<Widget>(s));
        return s;
    };

    // 波形ビュー(右ドラッグで範囲選択)
    WaveView* wv = new WaveView(10, 86, 700, 240, 60.0);
    wv->setEngine(&engine);
    wv->setTrack(tracks[selected]);
    win.setWaveView(wv);

    // ステータス・ラベル
    Label* selectedLabel = makeLabel(170, 54, "Selected: Track 1", {255,220,100,255});
    Label* hintLabel    = makeLabel(10, 336, "Waveform: drag to select, then Cut", {150,150,150,255});
    (void)hintLabel;
    Label* posLabel     = makeLabel(10, 358, "Pos 0.00s / 4.00s", {150,150,150,255});
    Label* statusLabel  = makeLabel(10, 380, "", {200,200,255,255});

    Label* mixerTitle = makeLabel(724, 90, "MIXER", {255,255,255,255});
    (void)mixerTitle;

    // トラック別ミキサー
    std::vector<Slider*> volSliders;
    std::vector<Label*> pluginLabels;
    for(int i = 0; i < 4; ++i) {
        int ly = 96 + i * 58;
        makeLabel(724, ly, tracks[i]->name, {200,200,200,255});
        Slider* vs = makeSlider(800, ly + 20, 160, 16, tracks[i]->volume);
        volSliders.push_back(vs);
        Label* pl = makeLabel(724, ly + 40, "-", {140,255,140,255});
        pluginLabels.push_back(pl);
    }
    makeLabel(724, 96 + 4 * 58 + 10, "Master", {200,200,200,255});
    Slider* masterSlider = makeSlider(800, 96 + 4 * 58 + 30, 160, 16, engine.getMasterVolume());
    masterSlider->onChange = [&](float v) { engine.setMasterVolume(v); };

    // トラック選択
    std::function<void(int)> selectTrack = [&](int i) {
        selected = i;
        wv->setTrack(tracks[i]);
        selectedLabel->setText("Selected: " + tracks[i]->name);
        for(int k = 0; k < 4; ++k) {
            volSliders[k]->setValue(tracks[k]->volume);
            pluginLabels[k]->setText(tracks[k]->plugin ? tracks[k]->plugin->getName() : "-");
        }
    };

    // ボタン
    Button* playBtn = makeBtn(10, 10, 64, 30, "Play");
    playBtn->onClick = [&]() {
        if(tracks[selected]->length() > 0) engine.setPlaying(tracks[selected], true);
    };
    Button* stopBtn = makeBtn(80, 10, 64, 30, "Stop");
    stopBtn->onClick = [&]() { engine.stopAll(); };

    Button* cutBtn = makeBtn(10, 48, 64, 30, "Cut");
    cutBtn->onClick = [&]() {
        double s = 0.0, e = 0.0;
        if(wv->getSelection(s, e)) {
            engine.setPlaying(tracks[selected], false);
            tracks[selected]->cut(s, e);
            wv->refresh();
            wv->clearSelection();
            char buf[96];
            snprintf(buf, sizeof(buf), "Cut %.2fs - %.2fs", s, e);
            statusLabel->setText(buf);
        }
    };
    Button* clearBtn = makeBtn(80, 48, 80, 30, "Clear");
    clearBtn->onClick = [&]() {
        engine.setPlaying(tracks[selected], false);
        tracks[selected]->clear();
        wv->refresh();
        wv->clearSelection();
        statusLabel->setText("Track cleared");
    };

    // WAV読み込み
    TextField* wavField = makeField(190, 10, 240, 30, kDemoWav);
    Button* loadBtn = makeBtn(436, 10, 90, 30, "Load WAV");
    loadBtn->onClick = [&]() {
        Track* t = tracks[selected];
        if(t->loadWav(wavField->getText())) {
            engine.setPlaying(t, false);
            wv->setTrack(t);
            statusLabel->setText("Loaded: " + wavField->getText());
        } else {
            statusLabel->setText("Load failed: " + wavField->getText());
        }
    };

    // プラグイン読み込み(選択中トラックに挿入)
    TextField* pluginField = makeField(590, 10, 220, 30, kDefaultPlugin);
    Button* plugBtn = makeBtn(816, 10, 110, 30, "Load Plugin");
    plugBtn->onClick = [&]() {
        if(pm.loadPlugin(pluginField->getText())) {
            engine.setPlaying(tracks[selected], false);
            tracks[selected]->plugin = pm.lastPlugin();
            pluginLabels[selected]->setText(tracks[selected]->plugin->getName());
            statusLabel->setText(std::string("Plugin: ") + tracks[selected]->plugin->getName());
        } else {
            statusLabel->setText("Plugin load failed: " + pluginField->getText());
        }
    };

    // ボリュームスライダー(クリックでトラック選択も行う)
    for(int i = 0; i < 4; ++i) {
        int idx = i;
        volSliders[i]->onChange = [&, idx](float v) {
            tracks[idx]->volume = v;
            selectTrack(idx);
        };
    }

    // 起動時にGainPluginをトラック1に挿入しておく
    if(pm.loadPlugin(kDefaultPlugin)) {
        tracks[0]->plugin = pm.lastPlugin();
        pluginLabels[0]->setText(tracks[0]->plugin->getName());
        statusLabel->setText(std::string("Plugin: ") + tracks[0]->plugin->getName());
    } else {
        statusLabel->setText("Plugin load failed: " + std::string(kDefaultPlugin));
    }

    // 毎フレームの再生位置表示
    win.onFrame = [&]() {
        Track* t = tracks[selected];
        char buf[96];
        snprintf(buf, sizeof(buf), "Pos %.2fs / %.2fs",
                 (double)engine.getPlayhead(t) / (double)Track::kSampleRate,
                 t->durationSec());
        posLabel->setText(buf);
    };

    win.run();

    engine.shutdown();
    pm.unloadAll();
    delete wv;
    for(size_t i = 0; i < tracks.size(); ++i) delete tracks[i];
    return 0;
}