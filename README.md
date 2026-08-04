# Lumi - light DAW prototype

低スペック端末向けの軽量DAW。SDL2のみで動く(アセットもSDL2_ttfで描画)。
C++11のみを使用。

## How to build:
mkdir build && cd build
cmake ..
make
./Lumi

ビルド時にassets/がbuild/へコピーされる。

## Features
- 1本のオーディオトラック(WAV読み込み: 8/16/24bit PCM, 32bit float)
- サンプル編集: 波形上をドラッグで範囲選択 → Cut で削除、Clear で全消去
- ミキサー: トラック別ボリューム/パン + マスターボリューム/パン
- メトロノーム: BPMに同期したクリック音(Downbeat強調)
- BPM: ドラッグでテンポ調整(40-300BPM)、リアルタイム表示
- リアルタイム再生位置表示(Bar.Beat.Tick)
- ドラッグ＆ドロップでWAVファイルをロード
- プラグイン: dlopen形式の独自プラグインをトラックに挿入
  - 起動時に plugins/GainPlugin をトラック1へ自動挿入
  - プラグインパス欄に入力して Load Plugin で任意のプラグインを挿入
    (例: EchoPlugin なら plugins/EchoPlugin/libEchoPlugin.dylib)

## キー操作
- 1: Arrange   x: Mixer     p: Piano Roll  s: Score
- h: Hyper     e: Event     m: Marker      t: Tempo
- f: Transform a: Sample    n: Environment
- Space: 再生/停止

## プラグインの作り方
IAudioPlugin (src/plugin_interface/IAudioPlugin.h) を実装し、
createPlugin/destroyPlugin を extern "C" でエクスポートした共有ライブラリ。
例: plugins/GainPlugin, plugins/EchoPlugin

## 動作環境
- macOS / Linux / Windows (WindowsはLoadLibrary, 他はdlopen)
- C++11 のみ使用 (Snow Leopard向けのツールチェーンでコンパイル可能なコード)
- サンプルレートは44100Hz固定
