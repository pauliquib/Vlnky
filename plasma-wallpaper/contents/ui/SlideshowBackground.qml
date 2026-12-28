// SPDX-FileCopyrightText: 2026 Pavel Švec
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import "org/psvec/vlnky"

// Images of one folder (with subfolders) shown one after another with a cross-fade.
// Only the visible image stays in memory; the next one is loaded in the background.
Item {
    id: slides

    property string folder: ""
    property int interval: 600 // seconds
    property bool random: true
    property bool active: true

    readonly property bool ready: shown !== null
    readonly property string currentImage: shown ? shown.path : ""

    property Slide shown: null
    property var queue: []
    property int failures: 0

    component Slide: Image {
        property string path: ""
        anchors.fill: parent
        opacity: 0
        asynchronous: true
        cache: false
        autoTransform: true
        fillMode: Image.PreserveAspectCrop
        sourceSize: Qt.size(Math.ceil(slides.width * Screen.devicePixelRatio), Math.ceil(slides.height * Screen.devicePixelRatio))
        onStatusChanged: slides.slideStatusChanged(this)
    }

    WaveScanner {
        id: files
    }

    function fileUrl(path) {
        return "file://" + path.split("/").map(encodeURIComponent).join("/")
    }

    function unload(slide) {
        slide.path = ""
        slide.source = ""
        slide.opacity = 0
    }

    // The folder is read again for every round, so added and deleted files are picked up.
    function refill() {
        const list = files.imagesIn(folder)
        if (random) {
            for (let i = list.length - 1; i > 0; --i) {
                const j = Math.floor(Math.random() * (i + 1))
                const x = list[i]
                list[i] = list[j]
                list[j] = x
            }
            // Do not show the same image twice in a row between two rounds.
            if (list.length > 1 && list[0] === currentImage)
                list.push(list.shift())
        }
        queue = list
        return list.length
    }

    function next() {
        if (!active || width < 1 || height < 1)
            return
        if (fade.running)
            fade.complete()
        if (queue.length === 0 && refill() === 0)
            return
        const path = queue.shift()
        if (path === currentImage)
            return
        const back = shown === slideA ? slideB : slideA
        back.path = path
        back.source = fileUrl(path)
    }

    function restart() {
        failures = 0
        queue = []
        if (!active || refill() === 0) {
            fade.stop()
            shown = null
            unload(slideA)
            unload(slideB)
            return
        }
        next()
        timer.restart()
    }

    // For the desktop menu: next image now, full interval afterwards.
    function restartWithNext() {
        failures = 0
        next()
        timer.restart()
    }

    function slideStatusChanged(slide) {
        if (slide === shown || slide.path.length === 0)
            return
        if (slide.status === Image.Ready) {
            failures = 0
            const old = shown
            slide.z = 1
            if (old)
                old.z = 0
            shown = slide
            fade.old = old
            fade.target = slide
            fade.start()
        } else if (slide.status === Image.Error) {
            console.warn("Vlnky: cannot load background image", slide.path)
            unload(slide)
            // Skip broken files, but give up until the next tick when nothing can be loaded.
            if (++failures < 20)
                Qt.callLater(next)
        }
    }

    onFolderChanged: Qt.callLater(restart)
    onRandomChanged: Qt.callLater(restart)
    onActiveChanged: Qt.callLater(restart)
    // The first size arrives after the component is complete.
    onWidthChanged: if (!shown) Qt.callLater(next)
    onHeightChanged: if (!shown) Qt.callLater(next)
    Component.onCompleted: Qt.callLater(restart)

    Slide {
        id: slideA
    }
    Slide {
        id: slideB
    }

    NumberAnimation {
        id: fade
        property Slide old: null
        property: "opacity"
        from: 0
        to: 1
        duration: 1500
        easing.type: Easing.InOutQuad
        onFinished: {
            if (old)
                slides.unload(old)
            old = null
        }
    }

    Timer {
        id: timer
        interval: Math.max(5, slides.interval) * 1000
        repeat: true
        running: slides.active
        onTriggered: {
            slides.failures = 0
            slides.next()
        }
    }
}
