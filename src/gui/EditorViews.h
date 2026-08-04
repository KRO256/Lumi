#pragma once
#include "View.h"

// 各種エディタウィンドウの共通部(メニュー+ツールバー+インフォライン)
class EditorView : public View {
public:
    const char* title;
    bool play, rec;
    double playBar;

    EditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l,
               const char* t);

    void draw(SDL_Renderer* renderer) override;
    bool handleEvent(const SDL_Event& e) override;
    virtual void drawContent(SDL_Renderer* r) = 0;

    // 共通ツールバー(タイトル+ポップアップ+ミニトランスポート)
    void drawToolbar(SDL_Renderer* r, const char* popups[], int count);
    // テーブル共通描画
    void drawTable(SDL_Renderer* r, const char* header[], int hCount,
                   const char** rows, int rowCount, int colCount);
    // スタッフ/譜表
    void drawStaff(SDL_Renderer* r, int x, int y, int w, int bars);
    void drawTrebleClef(SDL_Renderer* r, int cx, int cy, int h);
    void drawNote(SDL_Renderer* r, int x, int y, bool filled);

private:
    enum { CID_STOP, CID_PLAY, CID_REC };
    struct Hot { SDL_Rect rc; int id; };
    std::vector<Hot> hot;
};

// Piano Roll
class PianoRollView : public EditorView {
public:
    PianoRollView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Score
class ScoreView : public EditorView {
public:
    ScoreView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Hyper Editor
class HyperView : public EditorView {
public:
    HyperView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Event List
class EventListView : public EditorView {
public:
    EventListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Marker List
class MarkerListView : public EditorView {
public:
    MarkerListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Tempo List
class TempoListView : public EditorView {
public:
    TempoListView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Transform
class TransformView : public EditorView {
public:
    TransformView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Sample Editor
class SampleEditorView : public EditorView {
public:
    SampleEditorView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};

// Environment
class EnvironmentView : public EditorView {
public:
    EnvironmentView(int w, int h, TTF_Font* s, TTF_Font* m, TTF_Font* l);
    void drawContent(SDL_Renderer* r) override;
};