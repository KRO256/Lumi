#include "WaveLoader.h"
#include <fstream>
#include <cstring>
#include <cstdint>

namespace wave {

namespace {

inline uint16_t rd16(const unsigned char* p) {
    return (uint16_t)(p[0] | (p[1] << 8));
}

inline uint32_t rd32(const unsigned char* p) {
    return (uint32_t)(p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24));
}

inline void wr16(unsigned char* p, uint16_t v) {
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
}

inline void wr32(unsigned char* p, uint32_t v) {
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
    p[2] = (unsigned char)((v >> 16) & 0xFF);
    p[3] = (unsigned char)((v >> 24) & 0xFF);
}

bool readAll(const std::string& path, std::vector<unsigned char>& out) {
    std::ifstream f(path.c_str(), std::ios::binary);
    if(!f) return false;
    f.seekg(0, std::ios::end);
    std::streamoff sz = f.tellg();
    if(sz <= 0) return false;
    f.seekg(0);
    out.resize((size_t)sz);
    f.read(reinterpret_cast<char*>(out.data()), sz);
    return !f.bad();
}

} // namespace

bool exists(const std::string& path) {
    std::ifstream f(path.c_str(), std::ios::binary);
    return f.good();
}

bool load(const std::string& path, std::vector<float>& left, std::vector<float>& right) {
    std::vector<unsigned char> buf;
    if(!readAll(path, buf)) return false;
    if(buf.size() < 12 || memcmp(buf.data(), "RIFF", 4) != 0 ||
       memcmp(buf.data() + 8, "WAVE", 4) != 0) {
        return false;
    }

    uint16_t fmtTag = 0, fmtChannels = 0, fmtBits = 0;
    size_t dataOff = 0, dataLen = 0;

    size_t pos = 12;
    while(pos + 8 <= buf.size()) {
        uint32_t cid = rd32(buf.data() + pos);
        uint32_t clen = rd32(buf.data() + pos + 4);
        size_t body = pos + 8;
        if(cid == 0x20746D66u) {          // 'fmt '
            fmtTag = rd16(buf.data() + body);
            fmtChannels = rd16(buf.data() + body + 2);
            fmtBits = rd16(buf.data() + body + 14);
        } else if(cid == 0x61746164u) {   // 'data'
            dataOff = body;
            dataLen = clen;
        }
        pos = body + clen + (clen & 1);
    }

    if(fmtChannels == 0 || dataLen == 0) return false;

    size_t bytesPerSample = fmtBits / 8;
    if(bytesPerSample == 0) bytesPerSample = 1;

    left.clear();
    right.clear();
    size_t frames = dataLen / (bytesPerSample * (size_t)fmtChannels);
    left.reserve(frames);
    right.reserve(frames);

    for(size_t i = 0; i < frames; ++i) {
        const unsigned char* p = buf.data() + dataOff +
                                 i * bytesPerSample * (size_t)fmtChannels;
        float l = 0.0f, r = 0.0f;
        if(fmtTag == 3) { // 32bit float
            memcpy(&l, p, 4);
            memcpy(&r, p + bytesPerSample, 4);
        } else if(fmtBits == 16) {
            l = (float)(int16_t)rd16(p) / 32768.0f;
            r = (float)(int16_t)rd16(p + bytesPerSample) / 32768.0f;
        } else if(fmtBits == 24) {
            int32_t sl = (int32_t)((p[0] << 8) | (p[1] << 16) | (p[2] << 24));
            int32_t sr = (int32_t)((p[3] << 8) | (p[4] << 16) | (p[5] << 24));
            l = (float)(sl >> 8) / 8388608.0f;
            r = (float)(sr >> 8) / 8388608.0f;
        } else { // 8bit unsigned PCM
            l = ((int)p[0] - 128) / 128.0f;
            r = ((int)p[bytesPerSample] - 128) / 128.0f;
        }
        if(fmtChannels == 1) r = l;
        left.push_back(l);
        right.push_back(r);
    }
    return true;
}

bool save(const std::string& path, const std::vector<float>& left,
          const std::vector<float>& right, int sampleRate) {
    size_t frames = left.size();
    uint32_t dataBytes = (uint32_t)(frames * 4);
    uint32_t riffSize = 36 + dataBytes;

    std::ofstream f(path.c_str(), std::ios::binary);
    if(!f) return false;

    unsigned char h[44];
    memcpy(h, "RIFF", 4);
    wr32(h + 4, riffSize);
    memcpy(h + 8, "WAVE", 4);
    memcpy(h + 12, "fmt ", 4);
    wr32(h + 16, 16);                 // fmt chunk size
    wr16(h + 20, 1);                  // PCM
    wr16(h + 22, 2);                  // stereo
    wr32(h + 24, (uint32_t)sampleRate);
    wr32(h + 28, (uint32_t)sampleRate * 4); // byte rate
    wr16(h + 32, 4);                  // block align
    wr16(h + 34, 16);                 // bits
    memcpy(h + 36, "data", 4);
    wr32(h + 40, dataBytes);
    f.write((const char*)h, 44);

    for(size_t i = 0; i < frames; ++i) {
        float l = left[i];
        float r = (i < right.size()) ? right[i] : left[i];
        if(l > 1.0f) l = 1.0f; else if(l < -1.0f) l = -1.0f;
        if(r > 1.0f) r = 1.0f; else if(r < -1.0f) r = -1.0f;
        unsigned char s[4];
        wr16(s, (uint16_t)(int16_t)(l * 32767.0f));
        wr16(s + 2, (uint16_t)(int16_t)(r * 32767.0f));
        f.write((const char*)s, 4);
    }
    return f.good();
}

} // namespace wave
