#pragma once
#include <string>
#include <vector>

namespace wave {
    // WAV (RIFF) を読み込み、float の左右チャンネルに変換する
    // 対応: 8/16/24bit PCM, 32bit float、モノラル/ステレオ
    bool load(const std::string& path, std::vector<float>& left, std::vector<float>& right);

    // 16bitステレオPCMとして保存する
    bool save(const std::string& path, const std::vector<float>& left,
              const std::vector<float>& right, int sampleRate);

    bool exists(const std::string& path);
}
