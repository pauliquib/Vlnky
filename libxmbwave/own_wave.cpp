// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

#include "own_wave.hpp"

#include <algorithm>
#include <cmath>

namespace xmb {
namespace {

constexpr double kPi = 3.14159265358979323846;

struct OwnWaveShape {
    const char *name;
    int uCount;
    double width, amplitude, twist, frequency, phase;
    float color[3];
    float alpha;
};

constexpr OwnWaveShape kShapes[] = {
    {"blue", 26, 50, 24, 1.25, 1.05, 0.4, {0.34f, 0.70f, 1.00f}, 0.72f},
    {"violet", 30, 46, 26, 1.90, 1.20, 1.7, {0.66f, 0.44f, 1.00f}, 0.70f},
    {"orange", 34, 30, 34, 2.60, 1.50, 2.6, {1.00f, 0.60f, 0.30f}, 0.72f},
};

constexpr int kVCount = 9;
constexpr int kPhases = 16;       // key shapes per loop
constexpr int kKeysPerPhase = 8;  // samples of the blending curve between two key shapes
constexpr float kLoopFrames = 2700.f; // 90 s at 30 fps
constexpr int kTexSize = 128;

// One key shape. Every term contains a whole multiple of phi, so phi = 2*pi closes the loop.
void addShape(const OwnWaveShape &p, double phi, std::vector<float> &ctrl)
{
    for (int j = 0; j < kVCount; ++j) {
        const double t = 2.0 * j / (kVCount - 1) - 1.0;
        for (int i = 0; i < p.uCount; ++i) {
            const double x = -330.0 + 660.0 * i / (p.uCount - 1);
            const double s = x / 480.0 * 2.0 * kPi * p.frequency;
            const double y0 = p.amplitude * (std::sin(s * 0.8 + p.phase - phi) + 0.42 * std::sin(s * 1.9 + p.phase * 2.3 - 2.0 * phi)) + 6.0;
            const double z0 = 26.0 * std::sin(s * 0.6 + 1.1 - phi);
            const double tw = p.twist * (0.8 * std::sin(s * 0.55 + p.phase * 0.7 + phi) + 0.45 * std::sin(s * 1.3 + 0.4 - phi));
            const double w = p.width * (1.0 + 0.38 * std::sin(s * 0.9 + 2.2 - phi));
            // S-shaped cross section, rotated about the long axis
            const double a = t * w;
            const double b = 0.34 * w * std::sin(kPi * t * 1.1 + s * 0.7 - phi);
            ctrl.push_back(float(x + 7.0 * std::sin(3.0 * t + s - phi)));
            ctrl.push_back(float(y0 + a * std::cos(tw) - b * std::sin(tw) - 4.0));
            ctrl.push_back(float(z0 + a * std::sin(tw) + b * std::cos(tw)));
        }
    }
}

// Clamped uniform cubic knot vector: count + 4 knots.
std::vector<float> clampedKnots(int count)
{
    std::vector<float> k(3, 0.f);
    const int inner = count - 2;
    for (int i = 0; i < inner; ++i)
        k.push_back(float(i) / float(inner - 1));
    k.insert(k.end(), 3, 1.f);
    return k;
}

// Reflection map addressed by the view-space normal (u, v), top row = +y.
void makeReflectionMap(PspWave &out)
{
    const auto bump = [](double x, double mean, double sigma) {
        const double d = (x - mean) / sigma;
        return std::exp(-d * d);
    };
    constexpr double tint[3] = {0.86, 0.94, 1.0};
    out.texW = out.texH = kTexSize;
    out.rgba.resize(size_t(kTexSize) * size_t(kTexSize) * 4);
    uint8_t *px = out.rgba.data();
    for (int y = 0; y < kTexSize; ++y) {
        const double v = 1.0 - 2.0 * y / (kTexSize - 1);
        for (int x = 0; x < kTexSize; ++x) {
            const double u = 2.0 * x / (kTexSize - 1) - 1.0;
            const double lum = 0.10 + 0.95 * bump(v, 0.62, 0.17) * (1.0 - 0.45 * u * u)
                + 0.55 * bump(v, -0.30, 0.10) * bump(u, 0.35, 0.75)
                + 0.40 * bump(std::hypot(u, v), 0.96, 0.10) + 0.16 * bump(v, 0.05, 0.5);
            for (int c = 0; c < 3; ++c)
                *px++ = uint8_t(std::lround(std::clamp(lum, 0.0, 1.0) * tint[c] * 255.0));
            *px++ = 255;
        }
    }
}

} // namespace

bool isOwnWavePath(const std::string &path)
{
    return path.rfind(kOwnWavePrefix, 0) == 0;
}

PspWaveLoadResult makeOwnWave(const std::string &name, PspWave &out)
{
    PspWaveLoadResult res;
    const size_t slash = name.find('/');
    const std::string shapeName = name.substr(0, slash);
    const bool white = slash != std::string::npos && name.substr(slash) == "/white";
    const auto *shape = std::find_if(std::begin(kShapes), std::end(kShapes),
                                     [&](const OwnWaveShape &s) { return shapeName == s.name; });
    if (shape == std::end(kShapes) || (slash != std::string::npos && !white)) {
        res.error = "unknown built-in wave " + name;
        return res;
    }

    PspWave wave;
    wave.uCount = shape->uCount;
    wave.vCount = kVCount;
    wave.morphCount = kPhases;
    wave.ctrl.reserve(size_t(kPhases) * size_t(kVCount) * size_t(shape->uCount) * 3);
    for (int k = 0; k < kPhases; ++k)
        addShape(*shape, 2.0 * kPi * k / kPhases, wave.ctrl);
    wave.knotsU = clampedKnots(wave.uCount);
    wave.knotsV = clampedKnots(wave.vCount);

    // Periodic uniform cubic B-spline over the key shapes: at most four are blended at a time and
    // the speed is continuous everywhere, including the end of the loop.
    wave.frameStart = 0.f;
    wave.frameEnd = kLoopFrames;
    wave.frameRate = 30.f;
    wave.morphTrack.dims = kPhases;
    constexpr int keys = kPhases * kKeysPerPhase;
    for (int n = 0; n <= keys; ++n) {
        wave.morphTrack.times.push_back(kLoopFrames * float(n) / float(keys));
        std::vector<float> w(size_t(kPhases), 0.f);
        const int seg = (n / kKeysPerPhase) % kPhases;
        const float t = float(n % kKeysPerPhase) / float(kKeysPerPhase);
        const float t2 = t * t, t3 = t2 * t;
        const float b[4] = {(1.f - 3.f * t + 3.f * t2 - t3) / 6.f, (4.f - 6.f * t2 + 3.f * t3) / 6.f,
                            (1.f + 3.f * t + 3.f * t2 - 3.f * t3) / 6.f, t3 / 6.f};
        for (int i = 0; i < 4; ++i)
            w[size_t((seg + i + kPhases - 1) % kPhases)] = b[i];
        wave.morphTrack.values.insert(wave.morphTrack.values.end(), w.begin(), w.end());
        if (n == 0)
            wave.restMorph = w;
    }

    for (int i = 0; i < 3; ++i) {
        wave.diffuse[i] = white ? 1.f : shape->color[i];
        wave.modelScale[i] = 1.f;
    }
    wave.diffuse[3] = 1.f;
    wave.alpha = shape->alpha;
    makeReflectionMap(wave);
    wave.modelName = "own wave " + name;
    wave.log = wave.modelName;

    out = std::move(wave);
    res.ok = true;
    return res;
}

} // namespace xmb
