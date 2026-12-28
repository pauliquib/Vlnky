// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick

// Colour helpers shared by the wallpaper and its settings page.
QtObject {
    // Default colours of the own wave shapes, cf. kShapes in libxmbwave/own_wave.cpp.
    function shapeColor(name) {
        if (name === "violet")
            return "#a870ff"
        return name === "orange" ? "#ff994d" : "#57b3ff"
    }

    // 0 .. 1 darkens the colour, 1 .. 2 lightens it towards white.
    function adjusted(c, brightness) {
        const k = Math.min(1, brightness)
        const w = Math.max(0, brightness - 1) * 0.8
        // Accepts both colours and "#rrggbb" strings.
        const q = Qt.darker(c, 1.0)
        return Qt.rgba(q.r * k + (1 - q.r) * w, q.g * k + (1 - q.g) * w, q.b * k + (1 - q.b) * w, 1)
    }
}
