// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later
// Draws the computed own wave with the installed plugin and saves the picture; also checks that
// the settings page finds all its QML modules. The last argument is the output PNG.
import QtQuick
import "file:///usr/share/plasma/wallpapers/org.psvec.vlnky/contents/ui/org/psvec/vlnky"

Window {
    id: win
    width: 960
    height: 540
    visible: true
    color: "black"

    readonly property string output: Qt.application.arguments[Qt.application.arguments.length - 1]
    readonly property string ui: "file:///usr/share/plasma/wallpapers/org.psvec.vlnky/contents/ui/"

    WaveScanner { id: scanner }

    XmbWaveItem {
        id: wave
        anchors.fill: parent
        rcoPath: "builtin:violet"
        waveStyle: 3
        backgroundMode: 1
        backgroundTop: "#101830"
        backgroundBottom: "#101830"
        pauseOnBattery: false
        msaaSamples: 4
        bloom: 0.3
    }

    Timer {
        running: true
        interval: 4000
        onTriggered: {
            const page = Qt.createComponent(win.ui + "config.qml")
            if (page.status !== Component.Ready) {
                console.error("SMOKE config.qml: " + page.errorString())
                Qt.exit(1)
                return
            }
            console.warn("SMOKE config.qml ready, images found: " + scanner.imagesIn("/nonexistent").length)
            wave.grabToImage(result => {
                const saved = result.saveToFile(win.output)
                console.warn("SMOKE picture saved: " + saved)
                Qt.exit(saved ? 0 : 1)
            })
        }
    }
}
