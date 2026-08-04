#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <string>

// Logic Pro 9風の配色パレットと描画ヘルパ
namespace theme {

// ---- パレット ----
extern const SDL_Color kMenuTop, kMenuBottom;     // メニューバー
extern const SDL_Color kBarTop, kBarBottom;       // トランスポート/ツールバー
extern const SDL_Color kPanelTop, kPanelBottom;   // インスペクタ等のパネル
extern const SDL_Color kRulerTop, kRulerBottom;   // ルーラー
extern const SDL_Color kTrackHeaderTop, kTrackHeaderBottom;
extern const SDL_Color kArrangeBg;                // アレンジグリッド背景
extern const SDL_Color kGridBeat, kGridBar, kGridMajor;
extern const SDL_Color kLcdBg;                    // LCD黒地
extern const SDL_Color kLcdText, kLcdRed, kLcdAmber, kLcdDim;
extern const SDL_Color kBtnTop, kBtnBottom;       // ダークボタン
extern const SDL_Color kBtnPressedTop, kBtnPressedBottom;
extern const SDL_Color kLedRed, kLedGreen, kLedYellow, kLedBlue;
extern const SDL_Color kTextLight, kTextMid, kTextDark;
extern const SDL_Color kStripTop, kStripBottom;   // ミキサー・ストリップ(ライトグレー)
extern const SDL_Color kStripSelTop, kStripSelBottom;
extern const SDL_Color kRegionTop, kRegionBottom; // オーディオリージョン(青)
extern const SDL_Color kMidiRegionTop, kMidiRegionBottom;
extern const SDL_Color kInfoBgTop, kInfoBgBottom; // インフォライン

// ---- 描画ヘルパ ----
void fillRect(SDL_Renderer* r, int x, int y, int w, int h, const SDL_Color& c);
void fillRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& c);
void drawRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& c);
void hline(SDL_Renderer* r, int x0, int x1, int y, const SDL_Color& c);
void vline(SDL_Renderer* r, int x, int y0, int y1, const SDL_Color& c);

// 縦方向グラデーション塗り
void gradRect(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& top, const SDL_Color& bot);
// 角丸長方形(塗り)
void fillRoundRect(SDL_Renderer* r, const SDL_Rect& rc, int radius, const SDL_Color& c);
// ベベル付きダークボタン風(押下状態を反転させる)
void bevelBtn(SDL_Renderer* r, const SDL_Rect& rc, bool pressed);
// 円(塗り)
void fillCircle(SDL_Renderer* r, int cx, int cy, int rad, const SDL_Color& c);
// 円周(描画)
void drawCircle(SDL_Renderer* r, int cx, int cy, int rad, const SDL_Color& c);

// テキスト描画(center/right 指定可能)
void text(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
          const SDL_Color& c, bool center = false, bool right = false);
// LCD風ドット文字
void lcdText(SDL_Renderer* r, TTF_Font* f, const std::string& s, int x, int y,
             const SDL_Color& c, bool right = false);
// テキスト幅
int textW(TTF_Font* f, const std::string& s);
int textH(TTF_Font* f);

// 角丸を持つLCDなどの外枠
void lcdFrame(SDL_Renderer* r, const SDL_Rect& rc);
// メタル風パネル背景(細い横線でブラシメタル調)
void metalPanel(SDL_Renderer* r, const SDL_Rect& rc, const SDL_Color& top, const SDL_Color& bot);

// 選択状態の角丸ハイライト
void selectedGlow(SDL_Renderer* r, const SDL_Rect& rc, int radius);

} // namespace theme
