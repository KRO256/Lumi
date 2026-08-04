#pragma once
#include "View.h"
#include "WaveView.h"
#include "core/Project.h"

class EditorView : public View {
public:
    const char* title;
    Project* proj;
    bool rec;

    EditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l,
               const char* t, Project* p);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    virtual void drawContent(SDL_Renderer* r) = 0;

    void drawToolbar(SDL_Renderer* r, const char* popups[], int count);

private:
    enum { CID_STOP, CID_PLAY, CID_REC };
    struct Hot { SDL_Rect rc; int id; };
    std::vector<Hot> hot;
};

class PianoRollView : public EditorView {
public:
    PianoRollView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class ScoreView : public EditorView {
public:
    ScoreView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class HyperView : public EditorView {
public:
    HyperView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class EventListView : public EditorView {
public:
    EventListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class MarkerListView : public EditorView {
public:
    MarkerListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class TempoListView : public EditorView {
public:
    TempoListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class TransformView : public EditorView {
public:
    TransformView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};

class SampleEditorView : public EditorView {
public:
    SampleEditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
    bool handleEvent(const SDL_Event& e) override;

    WaveView waveView;
    int pathFieldX, pathFieldY, pathFieldW, pathFieldH;
    int loadBtnX, loadBtnY, loadBtnW, loadBtnH;
    int cutBtnX, cutBtnY, cutBtnW, cutBtnH;
    int clearBtnX, clearBtnY, clearBtnW, clearBtnH;

    std::string samplePath;

    void refreshWaveform();
};

class EnvironmentView : public EditorView {
public:
    EnvironmentView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l, Project* p);
    void drawContent(SDL_Renderer* r) override;
};
