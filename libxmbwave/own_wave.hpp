// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// The author's own wave: control net, motion and reflection map are computed here,
// no file and no console data are needed. It uses the same B-spline renderer as the RCO waves.

#include "psp_wave.hpp"

#include <string>

namespace xmb {

/// Paths with this prefix ("builtin:blue") are computed instead of read from disk.
constexpr const char kOwnWavePrefix[] = "builtin:";

bool isOwnWavePath(const std::string &path);

/// name = "blue", "violet" or "orange"; the suffix "/white" keeps the shape but drops the
/// material colour, so that a custom tint gives exactly the picked colour.
PspWaveLoadResult makeOwnWave(const std::string &name, PspWave &out);

} // namespace xmb
